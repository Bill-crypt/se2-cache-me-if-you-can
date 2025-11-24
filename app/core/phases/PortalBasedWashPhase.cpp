#include "PortalBasedWashPhase.h"

PortalBasedWashPhase::PortalBasedWashPhase(HardwareManager *hwM_, QObject *parent) : Washphase(hwM_, parent) {}

void PortalBasedWashPhase::start() {
    phaseTimer_.start();
    log(QString("Starting %1 phase.").arg(name));

    startOfVehicleTimer_ = new QTimer(this);
    startOfVehicleTimer_->setInterval(SENSOR_CHECK_INTERVAL_MS);
    connect(startOfVehicleTimer_, &QTimer::timeout, this, &PortalBasedWashPhase::checkForStartOfVehicle);

    // mov portal to the back (start pos) if not there
    double start = wp->getPortalValues().startOfVehicleX;
    double tolerance = DEFAULT_TOLERANCE;
    double value = hwM_->portalPositionSensor->readValue();

    if (!(value >= start - tolerance && value <= start + tolerance)) {
        hwM_->portalMoverMotor->setValue(-1.0);
        log("Moving portal to initial position.");

        portalStartPositionTimer_ = new QTimer(this);
        portalStartPositionTimer_->setInterval(SENSOR_CHECK_INTERVAL_MS);
        connect(portalStartPositionTimer_, &QTimer::timeout, this, &PortalBasedWashPhase::checkForPortalStartPosition);
        portalStartPositionTimer_->start();
    } else {
        log("Portal is in position.");

        hwM_->portalMoverMotor->setValue(1.0);  // portal move forwards (towards entrance, negative value -> mov backwards)
        log("Portal is now moving forward towards entrance.");

        log("Waiting for portal to reach vehicle.");

        startOfVehicleTimer_->start();
    }

    endOfVehicleTimer_ = new QTimer(this);
    endOfVehicleTimer_->setInterval(SENSOR_CHECK_INTERVAL_MS);
    connect(endOfVehicleTimer_, &QTimer::timeout, this, &PortalBasedWashPhase::checkForEndOfVehicle);

    portalBackToStartPositionTimer_ = new QTimer(this);
    portalBackToStartPositionTimer_->setInterval(SENSOR_CHECK_INTERVAL_MS);
    connect(portalBackToStartPositionTimer_, &QTimer::timeout, this, &PortalBasedWashPhase::checkForPortalPosition);

    if (!isBrushlessPhase_ && !isDryingPhase_) {
        updateBrushesTimer_ = new QTimer(this);
        updateBrushesTimer_->setInterval(SENSOR_CHECK_INTERVAL_MS);
        connect(updateBrushesTimer_, &QTimer::timeout, this, &PortalBasedWashPhase::updateBrushes);

        waitForBrushesToBeRdy_ = new QTimer(this);
        waitForBrushesToBeRdy_->setInterval(SENSOR_CHECK_INTERVAL_MS);
        connect(waitForBrushesToBeRdy_, &QTimer::timeout, this, &PortalBasedWashPhase::checkIfBrushesRdy);
    }

    if (isDryingPhase_) {
        updateDryerTimer_ = new QTimer(this);
        updateDryerTimer_->setInterval(SENSOR_CHECK_INTERVAL_MS);
        connect(updateDryerTimer_, &QTimer::timeout, this, &PortalBasedWashPhase::updateDryer);

        waitForDryerToBeRdy_ = new QTimer(this);
        waitForDryerToBeRdy_->setInterval(SENSOR_CHECK_INTERVAL_MS);
        connect(waitForDryerToBeRdy_, &QTimer::timeout, this, &PortalBasedWashPhase::checkIfDryerRdy);

        moveDryerDownTimer_ = new QTimer(this);
        moveDryerDownTimer_->setInterval(SENSOR_CHECK_INTERVAL_MS);
        connect(moveDryerDownTimer_, &QTimer::timeout, this, &PortalBasedWashPhase::checkDryerPosition);
    }
}

