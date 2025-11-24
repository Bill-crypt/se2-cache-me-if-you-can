#include "HardwareManager.h"

#include "WashPlant.h"

HardwareManager::HardwareManager(int intervalMs, QObject *parent) {
    Q_UNUSED(parent);

    // Sensors
    int i = 0;
    mainPumpPressureSensor = new Sensor(i++, "mainPumpPressureSensor", SensorType::PRESSURE, 1.0, 5.0, ErrorSeverity::HIGH);
    waterTempSensor = new Sensor(i++, "waterTempSensor", SensorType::TEMPERATURE, 10.0, 60.0, ErrorSeverity::HIGH);
    waterPressureSensor = new Sensor(i++, "waterPressureSensor", SensorType::PRESSURE, 1.0, 5.0, ErrorSeverity::HIGH);
    waterTankLevelSensor = new Sensor(i++, "waterTankLevelSensor", SensorType::PRESSURE, 500.0, 1200.0, ErrorSeverity::HIGH);
    waterTankValveSensor = new Sensor(i++, "waterTankValveSensor", SensorType::TILT, 0.0, 100.0, ErrorSeverity::HIGH);
    soapTempSensor = new Sensor(i++, "soapTempSensor", SensorType::TEMPERATURE, 15.0, 50.0, ErrorSeverity::HIGH);
    soapPressureSensor = new Sensor(i++, "soapPressureSensor", SensorType::PRESSURE, 0.5, 4.0, ErrorSeverity::HIGH);
    soapTankLevelSensor = new Sensor(i++, "soapTankLevelSensor", SensorType::PRESSURE, 500.0, 1200.0, ErrorSeverity::HIGH);
    soapTankValveSensor = new Sensor(i++, "soapTankValveSensor", SensorType::TILT, 0.0, 100.0, ErrorSeverity::HIGH);
    insectRepellentTempSensor = new Sensor(i++, "insectRepellentTempSensor", SensorType::TEMPERATURE, 20.0, 45.0, ErrorSeverity::HIGH);
    insectRepellentPressureSensor = new Sensor(i++, "insectRepellentPressureSensor", SensorType::PRESSURE, 0.5, 4.5, ErrorSeverity::HIGH);
    insectRepellentTankLevelSensor = new Sensor(i++, "insectRepellentTankLevelSensor", SensorType::PRESSURE, 500.0, 1200.0, ErrorSeverity::HIGH);
    insectRepellentTankValveSensor = new Sensor(i++, "insectRepellentTankValveSensor", SensorType::TILT, 0.0, 100.0, ErrorSeverity::HIGH);
    polishTempSensor = new Sensor(i++, "polishTempSensor", SensorType::TEMPERATURE, 20.0, 45.0, ErrorSeverity::HIGH);
    polishPressureSensor = new Sensor(i++, "polishPressureSensor", SensorType::PRESSURE, 0.5, 4.5, ErrorSeverity::HIGH);
    polishTankLevelSensor = new Sensor(i++, "polishTankLevelSensor", SensorType::PRESSURE, 500.0, 1200.0, ErrorSeverity::HIGH);
    polishTankValveSensor = new Sensor(i++, "polishTankValveSensor", SensorType::TILT, 0.0, 100.0, ErrorSeverity::HIGH);
    foamWaxTempSensor = new Sensor(i++, "foamWaxTempSensor", SensorType::TEMPERATURE, 20.0, 45.0, ErrorSeverity::HIGH);
    foamWaxPressureSensor = new Sensor(i++, "foamWaxPressureSensor", SensorType::PRESSURE, 0.5, 4.5, ErrorSeverity::HIGH);
    foamWaxTankLevelSensor = new Sensor(i++, "foamWaxTankLevelSensor", SensorType::PRESSURE, 500.0, 1200.0, ErrorSeverity::HIGH);
    foamWaxTankValveSensor = new Sensor(i++, "foamWaxTankValveSensor", SensorType::TILT, 0.0, 100.0, ErrorSeverity::HIGH);
    dryerFanTiltSensor = new Sensor(i++, "dryerFanTiltSensor", SensorType::TILT, -90.0, 90.0, ErrorSeverity::HIGH);
    dryerFrontTopUltrasonicSensor = new Sensor(i++, "dryerFrontTopUltrasonicSensor", SensorType::ULTRASONIC, 0.0, 1.0, ErrorSeverity::MEDIUM);
    dryerBackTopUltrasonicSensor = new Sensor(i++, "dryerBackTopUltrasonicSensor", SensorType::ULTRASONIC, 0.0, 1.0, ErrorSeverity::MEDIUM);
    underbodyNozzleRod1TiltSensor = new Sensor(i++, "underbodyNozzleRod1TiltSensor", SensorType::TILT, -45.0, 45.0, ErrorSeverity::MEDIUM);
    underbodyNozzleRod2TiltSensor = new Sensor(i++, "underbodyNozzleRod2TiltSensor", SensorType::TILT, -45.0, 45.0, ErrorSeverity::MEDIUM);
    dryerFanAirflowSensor = new Sensor(i++, "dryerFanAirflowSensor", SensorType::AIRFLOW, 0.0, 100.0, ErrorSeverity::HIGH);
    heaterTempSensor = new Sensor(i++, "heaterTempSensor", SensorType::TEMPERATURE, 5.0, 100.0, ErrorSeverity::HIGH);
    leftBrushPressureSensor = new Sensor(i++, "leftBrushPressureSensor", SensorType::PRESSURE, 0.0, 50.0, ErrorSeverity::SEVERE);
    rightBrushPressureSensor = new Sensor(i++, "rightBrushPressureSensor", SensorType::PRESSURE, 0.0, 50.0, ErrorSeverity::SEVERE);
    rightWheelBrushPressureSensor = new Sensor(i++, "rightWheelBrushPressureSensor", SensorType::PRESSURE, 0.0, 50.0, ErrorSeverity::SEVERE);
    leftWheelBrushPressureSensor = new Sensor(i++, "leftWheelBrushPressureSensor", SensorType::PRESSURE, 0.0, 50.0, ErrorSeverity::SEVERE);
    rightWheelBrushRPMSensor = new Sensor(i++, "rightWheelBrushRPMSensor", SensorType::RPM, 0.0, 200.0, ErrorSeverity::SEVERE);
    leftWheelBrushRPMSensor = new Sensor(i++, "leftWheelBrushRPMSensor", SensorType::RPM, 0.0, 200.0, ErrorSeverity::SEVERE);
    topBrushPressureSensor = new Sensor(i++, "topBrushPressureSensor", SensorType::PRESSURE, 0.0, 50.0, ErrorSeverity::SEVERE);
    portalPositionSensor = new Sensor(i++, "portalPositionSensor", SensorType::POSITION, 0.0, 1.0, ErrorSeverity::SEVERE);
    portalspeedSensor = new Sensor(i++, "portalspeedSensor", SensorType::SPEED, 0.0, 2.0, ErrorSeverity::SEVERE);
    brushLeftRPMSensor = new Sensor(i++, "brushLeftRPMSensor", SensorType::RPM, 0.0, 200.0, ErrorSeverity::SEVERE);
    brushRightRPMSensor = new Sensor(i++, "brushRightRPMSensor", SensorType::RPM, 0.0, 200.0, ErrorSeverity::SEVERE);
    brushTopRPMSensor = new Sensor(i++, "brushTopRPMSensor", SensorType::RPM, 0.0, 200.0, ErrorSeverity::SEVERE);
    rightPortalNozzle1Sensor = new Sensor(i++, "rightPortalNozzle1Sensor", SensorType::TILT, -45.0, 45.0, ErrorSeverity::MEDIUM);
    rightPortalNozzle2Sensor = new Sensor(i++, "rightPortalNozzle2Sensor", SensorType::TILT, -45.0, 45.0, ErrorSeverity::MEDIUM);
    rightPortalNozzle3Sensor = new Sensor(i++, "rightPortalNozzle3Sensor", SensorType::TILT, -45.0, 45.0, ErrorSeverity::MEDIUM);
    leftPortalNozzle1Sensor = new Sensor(i++, "leftPortalNozzle1Sensor", SensorType::TILT, -45.0, 45.0, ErrorSeverity::MEDIUM);
    leftPortalNozzle2Sensor = new Sensor(i++, "leftPortalNozzle2Sensor", SensorType::TILT, -45.0, 45.0, ErrorSeverity::MEDIUM);
    leftPortalNozzle3Sensor = new Sensor(i++, "leftPortalNozzle3Sensor", SensorType::TILT, -45.0, 45.0, ErrorSeverity::MEDIUM);
    topPortalNozzle1Sensor = new Sensor(i++, "topPortalNozzle1Sensor", SensorType::TILT, -45.0, 45.0, ErrorSeverity::MEDIUM);
    topPortalNozzle2Sensor = new Sensor(i++, "topPortalNozzle2Sensor", SensorType::TILT, -45.0, 45.0, ErrorSeverity::MEDIUM);
    topPortalNozzle3Sensor = new Sensor(i++, "topPortalNozzle3Sensor", SensorType::TILT, -45.0, 45.0, ErrorSeverity::MEDIUM);
    portalWheelWashNozzle1Sensor = new Sensor(i++, "portalWheelWashNozzle1Sensor", SensorType::TILT, -45.0, 45.0, ErrorSeverity::MEDIUM);
    portalWheelWashNozzle2Sensor = new Sensor(i++, "portalWheelWashNozzle2Sensor", SensorType::TILT, -45.0, 45.0, ErrorSeverity::MEDIUM);
    underbodyTubeValveSensor = new Sensor(i++, "underbodyTubeValveSensor", SensorType::TILT, 0.0, 100.0, ErrorSeverity::HIGH);
    portalTubeValveSensor = new Sensor(i++, "portalTubeValveSensor", SensorType::TILT, 0.0, 100.0, ErrorSeverity::HIGH);
    portalWheelWashTubeValveSensor = new Sensor(i++, "portalWheelWashTubeValveSensor", SensorType::TILT, 0.0, 100.0, ErrorSeverity::HIGH);
    portalSideUltrasonicSensor = new Sensor(i++, "portalSideUltrasonicSensor", SensorType::ULTRASONIC, 0.0, 1.0, ErrorSeverity::MEDIUM);
    portalTopUltrasonicSensor = new Sensor(i++, "portalTopUltrasonicSensor", SensorType::ULTRASONIC, 0.0, 1.0, ErrorSeverity::MEDIUM);
    washPlantFrontLightbarrier = new Sensor(i++, "washPlantFrontLightbarrier", SensorType::LIGHTBARRIER, 0.0, 1.0, ErrorSeverity::MEDIUM);
    washPlantBackLightbarrier = new Sensor(i++, "washPlantBackLightbarrier", SensorType::LIGHTBARRIER, 0.0, 1.0, ErrorSeverity::MEDIUM);

    radarSensor = new Sensor(i++, "radarSensor", SensorType::RADAR, 0.0, 100.0, ErrorSeverity::HIGH);

    // Actuators
    int j = 100;
    mainPump = new Actuator(j++, "mainPump", ActuatorType::PUMP);
    underbodyNozzleRodMotor1 = new Actuator(j++, "underbodyNozzleRodMotor1", ActuatorType::MOTOR);
    underbodyNozzleRodMotor2 = new Actuator(j++, "underbodyNozzleRodMotor2", ActuatorType::MOTOR);
    rightPortalNozzle1 = new Actuator(j++, "rightPortalNozzle1", ActuatorType::NOZZLE);
    rightPortalNozzle2 = new Actuator(j++, "rightPortalNozzle2", ActuatorType::NOZZLE);
    rightPortalNozzle3 = new Actuator(j++, "rightPortalNozzle3", ActuatorType::NOZZLE);
    leftPortalNozzle1 = new Actuator(j++, "leftPortalNozzle1", ActuatorType::NOZZLE);
    leftPortalNozzle2 = new Actuator(j++, "leftPortalNozzle2", ActuatorType::NOZZLE);
    leftPortalNozzle3 = new Actuator(j++, "leftPortalNozzle3", ActuatorType::NOZZLE);
    topPortalNozzle1 = new Actuator(j++, "topPortalNozzle1", ActuatorType::NOZZLE);
    topPortalNozzle2 = new Actuator(j++, "topPortalNozzle2", ActuatorType::NOZZLE);
    topPortalNozzle3 = new Actuator(j++, "topPortalNozzle3", ActuatorType::NOZZLE);
    heaterMain = new Actuator(j++, "mainHeater", ActuatorType::HEATER);
    dryerFan = new Actuator(j++, "dryerFan", ActuatorType::FAN);
    dryerMoverMotor = new Actuator(j++, "dryerMoverMotor", ActuatorType::MOTOR);
    brushMotorLeft = new Actuator(j++, "brushMotorLeft", ActuatorType::MOTOR);
    brushMotorRight = new Actuator(j++, "brushMotorRight", ActuatorType::MOTOR);
    brushMotorTop = new Actuator(j++, "brushMotorTop", ActuatorType::MOTOR);
    brushLeft = new Actuator(j++, "brushLeft", ActuatorType::BRUSH);
    brushRight = new Actuator(j++, "brushRight", ActuatorType::BRUSH);
    brushTop = new Actuator(j++, "brushTop", ActuatorType::BRUSH);
    rightWheelBrushServoMotor = new Actuator(j++, "rightWheelBrushServoMotor", ActuatorType::BRUSH);
    rightWheelBrushRPMMotor = new Actuator(j++, "rightWheelBrushRPMMotor", ActuatorType::BRUSH);
    leftWheelBrushServoMotor = new Actuator(j++, "leftWheelBrushServoMotor", ActuatorType::BRUSH);
    leftWheelBrushRPMMotor = new Actuator(j++, "leftWheelBrushRPMMotor", ActuatorType::BRUSH);
    portalMoverMotor = new Actuator(j++, "portalMoverMotor", ActuatorType::MOTOR);
    underbodyTubeValve = new Actuator(j++, "underbodyTubeValve", ActuatorType::VALVE);
    portalTubeValve = new Actuator(j++, "portalTubeValve", ActuatorType::VALVE);
    portalWheelWashTubeValve = new Actuator(j++, "portalWheelWashTubeValve", ActuatorType::VALVE);
    waterTankValve = new Actuator(j++, "waterTankValve", ActuatorType::VALVE);
    soapTankValve = new Actuator(j++, "soapTankValve", ActuatorType::VALVE);
    polishTankValve = new Actuator(j++, "polishTankValve", ActuatorType::VALVE);
    foamWaxTankValve = new Actuator(j++, "foamWaxTankValve", ActuatorType::VALVE);
    insectRepellentTankValve = new Actuator(j++, "insectRepellentTankValve", ActuatorType::VALVE);
    portalPositioningSignal = new Actuator(j++, "portalPositioningSignal", ActuatorType::LIGHT);

    if (intervalMs > 0) {
        monitor_ = new SensorMonitorService();
        monitor_->startMonitoring(intervalMs);  // every intervalMs ms updating and checking sensor values

        // adding sensors to monitoring service
        for (Sensor *s : getAllSensors()) monitor_->addSensor(s);

        // connects
        SensorMonitorService::connect(monitor_, &SensorMonitorService::sensorOutOfRange, this, [this](const Sensor *sensor, double value) {
            /* theoretically, depending on the sensor and its priority, the SensorErrorHandler should decide whether the washing phase needs to be aborted
         * or not. But we just dont have the time to implement that rn, so we will take a shortcut and always stop the currently active wash phase on
         * a sensorOutOfRange signal*/
            // senErrHandler = new SensorErrorHandler();
            onSensorOutOfRange(sensor, value);
        });
    }
}

