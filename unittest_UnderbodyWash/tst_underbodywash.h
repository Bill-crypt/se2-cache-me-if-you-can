#pragma once

#include <QtTest>
#include <QObject>
#include <QSignalSpy>
#include <QTimer>
#include <memory>

#include "UnderbodyWash.h"
#include "HardwareManager.h"

class MockActuator : public Actuator {
public:
    MockActuator(const std::string& name)
        : Actuator(1024, name, ActuatorType::UNKNOWN) {}

    void setValue(double value) override{
        lastSetValue_ = value;
        Hardware::setValue(value);
    }

    double getLastSetValue() const { return lastSetValue_; }

private:
    double lastSetValue_ = 0.0;
};

class MockSensor : public Sensor {
public:
    MockSensor(const std::string& name)
        : Sensor(1024, name, SensorType::UNKNOWN, -90.0, 90.0) {}

    void setValue(double value) override {
        mockValue_ = value;
        Hardware::setValue(value);
    }

    double readValue() const override {
        return mockValue_;
    }

private:
    double mockValue_ = 0.0;
};

class MockHardwareManager : public HardwareManager {
public:
    MockHardwareManager() : HardwareManager(0, nullptr) {  // 0 = no sensor val monitoring
        // delete all sensors/actuators created by the base class
        deleteAllBaseClassHardware();

        // only create the hardware components relevant for UnderbodyWash as mocks
        initializeUnderbodyWashSpecificHardware();
    }

    virtual ~MockHardwareManager() {
        // mocks are automatically cleaned up by unique_ptr
        // base class destructor is also called, but since we deleted everything, that is OK
    }

    // getter methods for mock access
    MockActuator* getMockWaterTankValve() {
        return static_cast<MockActuator*>(waterTankValve);
    }
    MockActuator* getMockSoapTankValve() {
        return static_cast<MockActuator*>(soapTankValve);
    }
    MockActuator* getMockMainPump() {
        return static_cast<MockActuator*>(mainPump);
    }
    MockActuator* getMockUnderbodyTubeValve() {
        return static_cast<MockActuator*>(underbodyTubeValve);
    }
    MockActuator* getMockUnderbodyNozzleRodMotor1() {
        return static_cast<MockActuator*>(underbodyNozzleRodMotor1);
    }
    MockActuator* getMockUnderbodyNozzleRodMotor2() {
        return static_cast<MockActuator*>(underbodyNozzleRodMotor2);
    }