void PortalBasedWashPhase::checkForPortalStartPosition() {
    if (hwM_->portalPositionSensor->readValue() == 1.0) {
        portalStartPositionTimer_->stop();

        log("Portal is in position.");

        hwM_->portalMoverMotor->setValue(1.0);  // portal move forwards (towards entrance, negative value -> mov backwards)
        log("Portal is now moving forward towards entrance.");

        log("Waiting for portal to reach vehicle.");

        startOfVehicleTimer_->start();
    }
}

void PortalBasedWashPhase::checkForStartOfVehicle() {
    // wait until the sensor value has diverged enough (90%=0.9) from calibrated range at 100%=1.0 so we can guarantee a vehicle recognition
    if (hwM_->portalSideUltrasonicSensor->readValue() <= 0.2) {
        if (wp->getIsFirstPhase()) {
            wp->portalValues.startOfVehicleX = hwM_->portalPositionSensor->readValue();
        }

        if (isFirstStartOfVehicleDetection_) {
            startOfVehicleTimer_->stop();  // we will use this slot again when we move the portal back again
            isFirstStartOfVehicleDetection_ = false;

            log("Portal has reached the vehicle.");
            initializeHardware();

            if (!isBrushlessPhase_ && !isDryingPhase_) {
                log("Waiting for brushes to be ready (Pressure/RPM).");
                hwM_->portalMoverMotor->setValue(0.0);  // wait for brushes to be ready
                updateBrushesTimer_->start();
                waitForBrushesToBeRdy_->start();
            } else if (isDryingPhase_) {
                log("Starting drying phase, moving dryer down to vehicle.");
                hwM_->portalMoverMotor->setValue(0.0);  // stop portal movement
                hwM_->dryerMoverMotor->setValue(-1.0);  // move dryer down
                updateDryerTimer_->start();
                moveDryerDownTimer_->start();
            } else {
                log("Waiting for portal to reach the end of the vehicle.");
                endOfVehicleTimer_->start();
            }
        } else {
            log("Portal has reached the end of the vehicle again.");
            log("Waiting for portal to reach the front of the vehicle again.");
            endOfVehicleTimer_->start();
            startOfVehicleTimer_->stop();
        }
    }
}

void PortalBasedWashPhase::checkForEndOfVehicle() {
    // wait until the sensor value is nearly back at the calibrated range at 100%=1.0 so we are past the vehicle
    if (hwM_->portalSideUltrasonicSensor->readValue() >= 0.9) {
        if (wp->getIsFirstPhase()) {
            wp->portalValues.endOfVehicleX = hwM_->portalPositionSensor->readValue();
            wp->setIsFirstPhase(false);
        }

        if (isFirstEndOfVehicleDetection_) {
            endOfVehicleTimer_->stop();  // we will use this slot again when we move the portal back to the front of the vehicle again
            isFirstEndOfVehicleDetection_ = false;

            log("Portal reached the end of the vehicle.");

            // now we go back
            hwM_->portalMoverMotor->setValue(-1.0);  // portal move backwards
            log("Portal is now moving backwards, towards end of the washbox.");

            if (isDryingPhase_) {
                isDryingBackwardPhase_ = true;
                log("Switching to back ultrasonic sensor for dryer height control.");
            }

            startOfVehicleTimer_->start();
        } else {
            log("Portal has reached the front of the vehicle again.");

            endOfVehicleTimer_->stop();
            if (!isBrushlessPhase_ && !isDryingPhase_) updateBrushesTimer_->stop();
            if (isDryingPhase_) {
                updateDryerTimer_->stop();
                isDryingBackwardPhase_ = false;
            }
            portalBackToStartPositionTimer_->start();
            log("Moving portal to initial position.");
        }
    }
}

void PortalBasedWashPhase::checkForPortalPosition() {
    // move portal fully to the back to prepare for next phase
    double start = wp->getPortalValues().startOfVehicleX;
    double tolerance = DEFAULT_TOLERANCE;
    double value = hwM_->portalPositionSensor->readValue();

    if (value >= start - tolerance && value <= start + tolerance) {
        portalBackToStartPositionTimer_->stop();

        log("Portal is back at initial position.");

        stop();
    }
}

