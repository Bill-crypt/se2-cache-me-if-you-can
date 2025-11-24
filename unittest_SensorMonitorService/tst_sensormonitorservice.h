#pragma once

#include <QtTest>
#include <QObject>
#include <QSignalSpy>
#include <QTimer>
#include <memory>

#include "SensorMonitorService.h"
#include "Sensor.h"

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

class tst_SensorMonitorService : public QObject
{
    Q_OBJECT

public:
    tst_SensorMonitorService();

private slots:
    // test fixture methods
    void initTestCase();
    void cleanupTestCase();
    void init();
    void cleanup();

    // constructor tests
    void testConstructor();

    // sensor management tests
    void testAddSensor();
    void testAddMultipleSensors();
    void testGetRegisteredSensors();

    // monitoring control tests
    void testStartMonitoring();
    void testStartMonitoringWithCustomInterval();
    void testStopMonitoring();
    void testIsMonitoring();

    // interval management tests
    void testGetCurrMonitorInterval();
    void testGetCurrMonitorIntervalSlot();

    // sensor checking tests
    void testCheckSensorsNormal();
    void testCheckSensorsOutOfRange();
    void testCheckSensorsMultipleOutOfRange();
    void testCheckSensorsMixed();

    // signal tests
    void testSensorOutOfRangeSignal();
    void testSensorOutOfRangeSignalMultiple();
    void testNoSignalWhenInRange();

    // timer tests
    void testTimerIntegration();
    void testTimerIntervalChange();

    // edge case tests
    void testEmptyMonitoring();
    void testMonitoringWithoutSensors();
    void testRestartMonitoring();

private:
    // helper methods
    std::unique_ptr<MockSensor> createMockSensor(const std::string& name,
                                                 SensorType type = SensorType::UNKNOWN,
                                                 double minVal = 0.0,
                                                 double maxVal = 100.0);
    void waitForSignal(QSignalSpy& spy, int expectedCount, int timeout = 1000);

    // test data
    std::unique_ptr<SensorMonitorService> m_monitorService;
    std::vector<std::unique_ptr<MockSensor>> m_mockSensors;
};
