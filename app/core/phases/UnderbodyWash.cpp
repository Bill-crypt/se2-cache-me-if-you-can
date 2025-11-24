#include "UnderbodyWash.h"

UnderbodyWash::UnderbodyWash(HardwareManager *hwM_, QObject *parent) : Washphase(hwM_, parent) {
    name = "UnderbodyWash";
    type = WashphaseType::UNDERBODY_WASH;

    // init rod controllers
    setupRodController(rod1Controller_, 1);
    setupRodController(rod2Controller_, 2);
}

void UnderbodyWash::start() {
    phaseTimer_.start();
    log("Starting underbody wash phase.");

    // First run, Water/Soap (80/20)
    initializeHardware(false);
    runPhase();

    // Second run, Water/Soap (100/0)
    QTimer::singleShot(WASH_DURATION_MS, this, [this]() {
        shutdownHardware();
        initializeHardware(true);
        runPhase();

        QTimer::singleShot(WASH_DURATION_MS, this, &UnderbodyWash::stopUnderbodyWash);
    });
}

void UnderbodyWash::runPhase() {
    rod1Controller_.sensorTimer->start(SENSOR_CHECK_INTERVAL_MS);
    rod2Controller_.sensorTimer->start(SENSOR_CHECK_INTERVAL_MS);

    hwM_->underbodyNozzleRodMotor1->setValue(1.0);
    hwM_->underbodyNozzleRodMotor2->setValue(1.0);
    rod1Controller_.isClockwise = true;
    rod2Controller_.isClockwise = true;

    log("Both underbody nozzle rod motors started clockwise.");
}

void UnderbodyWash::stop() {
    log("Stopping underbody wash phase.");

    // stop all timers
    rod1Controller_.sensorTimer->stop();
    rod2Controller_.sensorTimer->stop();

    shutdownHardware();

    log("Underbody wash phase stopped.");
    emit phaseFinished(type);
}

void UnderbodyWash::setupRodController(RodController &rod, int rodNumber) {
    rod.sensorTimer = new QTimer(this);
    rod.isClockwise = true;
    rod.currentTiltValue = 0.0f;

    // connect appropriate slot based on rod number
    if (rodNumber == 1) {
        connect(rod.sensorTimer, &QTimer::timeout, this, &UnderbodyWash::checkRod1Position);
    } else {
        connect(rod.sensorTimer, &QTimer::timeout, this, &UnderbodyWash::checkRod2Position);
    }
}

void UnderbodyWash::initializeHardware(bool rinse) {
    // there are 3 nozzles on each rod spraying a water-soap mixture from below
    // Set up water and soap mixture either 80/20 or 100/0
    float waterValveVal = !rinse ? 80.0 : 100.0;
    float soapValveVal = !rinse ? 20 : 0.0;

    hwM_->waterTankValve->setValue(waterValveVal);
    log(QString("Water tank valve opened to %1%.").arg(waterValveVal));

    hwM_->soapTankValve->setValue(soapValveVal);
    log(QString("Soap tank valve opened to %1%.").arg(soapValveVal));

    hwM_->underbodyTubeValve->setValue(100.0);  // Fully open
    log("Underbody tube valve fully opened.");

    hwM_->mainPump->setValue(2.0);  // 2 bar pressure
    log("Main pump pressure set to 2 bar.");
}

void UnderbodyWash::shutdownHardware() {
    // Stop motors
    hwM_->underbodyNozzleRodMotor1->setValue(0.0);
    hwM_->underbodyNozzleRodMotor2->setValue(0.0);
    log("Both underbody nozzle rod motors stopped.");

    // Close all valves and stop pump
    hwM_->waterTankValve->setValue(0.0);
    hwM_->soapTankValve->setValue(0.0);
    hwM_->underbodyTubeValve->setValue(0.0);
    hwM_->mainPump->setValue(0.0);

    log("All valves closed and main pump stopped.");
}

void UnderbodyWash::checkRod1Position() {
    rod1Controller_.currentTiltValue = hwM_->underbodyNozzleRod1TiltSensor->readValue();
    updateRodDirection(1, rod1Controller_);
}

void UnderbodyWash::checkRod2Position() {
    rod2Controller_.currentTiltValue = hwM_->underbodyNozzleRod2TiltSensor->readValue();
    updateRodDirection(2, rod2Controller_);
}

void UnderbodyWash::updateRodDirection(int rodNumber, RodController &rod) {
    bool shouldChangeDirection = false;

    if (rod.isClockwise && rod.currentTiltValue >= TILT_THRESHOLD) {
        // switch to counter-clockwise
        rod.isClockwise = false;
        shouldChangeDirection = true;
    } else if (!rod.isClockwise && rod.currentTiltValue <= -TILT_THRESHOLD) {
        // switch to clockwise
        rod.isClockwise = true;
        shouldChangeDirection = true;
    }

    if (shouldChangeDirection) {
        float motorValue = rod.isClockwise ? 1.0f : -1.0f;

        if (rodNumber == 1) {
            hwM_->underbodyNozzleRodMotor1->setValue(motorValue);
        } else {
            hwM_->underbodyNozzleRodMotor2->setValue(motorValue);
        }

        QString direction = rod.isClockwise ? "clockwise" : "counter-clockwise";
        log(QString("Rod %1 motor direction changed to %2 (tilt: %3°)").arg(rodNumber).arg(direction).arg(rod.currentTiltValue));
    }
}

void UnderbodyWash::stopUnderbodyWash() { stop(); }