void PortalBasedWashPhase::updateBrushes() {
    // if the rpm sensor val deviates by more than ±10% from our target rpm val, we increase/decrease the rpm motor by 5.0=5%
    adjustActuatorIfSensorDeviates(hwM_->brushLeftRPMSensor, TARGET_BRUSH_RPM, TOLERANCE_RPM_MOTOR, hwM_->brushMotorLeft, ADJUSTMENT_STEP_RPM_MOTOR);
    adjustActuatorIfSensorDeviates(hwM_->brushRightRPMSensor, TARGET_BRUSH_RPM, TOLERANCE_RPM_MOTOR, hwM_->brushMotorRight,
                                   ADJUSTMENT_STEP_RPM_MOTOR);
    adjustActuatorIfSensorDeviates(hwM_->brushTopRPMSensor, TARGET_BRUSH_RPM, TOLERANCE_RPM_MOTOR, hwM_->brushMotorTop, ADJUSTMENT_STEP_RPM_MOTOR);

    // if the pressure sensor val deviates by more than ±5% from our target pressure val, we increase/decrease the position motor by 2.0=2%
    adjustActuatorIfSensorDeviates(hwM_->leftBrushPressureSensor, TARGET_BRUSH_PRESSURE, TOLERANCE_PRESSURE_POS_MOTOR, hwM_->brushLeft,
                                   ADJUSTMENT_STEP_PRESSURE_POS_MOTOR);
    adjustActuatorIfSensorDeviates(hwM_->rightBrushPressureSensor, TARGET_BRUSH_PRESSURE, TOLERANCE_PRESSURE_POS_MOTOR, hwM_->brushRight,
                                   ADJUSTMENT_STEP_PRESSURE_POS_MOTOR);
    adjustActuatorIfSensorDeviates(hwM_->topBrushPressureSensor, TARGET_BRUSH_PRESSURE, TOLERANCE_PRESSURE_POS_MOTOR, hwM_->brushTop,
                                   ADJUSTMENT_STEP_PRESSURE_POS_MOTOR);
}

void PortalBasedWashPhase::updateDryer() {
    // Control airflow similar to brush RPM control
    adjustActuatorIfSensorDeviates(hwM_->dryerFanAirflowSensor, TARGET_DRYER_AIRFLOW, TOLERANCE_DRYER_AIRFLOW, hwM_->dryerFan, ADJUSTMENT_STEP_DRYER_AIRFLOW);

    // Control dryer height based on ultrasonic sensor
    Sensor* activeSensor = isDryingBackwardPhase_ ? hwM_->dryerBackTopUltrasonicSensor : hwM_->dryerFrontTopUltrasonicSensor;
    double sensorValue = activeSensor->readValue();

    // Target height: 0.3 (30cm), allowed range: 0.2 - 0.4
    if (sensorValue < 0.2) {
        // Too close to vehicle, move dryer up
        hwM_->dryerMoverMotor->setValue(1.0);
    } else if (sensorValue > 0.4) {
        // Too far from vehicle, move dryer down
        hwM_->dryerMoverMotor->setValue(-1.0);
    } else {
        // Within acceptable range, stop dryer motor
        hwM_->dryerMoverMotor->setValue(0.0);
    }
}

void PortalBasedWashPhase::checkDryerPosition() {
    // Check if dryer has reached the target position (30cm above vehicle)
    if (hwM_->dryerFrontTopUltrasonicSensor->readValue() <= 0.3) {
        moveDryerDownTimer_->stop();
        log("Dryer has reached target position (30cm above vehicle).");

        // Now wait for dryer to be ready (airflow)
        log("Waiting for dryer to be ready (Airflow).");
        waitForDryerToBeRdy_->start();
    }
}

