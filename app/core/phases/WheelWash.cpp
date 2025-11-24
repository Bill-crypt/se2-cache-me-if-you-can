#include "WheelWash.h"

WheelWash::WheelWash(HardwareManager *hwM_, QObject *parent) : Washphase(hwM_, parent) {
    name = "WheelWash";
    type = WashphaseType::WHEEL_WASH;
}

void WheelWash::start() {
    phaseTimer_.start();
    log(QString("Starting %1 phase.").arg(name));

    startOfVehicleTimer_ = new QTimer(this);
    startOfVehicleTimer_->setInterval(SENSOR_CHECK_INTERVAL_MS);
    connect(startOfVehicleTimer_, &QTimer::timeout, this, &WheelWash::checkForStartOfVehicle);

    // mov portal to the back (start pos) if not there
    double start = wp->getPortalValues().startOfVehicleX;
    double tolerance = 0.025;
    double value = hwM_->portalPositionSensor->readValue();
    if (!(value >= start - tolerance && value <= start + tolerance)) {
        hwM_->portalMoverMotor->setValue(-1.0);
        log("Moving portal to initial position.");

        portalStartPositionTimer_ = new QTimer(this);
        portalStartPositionTimer_->setInterval(SENSOR_CHECK_INTERVAL_MS);
        connect(portalStartPositionTimer_, &QTimer::timeout, this, [this] { checkForPortalPosition(1.0, 0.0); });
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
    connect(endOfVehicleTimer_, &QTimer::timeout, this, &WheelWash::checkForEndOfVehicle);

    portalBackToStartPositionTimer_ = new QTimer(this);
    portalBackToStartPositionTimer_->setInterval(SENSOR_CHECK_INTERVAL_MS);
    connect(portalBackToStartPositionTimer_, &QTimer::timeout, this, [this] { checkForPortalPosition(wp->getPortalValues().startOfVehicleX, DEFAULT_TOLERANCE); });

    updateBrushesTimer_ = new QTimer(this);
    updateBrushesTimer_->setInterval(SENSOR_CHECK_INTERVAL_MS);
    connect(updateBrushesTimer_, &QTimer::timeout, this, &WheelWash::updateBrushes);

    waitForBrushesToBeRdy_ = new QTimer(this);
    waitForBrushesToBeRdy_->setInterval(SENSOR_CHECK_INTERVAL_MS);
    connect(waitForBrushesToBeRdy_, &QTimer::timeout, this, &WheelWash::checkIfBrushesRdy);

    wheelDetectionTimer_ = new QTimer(this);
    wheelDetectionTimer_->setInterval(SENSOR_CHECK_INTERVAL_MS);
    connect(wheelDetectionTimer_, &QTimer::timeout, this, &WheelWash::checkForWheel);

    portalToFirstWheelPositionTimer_ = new QTimer(this);
    portalToFirstWheelPositionTimer_->setInterval(SENSOR_CHECK_INTERVAL_MS);
    connect(portalToFirstWheelPositionTimer_, &QTimer::timeout, this, [this] { checkForPortalPosition(wp->getPortalValues().frontWheelCentrePositionX, DEFAULT_TOLERANCE); });

    portalToSecondWheelPositionTimer_ = new QTimer(this);
    portalToSecondWheelPositionTimer_->setInterval(SENSOR_CHECK_INTERVAL_MS);
    connect(portalToSecondWheelPositionTimer_, &QTimer::timeout, this, [this] { checkForPortalPosition(wp->getPortalValues().rearWheelCentrePositionX, DEFAULT_TOLERANCE); });
}

void WheelWash::checkForStartOfVehicle() {
    // wait until the sensor value has diverged enough (90%=0.9) from calibrated range at 100%=1.0 so we can guarantee a vehicle recognition
    if (hwM_->portalSideUltrasonicSensor->readValue() <= 0.2) {
        if (wp->getIsFirstPhase()) {
            wp->portalValues.startOfVehicleX = hwM_->portalPositionSensor->readValue();
            wp->setIsFirstPhase(false);
        }
        log("Portal has reached the vehicle.");
        startOfVehicleTimer_->stop();

        initializeHardware();

        log("Waiting for portal to find start of the first wheel.");
        wheelDetectionTimer_->start();
    }
}

void WheelWash::checkForEndOfVehicle() {
    // wait until the sensor value is nearly back at the calibrated range at 100%=1.0 so we are past the vehicle
    if (hwM_->portalSideUltrasonicSensor->readValue() >= 0.9) {
        log("Portal has reached the front of the vehicle again.");

        endOfVehicleTimer_->stop();

        portalBackToStartPositionTimer_->start();
        log("Moving portal to initial position.");
    }
}
void WheelWash::checkForWheel() {
    /* wait until the sensor value has diverged enough from old value which indicates the detection of the gap between platform and train, uhm I mean contour and wheel.
     * Example calculation with gap = 1.0 = 100% = 238cm; 1% = 0.01 ~= 2,5cm; Detection at a gap bigger than 10cm = 4 * 2,5cm = 4% = 0.04 and less than 50cm = 20 * 2,5cm = 20% = 0.2;
     * oldSensorVal = 0.25 and newSensorVal = 0.3; double difference = newSensorVal - oldSensorVal; if (difference > 0.04 && difference < 0.2) */

    double newSensorVal = hwM_->portalSideUltrasonicSensor->readValue();
    double difference = newSensorVal - oldSensorVal_;
    if (difference > 0.04 && difference < 0.2) {

        if (gapCounter_ == 0) {
            log("Detected start of first wheel.");
            wp->portalValues.frontWheelStartPositionX = hwM_->portalPositionSensor->readValue();
        }
        else if (gapCounter_ == 1) {
            hwM_->portalMoverMotor->setValue(0.0);
            log("Detected end of first wheel.");
            wp->portalValues.frontWheelEndPositionX = hwM_->portalPositionSensor->readValue();

            wheelDetectionTimer_->stop();
            // NOTE: portal position 0.0 is the front of the plant, so the pos of the end of the wheel will be less than the start
            difference = wp->portalValues.frontWheelStartPositionX - wp->portalValues.frontWheelEndPositionX;
            double wheelCenterX = difference * 0.5;
            wp->portalValues.frontWheelCentrePositionX = wp->portalValues.frontWheelEndPositionX + wheelCenterX;

            hwM_->portalMoverMotor->setValue(-1.0); // move backwards towards the centre of the wheel
            portalToFirstWheelPositionTimer_->start();
        }
        else if (gapCounter_ == 2) {
            log("Detected start of second wheel.");
            wp->portalValues.rearWheelStartPositionX = hwM_->portalPositionSensor->readValue();
        }
        else if (gapCounter_ == 3) {
            log("Detected end of second wheel.");
            isSecondWheelDetected_ = true;
            wp->portalValues.rearWheelEndPositionX = hwM_->portalPositionSensor->readValue();

            wheelDetectionTimer_->stop();

            // NOTE: portal position 0.0 is the front of the plant, so the pos of the end of the wheel will be less than the start
            difference = wp->portalValues.rearWheelStartPositionX - wp->portalValues.rearWheelEndPositionX;
            double wheelCenterX = difference * 0.5;
            wp->portalValues.rearWheelCentrePositionX = wp->portalValues.rearWheelEndPositionX + wheelCenterX;

            hwM_->portalMoverMotor->setValue(-1.0); // move backwards towards the centre of the wheel
            portalToSecondWheelPositionTimer_->start();
        }
        gapCounter_++;

        oldSensorVal_ = 1.0; // reset for next gap detection
    }
    else {
        oldSensorVal_ = newSensorVal;
    }
}

void WheelWash::checkForPortalPosition(double pos, double tolerance) {
    // move portal to pos with a tolerance of ±tolerance
    double value = hwM_->portalPositionSensor->readValue();
    if (value >= pos - tolerance && value <= pos + tolerance) {
        log("Portal is at requested position.");
        hwM_->portalMoverMotor->setValue(0.0); // turn off motor since we arrived at requested pos
        if (portalBackToStartPositionTimer_->isActive()) {
            portalBackToStartPositionTimer_->stop();
            stop();
        } else if (portalStartPositionTimer_ != nullptr && portalStartPositionTimer_->isActive()) {
            portalStartPositionTimer_->stop();

            log("Portal is in position.");

            hwM_->portalMoverMotor->setValue(1.0);  // portal move forwards (towards entrance, negative value -> mov backwards)
            log("Portal is now moving forward towards entrance.");

            log("Waiting for portal to reach vehicle.");

            startOfVehicleTimer_->start();
        } else {
            if (portalToFirstWheelPositionTimer_->isActive()) portalToFirstWheelPositionTimer_->stop();
            else if (portalToSecondWheelPositionTimer_->isActive()) portalToSecondWheelPositionTimer_->stop();

            log("Waiting for brushes to be ready (Pressure/RPM).");
            updateBrushesTimer_->start();
            waitForBrushesToBeRdy_->start();
        }
    }
}

void WheelWash::updateBrushes() {
    // if the rpm sensor val deviates by more than ±10% from our target rpm val, we increase/decrease the rpm motor by 5.0=5%
    adjustActuatorIfSensorDeviates(hwM_->leftWheelBrushRPMSensor, TARGET_BRUSH_RPM, TOLERANCE_RPM_MOTOR, hwM_->leftWheelBrushRPMMotor, ADJUSTMENT_STEP_RPM_MOTOR);
    adjustActuatorIfSensorDeviates(hwM_->rightWheelBrushRPMSensor, TARGET_BRUSH_RPM, TOLERANCE_RPM_MOTOR, hwM_->rightWheelBrushRPMMotor, ADJUSTMENT_STEP_RPM_MOTOR);

    // if the pressure sensor val deviates by more than ±5% from our target pressure val, we increase/decrease the servo motor by 2.0=2%
    adjustActuatorIfSensorDeviates(hwM_->leftWheelBrushPressureSensor, TARGET_BRUSH_PRESSURE, TOLERANCE_PRESSURE_POS_MOTOR, hwM_->leftWheelBrushServoMotor, ADJUSTMENT_STEP_PRESSURE_POS_MOTOR);
    adjustActuatorIfSensorDeviates(hwM_->rightWheelBrushPressureSensor, TARGET_BRUSH_PRESSURE, TOLERANCE_PRESSURE_POS_MOTOR, hwM_->rightWheelBrushServoMotor, ADJUSTMENT_STEP_PRESSURE_POS_MOTOR);
}

void WheelWash::adjustActuatorIfSensorDeviates(Sensor *s, float targetSensorVal, float tolerance, Actuator *a, float adjustment) {
    // tolerance should lie between 0.0 = 0% and 99.X = 99%
    if (tolerance < 0.0 || tolerance >= 1.0 || s == nullptr || a == nullptr || adjustment < -100.0 || adjustment > 100.0) return;
    if (s->readValue() <= (1.0 - tolerance) * targetSensorVal)
        a->setValue(a->readValue() + adjustment);
    else if (s->readValue() >= (1.0 + tolerance) * targetSensorVal)
        a->setValue(a->readValue() - adjustment);
}

void WheelWash::checkIfBrushesRdy() {
    if ((hwM_->leftWheelBrushRPMSensor->readValue() >= (1.0 - TOLERANCE_RPM_MOTOR) * TARGET_BRUSH_RPM &&
         hwM_->leftWheelBrushRPMSensor->readValue() <= (1.0 + TOLERANCE_RPM_MOTOR) * TARGET_BRUSH_RPM) &&
        (hwM_->rightWheelBrushRPMSensor->readValue() >= (1.0 - TOLERANCE_RPM_MOTOR) * TARGET_BRUSH_RPM &&
         hwM_->rightWheelBrushRPMSensor->readValue() <= (1.0 + TOLERANCE_RPM_MOTOR) * TARGET_BRUSH_RPM) &&
        (hwM_->rightWheelBrushPressureSensor->readValue() >= (1.0 - TOLERANCE_PRESSURE_POS_MOTOR) * TARGET_BRUSH_PRESSURE &&
         hwM_->rightWheelBrushPressureSensor->readValue() <= (1.0 + TOLERANCE_PRESSURE_POS_MOTOR) * TARGET_BRUSH_PRESSURE) &&
        (hwM_->leftWheelBrushPressureSensor->readValue() >= (1.0 - TOLERANCE_PRESSURE_POS_MOTOR) * TARGET_BRUSH_PRESSURE &&
         hwM_->leftWheelBrushPressureSensor->readValue() <= (1.0 + TOLERANCE_PRESSURE_POS_MOTOR) * TARGET_BRUSH_PRESSURE))
    {
        waitForBrushesToBeRdy_->stop();
        log("Brushes are ready.");

        hwM_->portalWheelWashTubeValve->setValue(100.0);  // fully open
        if (!isSecondWheelDetected_) {
            log("Started washing the front wheel.");

            QTimer::singleShot(WASH_DURATION_MS, this, [this]() {
                log("Finished washing the front wheel.");
                updateBrushesTimer_->stop();
                hwM_->portalMoverMotor->setValue(1.0); // turn on motor to find rear wheel
                log("Turning off brushes and close portal wheel wash tube valve.");
                hwM_->leftWheelBrushRPMMotor->setValue(0.0);
                hwM_->leftWheelBrushServoMotor->setValue(0.0);
                hwM_->leftWheelBrushRPMMotor->setValue(0.0);
                hwM_->leftWheelBrushServoMotor->setValue(0.0);
                hwM_->portalWheelWashTubeValve->setValue(0.0);
                log("Waiting for portal to find start of the second wheel.");
                wheelDetectionTimer_->start();
            });
        } else {
            log("Started washing the rear wheel.");

            QTimer::singleShot(WASH_DURATION_MS, this, [this]() {
                log("Finished washing the rear wheel.");
                updateBrushesTimer_->stop();
                hwM_->portalMoverMotor->setValue(-1.0); // turn on motor to go back to init pos
                log("Turning off brushes and close portal wheel wash tube valve.");
                hwM_->leftWheelBrushRPMMotor->setValue(0.0);
                hwM_->leftWheelBrushServoMotor->setValue(0.0);
                hwM_->leftWheelBrushRPMMotor->setValue(0.0);
                hwM_->leftWheelBrushServoMotor->setValue(0.0);
                hwM_->portalWheelWashTubeValve->setValue(0.0);
                log("Waiting for portal to find start of the vehicle again.");

                endOfVehicleTimer_->start();
            });
        }
    }
}

void WheelWash::initializeHardware() {
    hwM_->waterTankValve->setValue(80.0);  // 80% open
    log("Water tank valve opened to 80%.");

    hwM_->soapTankValve->setValue(20.0);  // 20% open
    log("Soap tank valve opened to 20%.");

    hwM_->mainPump->setValue(2.0);  // 2 bar pressure
    log("Main pump pressure set to 2 bar.");

    /* Left/Right brush set to the furthest position from the vehicle right at the portal (0.0).
     * It will be moved towards the vehicle until a certain pressure value is reached by the updateBrushes func implemented in PortalBasedWashPhase.
     * Dev-NOTE: Do not arbitrarily change the Init value of one of the following parameters, as otherwise the adjustActuatorIfSensorDeviates func
     * in PortalBasedWashPhase will behave undesirably. */
    hwM_->leftWheelBrushServoMotor->setValue(0.0);
    hwM_->rightWheelBrushServoMotor->setValue(0.0);
    log("Left/Right brush set to initial position.");
}

void WheelWash::shutdownHardware() {
    hwM_->portalMoverMotor->setValue(0.0);
    hwM_->waterTankValve->setValue(0.0);
    hwM_->soapTankValve->setValue(0.0);
    hwM_->mainPump->setValue(0.0);
    log("All valves closed and main pump / portal moving motor stopped.");
}

void WheelWash::stop() {
    log(QString("Stopping %1 phase.").arg(name));

    shutdownHardware();

    log(QString("%1 phase stopped.").arg(name));
    emit phaseFinished(type);
}
