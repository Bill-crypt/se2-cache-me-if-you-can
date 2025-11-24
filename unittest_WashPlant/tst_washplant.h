#pragma once

#include <QtTest>
#include <QObject>
#include <QSignalSpy>
#include <QTimer>
#include <memory>

#include "WashPlant.h"
#include "HardwareManager.h"
#include "Washphase.h"

// moc classes
class MockSensor : public Sensor {
public:
    MockSensor(const std::string& name) : Sensor(1024, name, SensorType::UNKNOWN, 0.0, 100.0) {}
};

class MockHardwareManager : public HardwareManager {
public:
    MockHardwareManager() : HardwareManager(0, nullptr) {}
    virtual ~MockHardwareManager() = default;
};

class MockWashphase : public Washphase {
    Q_OBJECT
private:
    bool started_ = false;

public:
    MockWashphase(const QString& name, const WashphaseType& type, WashPlant* plant, HardwareManager* hwM)
        : Washphase(hwM, plant) {
        this->name = name;
        this->type = type;
    }

    void start() override {
        started_ = true;
        // simulate asynchronous termination
        QTimer::singleShot(10, this, [this]() {
            emit phaseFinished(this->type);
        });
    }

    void stop() override { }
    QString getName() const { return name; }
    bool wasStarted() const { return started_; }
};

class tst_WashPlant : public QObject
{
    Q_OBJECT

public:
    tst_WashPlant();

private slots:
    // test fixture methods
    void initTestCase();          // called before the first test function
    void cleanupTestCase();       // called after the last test function
    void init();                  // called before each test function
    void cleanup();               // called after each test function

    // constructor tests
    void testConstructor();

    // setPhases tests
    void testSetPhasesValid();
    void testSetPhasesEmpty();
    void testSetPhasesMultiple();
    void testSetPhasesInvalidPhases();

    // getPortalValues tests
    void testGetPortalValues();

    // start tests
    void testStartWithOnePhase();
    void testStartWithMultiplePhases();
    void testStartWithoutPhases();

    // getNextPhase tests
    void testGetNextPhaseWithPhases();
    void testGetNextPhaseEmpty();

    // isFirstPhase tests
    void testGetSetIsFirstPhase();

    // emergencyStop tests
    void testEmergencyStopViaSensor();
    void testEmergencyStopViaStopButton();

    // signal tests
    void testPhaseStartedSignal();
    void testAllPhasesFinishedSignal();

private:
    // helper methods
    std::vector<std::string> createValidPhaseList();
    std::vector<std::string> createMixedPhaseList(); // valid and invalid phases

    // test data
    std::unique_ptr<WashPlant> m_washPlant;
    std::unique_ptr<MockHardwareManager> m_mockHardwareManager;
    const MockSensor* m_mockSensor;
};