    MockSensor* getMockUnderbodyNozzleRod1TiltSensor() {
        return static_cast<MockSensor*>(underbodyNozzleRod1TiltSensor);
    }
    MockSensor* getMockUnderbodyNozzleRod2TiltSensor() {
        return static_cast<MockSensor*>(underbodyNozzleRod2TiltSensor);
    }

private:
    void deleteAllBaseClassHardware() {
        // delete all sensors
        delete mainPumpPressureSensor; mainPumpPressureSensor = nullptr;
        delete waterTempSensor; waterTempSensor = nullptr;
        delete waterPressureSensor; waterPressureSensor = nullptr;
        delete waterTankLevelSensor; waterTankLevelSensor = nullptr;
        delete waterTankValveSensor; waterTankValveSensor = nullptr;
        delete soapTempSensor; soapTempSensor = nullptr;
        delete soapPressureSensor; soapPressureSensor = nullptr;
        delete soapTankLevelSensor; soapTankLevelSensor = nullptr;
        delete soapTankValveSensor; soapTankValveSensor = nullptr;
        delete insectRepellentTempSensor; insectRepellentTempSensor = nullptr;
        delete insectRepellentPressureSensor; insectRepellentPressureSensor = nullptr;
        delete insectRepellentTankLevelSensor; insectRepellentTankLevelSensor = nullptr;
        delete insectRepellentTankValveSensor; insectRepellentTankValveSensor = nullptr;
        delete polishTempSensor; polishTempSensor = nullptr;
        delete polishPressureSensor; polishPressureSensor = nullptr;
        delete polishTankLevelSensor; polishTankLevelSensor = nullptr;
        delete polishTankValveSensor; polishTankValveSensor = nullptr;
        delete foamWaxTempSensor; foamWaxTempSensor = nullptr;
        delete foamWaxPressureSensor; foamWaxPressureSensor = nullptr;
        delete foamWaxTankLevelSensor; foamWaxTankLevelSensor = nullptr;
        delete foamWaxTankValveSensor; foamWaxTankValveSensor = nullptr;
        delete dryerFanTiltSensor; dryerFanTiltSensor = nullptr;
        delete dryerFanAirflowSensor; dryerFanAirflowSensor = nullptr;
        delete dryerFrontTopUltrasonicSensor; dryerFrontTopUltrasonicSensor = nullptr;
        delete dryerBackTopUltrasonicSensor; dryerBackTopUltrasonicSensor = nullptr;
        delete underbodyNozzleRod1TiltSensor; underbodyNozzleRod1TiltSensor = nullptr;
        delete underbodyNozzleRod2TiltSensor; underbodyNozzleRod2TiltSensor = nullptr;
        delete heaterTempSensor; heaterTempSensor = nullptr;
        delete leftBrushPressureSensor; leftBrushPressureSensor = nullptr;
        delete rightBrushPressureSensor; rightBrushPressureSensor = nullptr;
        delete topBrushPressureSensor; topBrushPressureSensor = nullptr;
        delete rightWheelBrushPressureSensor; rightWheelBrushPressureSensor = nullptr;
        delete leftWheelBrushPressureSensor; leftWheelBrushPressureSensor = nullptr;
        delete rightWheelBrushRPMSensor; rightWheelBrushRPMSensor = nullptr;
        delete leftWheelBrushRPMSensor; leftWheelBrushRPMSensor = nullptr;
        delete portalspeedSensor; portalspeedSensor = nullptr;
        delete portalPositionSensor; portalPositionSensor = nullptr;
        delete brushLeftRPMSensor; brushLeftRPMSensor = nullptr;
        delete brushRightRPMSensor; brushRightRPMSensor = nullptr;
        delete brushTopRPMSensor; brushTopRPMSensor = nullptr;
        delete rightPortalNozzle1Sensor; rightPortalNozzle1Sensor = nullptr;
        delete rightPortalNozzle2Sensor; rightPortalNozzle2Sensor = nullptr;
        delete rightPortalNozzle3Sensor; rightPortalNozzle3Sensor = nullptr;
        delete leftPortalNozzle1Sensor; leftPortalNozzle1Sensor = nullptr;
        delete leftPortalNozzle2Sensor; leftPortalNozzle2Sensor = nullptr;
        delete leftPortalNozzle3Sensor; leftPortalNozzle3Sensor = nullptr;
        delete topPortalNozzle1Sensor; topPortalNozzle1Sensor = nullptr;
        delete topPortalNozzle2Sensor; topPortalNozzle2Sensor = nullptr;
        delete topPortalNozzle3Sensor; topPortalNozzle3Sensor = nullptr;
        delete portalWheelWashNozzle1Sensor; portalWheelWashNozzle1Sensor = nullptr;
        delete portalWheelWashNozzle2Sensor; portalWheelWashNozzle2Sensor = nullptr;
        delete underbodyTubeValveSensor; underbodyTubeValveSensor = nullptr;
        delete portalTubeValveSensor; portalTubeValveSensor = nullptr;
        delete portalWheelWashTubeValveSensor; portalWheelWashTubeValveSensor = nullptr;
        delete portalTopUltrasonicSensor; portalTopUltrasonicSensor = nullptr;
        delete portalSideUltrasonicSensor; portalSideUltrasonicSensor = nullptr;
        delete washPlantFrontLightbarrier; washPlantFrontLightbarrier = nullptr;
        delete washPlantBackLightbarrier; washPlantBackLightbarrier = nullptr;
        delete radarSensor; radarSensor = nullptr;

        // delete all actuators
        delete underbodyNozzleRodMotor1; underbodyNozzleRodMotor1 = nullptr;
        delete underbodyNozzleRodMotor2; underbodyNozzleRodMotor2 = nullptr;
        delete dryerMoverMotor; dryerMoverMotor = nullptr;
        delete dryerFan; dryerFan = nullptr;
        delete rightPortalNozzle1; rightPortalNozzle1 = nullptr;
        delete rightPortalNozzle2; rightPortalNozzle2 = nullptr;
        delete rightPortalNozzle3; rightPortalNozzle3 = nullptr;
        delete leftPortalNozzle1; leftPortalNozzle1 = nullptr;
        delete leftPortalNozzle2; leftPortalNozzle2 = nullptr;
        delete leftPortalNozzle3; leftPortalNozzle3 = nullptr;
        delete topPortalNozzle1; topPortalNozzle1 = nullptr;
        delete topPortalNozzle2; topPortalNozzle2 = nullptr;
        delete topPortalNozzle3; topPortalNozzle3 = nullptr;
        delete heaterMain; heaterMain = nullptr;
        delete brushMotorLeft; brushMotorLeft = nullptr;
        delete brushMotorRight; brushMotorRight = nullptr;
        delete brushMotorTop; brushMotorTop = nullptr;
        delete brushLeft; brushLeft = nullptr;
        delete brushRight; brushRight = nullptr;
        delete brushTop; brushTop = nullptr;
        delete rightWheelBrushServoMotor; rightWheelBrushServoMotor = nullptr;
        delete rightWheelBrushRPMMotor; rightWheelBrushRPMMotor = nullptr;
        delete leftWheelBrushServoMotor; leftWheelBrushServoMotor = nullptr;
        delete leftWheelBrushRPMMotor; leftWheelBrushRPMMotor = nullptr;
        delete underbodyTubeValve; underbodyTubeValve = nullptr;
        delete portalWheelWashTubeValve; portalWheelWashTubeValve = nullptr;
        delete soapTankValve; soapTankValve = nullptr;
        delete polishTankValve; polishTankValve = nullptr;
        delete foamWaxTankValve; foamWaxTankValve = nullptr;
        delete insectRepellentTankValve; insectRepellentTankValve = nullptr;
        delete portalPositioningSignal; portalPositioningSignal = nullptr;
        delete waterTankValve; waterTankValve = nullptr;
        delete mainPump; mainPump = nullptr;
        delete portalTubeValve; portalTubeValve = nullptr;
        delete portalMoverMotor; portalMoverMotor = nullptr;
    }

