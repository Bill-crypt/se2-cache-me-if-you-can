#pragma once

#include "HardwareManager.h"
#include "Sensor.h"
#include "Actuator.h"
#include "SensorMonitorService.h"
#include "WashPlant.h"
#include <QObject>
#include <QTimer>
#include <QVector>
#include <QtTest>
#include <QSignalSpy>
#include <memory>

class MockSensor : public Sensor {
private:
    bool mockOutOfRange_ = false;
    double mockValue_ = 0.0;

public:
    MockSensor(int id, const std::string& name, SensorType type,
               double minThreshold = 0.0, double maxThreshold = 100.0,
               ErrorSeverity errSeverity = ErrorSeverity::LOW)
        : Sensor(id, name, type, minThreshold, maxThreshold, errSeverity) {}

    bool isOutOfRange() const override {
        return mockOutOfRange_;
    }

    double readValue() const override {
        return mockValue_;
    }

    void setValue(double val) override {
        mockValue_ = val;
        Hardware::setValue(val);
    }

    // test helper methods
    void setMockOutOfRange(bool outOfRange) {
        mockOutOfRange_ = outOfRange;
    }

    void setMockValue(double value) {
        mockValue_ = value;
    }
};

class MockActuator : public Actuator {
private:
    bool isActivated_ = false;
    double lastSetValue_ = 0.0;

public:
    MockActuator(int id, const std::string& name, ActuatorType type)
        : Actuator(id, name, type) {}

    void setValue(double val) override {
        lastSetValue_ = val;
        isActivated_ = (val > 0.0);
        Hardware::setValue(val);
    }

    // test helper methods
    bool isActivated() const { return isActivated_; }
    double getLastSetValue() const { return lastSetValue_; }
    void reset() {
        isActivated_ = false;
        lastSetValue_ = 0.0;
        Hardware::setValue(0.0);
    }
};

class MockWashPlant : public WashPlant {
    Q_OBJECT

private:
    int emergencyStopCallCount_ = 0;
    const Sensor* lastSensor_ = nullptr;
    double lastValue_ = 0.0;
    bool isRunning_ = false;

public:
    MockWashPlant() = default;

    void emergencyStopViaSensor(const Sensor* sensor, double value) override {
        emergencyStopCallCount_++;
        lastSensor_ = sensor;
        lastValue_ = value;
        isRunning_ = false;
    }

    void start() { isRunning_ = true; }
    void stop() { isRunning_ = false; }

    // test helper methods
    int getEmergencyStopCallCount() const { return emergencyStopCallCount_; }
    const Sensor* getLastSensor() const { return lastSensor_; }
    double getLastValue() const { return lastValue_; }
    bool isRunning() const { return isRunning_; }

    void reset() {
        emergencyStopCallCount_ = 0;
        lastSensor_ = nullptr;
        lastValue_ = 0.0;
        isRunning_ = false;
    }
};

class tst_HardwareManager : public QObject
{
    Q_OBJECT

public:
    tst_HardwareManager();

private slots:
    // test fixture methods
    void initTestCase();
    void cleanupTestCase();
    void init();
    void cleanup();

    // constructor tests
    void testConstructorWithMonitoring();
    void testConstructorWithoutMonitoring();
    void testConstructorWithMonitorService();
    void testConstructorWithoutMonitorService();

    // sensor tests
    void testGetAllSensors();
    void testSensorCount();
    void testSensorNames();
    void testSensorTypes();
    void testSensorRanges();
    void testSensorMocking();

    // actuator tests
    void testActuatorCount();
    void testActuatorNames();
    void testActuatorTypes();
    void testActuatorMocking();

    // monitoring tests
    void testSetSensorMonitorInterval();
    void testGetCurrSensorMonitorInterval();
    void testSensorMonitoringSetup();

    // emergency stop tests
    void testOnSensorOutOfRange();
    void testSensorOutOfRangeSignalConnection();
    void testEmergencyStopWithMultipleSensors();

    // integration tests
    void testSensorMonitoringIntegration();

    // memory management tests
    void testDestructor();
    void testMemoryLeaks();

private:
    // helper methods
    void verifySensorExists(const std::string& name, SensorType type, double minVal, double maxVal);
    //void verifyActuatorExists(const std::string& name, ActuatorType type);
    int countSensorsByType(SensorType type);
    int countActuatorsByType(ActuatorType type);

    // mock creation helpers
    std::unique_ptr<MockSensor> createMockSensor(const std::string& name, SensorType type);
    std::unique_ptr<MockActuator> createMockActuator(const std::string& name, ActuatorType type);

    // test data verification
    void verifyHardwareManagerSetup();
    void verifyMockSetup();

    // test data
    std::unique_ptr<HardwareManager> m_hardwareManager;
    std::unique_ptr<MockWashPlant> m_mockWashPlant;

    // collections for easier cleanup
    std::vector<std::unique_ptr<MockSensor>> m_mockSensors;
    std::vector<std::unique_ptr<MockActuator>> m_mockActuators;
};