HardwareManager::~HardwareManager() {
    delete monitor_;

    delete mainPumpPressureSensor;
    delete waterTempSensor;
    delete waterPressureSensor;
    delete waterTankLevelSensor;
    delete waterTankValveSensor;
    delete soapTempSensor;
    delete soapPressureSensor;
    delete soapTankLevelSensor;
    delete soapTankValveSensor;
    delete insectRepellentTempSensor;
    delete insectRepellentPressureSensor;
    delete insectRepellentTankLevelSensor;
    delete insectRepellentTankValveSensor;
    delete polishTempSensor;
    delete polishPressureSensor;
    delete polishTankLevelSensor;
    delete polishTankValveSensor;
    delete foamWaxTempSensor;
    delete foamWaxPressureSensor;
    delete foamWaxTankLevelSensor;
    delete foamWaxTankValveSensor;

    delete dryerFanTiltSensor;
    delete dryerFrontTopUltrasonicSensor;
    delete dryerBackTopUltrasonicSensor;
    delete underbodyNozzleRod1TiltSensor;
    delete underbodyNozzleRod2TiltSensor;
    delete dryerFanAirflowSensor;
    delete heaterTempSensor;
    delete leftBrushPressureSensor;
    delete rightBrushPressureSensor;
    delete topBrushPressureSensor;
    delete rightWheelBrushPressureSensor;
    delete leftWheelBrushPressureSensor;
    delete rightWheelBrushRPMSensor;
    delete leftWheelBrushRPMSensor;
    delete portalPositionSensor;
    delete portalspeedSensor;
    delete brushLeftRPMSensor;
    delete brushRightRPMSensor;
    delete brushTopRPMSensor;
    delete rightPortalNozzle1Sensor;
    delete rightPortalNozzle2Sensor;
    delete rightPortalNozzle3Sensor;
    delete leftPortalNozzle1Sensor;
    delete leftPortalNozzle2Sensor;
    delete leftPortalNozzle3Sensor;
    delete topPortalNozzle1Sensor;
    delete topPortalNozzle2Sensor;
    delete topPortalNozzle3Sensor;
    delete portalWheelWashNozzle1Sensor;
    delete portalWheelWashNozzle2Sensor;
    delete underbodyTubeValveSensor;
    delete portalTubeValveSensor;
    delete portalWheelWashTubeValveSensor;
    delete portalSideUltrasonicSensor;
    delete portalTopUltrasonicSensor;
    delete washPlantFrontLightbarrier;
    delete washPlantBackLightbarrier;

    delete radarSensor;

    delete mainPump;
    delete underbodyNozzleRodMotor1;
    delete underbodyNozzleRodMotor2;
    delete rightPortalNozzle1;
    delete rightPortalNozzle2;
    delete rightPortalNozzle3;
    delete leftPortalNozzle1;
    delete leftPortalNozzle2;
    delete leftPortalNozzle3;
    delete topPortalNozzle1;
    delete topPortalNozzle2;
    delete topPortalNozzle3;
    delete heaterMain;
    delete dryerFan;
    delete dryerMoverMotor;
    delete brushMotorLeft;
    delete brushMotorRight;
    delete brushMotorTop;
    delete brushLeft;
    delete brushRight;
    delete brushTop;
    delete rightWheelBrushServoMotor;
    delete rightWheelBrushRPMMotor;
    delete leftWheelBrushServoMotor;
    delete leftWheelBrushRPMMotor;
    delete portalMoverMotor;
    delete underbodyTubeValve;
    delete portalTubeValve;
    delete portalWheelWashTubeValve;
    delete waterTankValve;
    delete soapTankValve;
    delete polishTankValve;
    delete foamWaxTankValve;
    delete insectRepellentTankValve;
    delete portalPositioningSignal;

    // WIP: THREAD IMPLEMENTATION ATTEMPTS
    /*monitorThread_->quit();
    monitorThread_->wait();
    delete monitorThread_;
    monitorThread_ = nullptr;*/
}