    void initializeUnderbodyWashSpecificHardware() {
        // only create the actuators relevant for UnderbodyWash
        waterTankValve = new MockActuator("WaterTankValve");
        soapTankValve = new MockActuator("SoapTankValve");
        mainPump = new MockActuator("MainPump");
        underbodyTubeValve = new MockActuator("UnderbodyTubeValve");
        underbodyNozzleRodMotor1 = new MockActuator("UnderbodyNozzleRodMotor1");
        underbodyNozzleRodMotor2 = new MockActuator("UnderbodyNozzleRodMotor2");

        // only create the sensors relevant for UnderbodyWash
        underbodyNozzleRod1TiltSensor = new MockSensor("UnderbodyNozzleRod1TiltSensor");
        underbodyNozzleRod2TiltSensor = new MockSensor("UnderbodyNozzleRod2TiltSensor");
    }
};

class tst_UnderbodyWash : public QObject
{
    Q_OBJECT

public:
    tst_UnderbodyWash();

private slots:
    // test fixture methods
    void initTestCase();          // called before the first test function
    void cleanupTestCase();       // called after the last test function
    void init();                  // called before each test function
    void cleanup();               // called after each test function

    // constructor tests
    void testConstructor();

    // hardware initialization tests
    void testInitializeHardwareFirstRun();
    void testInitializeHardwareSecondRun();
    void testShutdownHardware();

    // phase execution tests
    void testStartPhase();
    void testRunPhase();
    void testDualPhaseExecution();

    // rod controller tests
    void testRodControllerSetup();
    void testRod1DirectionChange();
    void testRod2DirectionChange();
    void testRodPositionMonitoring();

    // timing tests
    void testPhaseDuration();
    void testSensorTimerInterval();

    // signal tests
    void testPhaseFinishedSignal();

    // edge case tests
    void testStopPhase();
    void testStopDuringSecondPhase();

private:
    // helper methods
    void simulateRod1AtPositiveLimit();
    void simulateRod1AtNegativeLimit();
    void simulateRod2AtPositiveLimit();
    void simulateRod2AtNegativeLimit();
    void simulateRodAtNeutralPosition(int rodNumber);
    void waitForPhaseTransition();

    // test data
    std::unique_ptr<MockHardwareManager> m_mockHardwareManager;
    std::unique_ptr<UnderbodyWash> m_underbodyWash;
};
