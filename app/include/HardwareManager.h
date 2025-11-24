#pragma once

#include <QThread>
#include <vector>

#include "Actuator.h"
#include "Sensor.h"
#include "SensorMonitorService.h"
#include "ErrorSeverity.h"

class HardwareManager : public QObject {
    Q_OBJECT

private:
    SensorMonitorService *monitor_ = nullptr;
    QThread *monitorThread_;

public:
    Sensor *mainPumpPressureSensor;
    Sensor *waterTempSensor;
    Sensor *waterPressureSensor;
    Sensor *waterTankLevelSensor;
    Sensor *waterTankValveSensor;
    Sensor *soapTempSensor;
    Sensor *soapPressureSensor;
    Sensor *soapTankLevelSensor;
    Sensor *soapTankValveSensor;
    Sensor *insectRepellentTempSensor;
    Sensor *insectRepellentPressureSensor;
    Sensor *insectRepellentTankLevelSensor;
    Sensor *insectRepellentTankValveSensor;
    Sensor *polishTempSensor;
    Sensor *polishPressureSensor;
    Sensor *polishTankLevelSensor;
    Sensor *polishTankValveSensor;
    Sensor *foamWaxTempSensor;
    Sensor *foamWaxPressureSensor;
    Sensor *foamWaxTankLevelSensor;
    Sensor *foamWaxTankValveSensor;
    Sensor *dryerFanTiltSensor;
    Sensor *underbodyNozzleRod1TiltSensor;
    Sensor *underbodyNozzleRod2TiltSensor;
    Sensor *dryerFanAirflowSensor;
    Sensor *dryerFrontTopUltrasonicSensor;
    Sensor *dryerBackTopUltrasonicSensor;
    Sensor *heaterTempSensor;
    Sensor *leftBrushPressureSensor;
    Sensor *rightBrushPressureSensor;
    Sensor *topBrushPressureSensor;
    Sensor *rightWheelBrushPressureSensor;
    Sensor *leftWheelBrushPressureSensor;
    Sensor *rightWheelBrushRPMSensor;
    Sensor *leftWheelBrushRPMSensor;
    Sensor *portalPositionSensor;
    Sensor *portalspeedSensor;
    Sensor *brushLeftRPMSensor;
    Sensor *brushRightRPMSensor;
    Sensor *brushTopRPMSensor;
    Sensor *rightPortalNozzle1Sensor;
    Sensor *rightPortalNozzle2Sensor;
    Sensor *rightPortalNozzle3Sensor;
    Sensor *leftPortalNozzle1Sensor;
    Sensor *leftPortalNozzle2Sensor;
    Sensor *leftPortalNozzle3Sensor;
    Sensor *topPortalNozzle1Sensor;
    Sensor *topPortalNozzle2Sensor;
    Sensor *topPortalNozzle3Sensor;
    Sensor *portalWheelWashNozzle1Sensor;
    Sensor *portalWheelWashNozzle2Sensor;
    Sensor *underbodyTubeValveSensor;
    Sensor *portalTubeValveSensor;
    Sensor *portalWheelWashTubeValveSensor;
    Sensor *portalSideUltrasonicSensor;
    Sensor *portalTopUltrasonicSensor;
    Sensor *washPlantFrontLightbarrier;
    Sensor *washPlantBackLightbarrier;

    Sensor *radarSensor;

    Actuator *mainPump;
    Actuator *underbodyNozzleRodMotor1;
    Actuator *underbodyNozzleRodMotor2;
    Actuator *rightPortalNozzle1;
    Actuator *rightPortalNozzle2;
    Actuator *rightPortalNozzle3;
    Actuator *leftPortalNozzle1;
    Actuator *leftPortalNozzle2;
    Actuator *leftPortalNozzle3;
    Actuator *topPortalNozzle1;
    Actuator *topPortalNozzle2;
    Actuator *topPortalNozzle3;
    Actuator *heaterMain;
    Actuator *dryerFan;
    Actuator *dryerMoverMotor;
    Actuator *brushMotorLeft;
    Actuator *brushMotorRight;
    Actuator *brushMotorTop;
    Actuator *brushLeft;
    Actuator *brushRight;
    Actuator *brushTop;
    Actuator *rightWheelBrushServoMotor;
    Actuator *rightWheelBrushRPMMotor;
    Actuator *leftWheelBrushServoMotor;
    Actuator *leftWheelBrushRPMMotor;
    Actuator *portalMoverMotor;
    Actuator *underbodyTubeValve;
    Actuator *portalTubeValve;
    Actuator *portalWheelWashTubeValve;
    Actuator *waterTankValve;
    Actuator *soapTankValve;
    Actuator *polishTankValve;
    Actuator *foamWaxTankValve;
    Actuator *insectRepellentTankValve;
    Actuator *portalPositioningSignal;

    explicit HardwareManager(int intervalMs = 1000, QObject *parent = nullptr);  // every second
    ~HardwareManager();

    std::vector<Sensor *> getAllSensors();
    void setSensorMonitorInterval(int intervalMs);
    int getCurrSensorMonitorInterval() { return monitor_->getCurrMonitorInterval(); }
    SensorMonitorService* getSensorMonitorService() { return monitor_; }

public slots:
    void onSensorOutOfRange(const Sensor *sensor, double value);
};