std::vector<Sensor *> HardwareManager::getAllSensors() {
    return {mainPumpPressureSensor,
            waterTempSensor,
            waterPressureSensor,
            waterTankLevelSensor,
            waterTankValveSensor,
            soapTempSensor,
            soapPressureSensor,
            soapTankLevelSensor,
            soapTankValveSensor,
            insectRepellentTempSensor,
            insectRepellentPressureSensor,
            insectRepellentTankLevelSensor,
            insectRepellentTankValveSensor,

            polishTempSensor,
            polishPressureSensor,
            polishTankLevelSensor,
            polishTankValveSensor,
            foamWaxTempSensor,
            foamWaxPressureSensor,
            foamWaxTankLevelSensor,
            foamWaxTankValveSensor,

            dryerFanTiltSensor,
            dryerFrontTopUltrasonicSensor,
            dryerBackTopUltrasonicSensor,
            underbodyNozzleRod1TiltSensor,
            underbodyNozzleRod2TiltSensor,
            dryerFanAirflowSensor,
            heaterTempSensor,
            leftBrushPressureSensor,
            rightBrushPressureSensor,
            topBrushPressureSensor,
            rightWheelBrushPressureSensor,
            leftWheelBrushPressureSensor,
            rightWheelBrushRPMSensor,
            leftWheelBrushRPMSensor,
            portalPositionSensor,
            portalspeedSensor,
            brushLeftRPMSensor,
            brushRightRPMSensor,
            brushTopRPMSensor,
            rightPortalNozzle1Sensor,
            rightPortalNozzle2Sensor,
            rightPortalNozzle3Sensor,
            leftPortalNozzle1Sensor,
            leftPortalNozzle2Sensor,
            leftPortalNozzle3Sensor,
            topPortalNozzle1Sensor,
            topPortalNozzle2Sensor,
            topPortalNozzle3Sensor,
            portalWheelWashNozzle1Sensor,
            portalWheelWashNozzle2Sensor,
            underbodyTubeValveSensor,
            portalTubeValveSensor,
            portalWheelWashTubeValveSensor,
            portalSideUltrasonicSensor,
            portalTopUltrasonicSensor,
            washPlantFrontLightbarrier,
            washPlantBackLightbarrier,
            radarSensor};
}

void HardwareManager::setSensorMonitorInterval(int intervalMs) {
    QMetaObject::invokeMethod(monitor_, [=]() { monitor_->startMonitoring(intervalMs); }, Qt::QueuedConnection);
    // Alternatively: Adding of a public slot called setInterval(int) in the SensorMonitorService and calling it via Signal or invokeMethod.
}

void HardwareManager::onSensorOutOfRange(const Sensor *sensor, double value) {
    if (parent() != nullptr)
        ((WashPlant *)parent())->emergencyStopViaSensor(sensor, value);
}