void PortalBasedWashPhase::checkIfDryerRdy() {
    // Check if dryer airflow is within acceptable range
    if (hwM_->dryerFanAirflowSensor->readValue() >= (1.0 - TOLERANCE_DRYER_AIRFLOW) * TARGET_DRYER_AIRFLOW &&
        hwM_->dryerFanAirflowSensor->readValue() <= (1.0 + TOLERANCE_DRYER_AIRFLOW) * TARGET_DRYER_AIRFLOW) {
        waitForDryerToBeRdy_->stop();
        log("Dryer is ready.");

        hwM_->portalMoverMotor->setValue(1.0);  // we can now move along the vehicle with the dryer
        log("Waiting for portal to reach the end of the vehicle.");
        endOfVehicleTimer_->start();
    }
}

void PortalBasedWashPhase::adjustActuatorIfSensorDeviates(Sensor *s, float targetSensorVal, float tolerance, Actuator *a, float adjustment) {
    // tolerance should lie between 0.0 = 0% and 99.X = 99%
    if (tolerance < 0.0 || tolerance >= 1.0 || s == nullptr || a == nullptr || adjustment < -100.0 || adjustment > 100.0) return;
    if (s->readValue() <= (1.0 - tolerance) * targetSensorVal)
        a->setValue(a->readValue() + adjustment);
    else if (s->readValue() >= (1.0 + tolerance) * targetSensorVal)
        a->setValue(a->readValue() - adjustment);
}

void PortalBasedWashPhase::checkIfBrushesRdy() {
    if ((hwM_->brushLeftRPMSensor->readValue() >= (1.0 - TOLERANCE_RPM_MOTOR) * TARGET_BRUSH_RPM &&
         hwM_->brushLeftRPMSensor->readValue() <= (1.0 + TOLERANCE_RPM_MOTOR) * TARGET_BRUSH_RPM) &&
        (hwM_->brushRightRPMSensor->readValue() >= (1.0 - TOLERANCE_RPM_MOTOR) * TARGET_BRUSH_RPM &&
         hwM_->brushRightRPMSensor->readValue() <= (1.0 + TOLERANCE_RPM_MOTOR) * TARGET_BRUSH_RPM) &&
        (hwM_->brushTopRPMSensor->readValue() >= (1.0 - TOLERANCE_RPM_MOTOR) * TARGET_BRUSH_RPM &&
         hwM_->brushTopRPMSensor->readValue() <= (1.0 + TOLERANCE_RPM_MOTOR) * TARGET_BRUSH_RPM) &&
        (hwM_->leftBrushPressureSensor->readValue() >= (1.0 - TOLERANCE_PRESSURE_POS_MOTOR) * TARGET_BRUSH_PRESSURE &&
         hwM_->leftBrushPressureSensor->readValue() <= (1.0 + TOLERANCE_PRESSURE_POS_MOTOR) * TARGET_BRUSH_PRESSURE) &&
        (hwM_->rightBrushPressureSensor->readValue() >= (1.0 - TOLERANCE_PRESSURE_POS_MOTOR) * TARGET_BRUSH_PRESSURE &&
         hwM_->rightBrushPressureSensor->readValue() <= (1.0 + TOLERANCE_PRESSURE_POS_MOTOR) * TARGET_BRUSH_PRESSURE) &&
        (hwM_->topBrushPressureSensor->readValue() >= (1.0 - TOLERANCE_PRESSURE_POS_MOTOR) * TARGET_BRUSH_PRESSURE &&
         hwM_->topBrushPressureSensor->readValue() <= (1.0 + TOLERANCE_PRESSURE_POS_MOTOR) * TARGET_BRUSH_PRESSURE)) {
        waitForBrushesToBeRdy_->stop();
        log("Brushes are ready.");

        hwM_->portalMoverMotor->setValue(1.0);  // we can now move along the vehicle with the brushes
        log("Waiting for portal to reach the end of the vehicle.");
        endOfVehicleTimer_->start();
    }
}

void PortalBasedWashPhase::stop() {
    log(QString("Stopping %1 phase.").arg(name));

    shutdownHardware();

    log(QString("%1 phase stopped.").arg(name));
    emit phaseFinished(type);
}
