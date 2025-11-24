#include "tst_washplant.h"

#include <QApplication>

tst_WashPlant::tst_WashPlant()
    : m_washPlant(nullptr), m_mockHardwareManager(nullptr), m_mockSensor(nullptr) {
}

void tst_WashPlant::initTestCase() {
    // setup any global test data if needed
}

void tst_WashPlant::cleanupTestCase() {
    // cleanup global test data
}

void tst_WashPlant::init() {
    // create fresh instances for each test
    m_mockHardwareManager = std::make_unique<MockHardwareManager>();
    auto mockEnumUtils = std::make_unique<MockEnumUtilsWrapper>();
    m_washPlant = std::make_unique<WashPlant>(nullptr, m_mockHardwareManager.get(), nullptr, std::move(mockEnumUtils));
    m_mockSensor = new MockSensor("TestSensor");
}

void tst_WashPlant::cleanup() {
    // clean up after each test
    m_washPlant.reset();
    m_mockHardwareManager.reset();
    delete m_mockSensor;
    m_mockSensor = nullptr;
}

void tst_WashPlant::testConstructor() {
    // test constructor, should create valid WashPlant
    auto testHwManager = std::make_unique<MockHardwareManager>();
    auto testWashPlant = std::make_unique<WashPlant>(nullptr, testHwManager.get());

    QVERIFY(testWashPlant != nullptr);
    QVERIFY(testWashPlant->getIsFirstPhase() == true); // should start as first phase
    QCOMPARE(testWashPlant->getNextPhase(), WashphaseType::NONE); // should have no phases initially
}

void tst_WashPlant::testSetPhasesValid() {
    // test setting valid phase
    std::vector<std::string> validPhases = {"ACTIVE_FOAM"};

    m_washPlant->setPhases(validPhases);

    // check that phase was set
    QCOMPARE(m_washPlant->getNextPhase(), WashphaseType::ACTIVE_FOAM);
}

void tst_WashPlant::testSetPhasesEmpty() {
    // test setting empty phase list
    std::vector<std::string> emptyPhases;

    m_washPlant->setPhases(emptyPhases);

    QCOMPARE(m_washPlant->getNextPhase(), WashphaseType::NONE);
}

void tst_WashPlant::testSetPhasesMultiple() {
    // test setting multiple phases and checking order
    std::vector<std::string> phases = {"PRE_WASH", "MAIN_WASH", "RINSE"};

    m_washPlant->setPhases(phases);

    // first phase should be PRE_WASH (should be in reverse order due to stack --> first in list, last on stack)
    QCOMPARE(m_washPlant->getNextPhase(), WashphaseType::PRE_WASH);
}

void tst_WashPlant::testSetPhasesInvalidPhases() {
    // test setting phases with some invalid entries
    std::vector<std::string> mixedPhases = {"ACTIVE_FOAM", "INVALID_PHASE", "RINSE"};

    m_washPlant->setPhases(mixedPhases);

    // should still have valid phases, invalid ones should be filtered out (skipped)
    QVERIFY(m_washPlant->getWashphasesSize() == 2);
}

void tst_WashPlant::testGetPortalValues() {
    // test getting portal values
    PortalValues values = m_washPlant->getPortalValues();

    // Check that default values are set (all should be 1.0 based on header)
    QCOMPARE(values.frontWheelStartPositionX, 1.0);
    QCOMPARE(values.frontWheelStartPositionY, 1.0);
    QCOMPARE(values.startOfVehicleX, 1.0);
    QCOMPARE(values.endOfVehicleX, 1.0);
}

void tst_WashPlant::testStartWithOnePhase() {
    // create moc factory
    auto mockFactory = [](WashphaseType type, HardwareManager* hwm, WashPlant* plant) -> Washphase* {
        return new MockWashphase(EnumUtils::toString(type), type, plant, hwm);
    };

    m_washPlant->setWashphaseFactory(mockFactory);

    std::vector<std::string> phases = {"INSECT_REPELLENT"};
    m_washPlant->setPhases(phases);

    QSignalSpy phaseStartedSpy(m_washPlant.get(), &WashPlant::phaseStarted);
    QSignalSpy phaseFinishedSpy(m_washPlant.get(), &WashPlant::phaseFinished);

    m_washPlant->start();

    // wait for signals
    if (phaseStartedSpy.count() == 0) {
        QVERIFY(phaseStartedSpy.wait(100));
    }
    QCOMPARE(phaseStartedSpy.count(), 1);

    if (phaseFinishedSpy.count() == 0) {
        QVERIFY(phaseFinishedSpy.wait(100));
    }
    QCOMPARE(phaseFinishedSpy.count(), 1);
}

void tst_WashPlant::testStartWithMultiplePhases() {
    // create moc factory
    auto mockFactory = [](WashphaseType type, HardwareManager* hwm, WashPlant* plant) -> Washphase* {
        return new MockWashphase(EnumUtils::toString(type), type, plant, hwm);
    };

    m_washPlant->setWashphaseFactory(mockFactory);

    std::vector<std::string> phases = {"ACTIVE_FOAM", "RINSE"};
    m_washPlant->setPhases(phases);

    QSignalSpy phaseStartedSpy(m_washPlant.get(), &WashPlant::phaseStarted);
    QSignalSpy phaseFinishedSpy(m_washPlant.get(), &WashPlant::phaseFinished);

    m_washPlant->start();

    // wait for signals
    if (phaseStartedSpy.count() == 0 || phaseStartedSpy.count() == 1) {
        QVERIFY(phaseStartedSpy.wait(100));
    }
    QCOMPARE(phaseStartedSpy.count(), 2);

    if (phaseFinishedSpy.count() == 0 || phaseFinishedSpy.count() == 1) {
        QVERIFY(phaseFinishedSpy.wait(100));
    }
    QCOMPARE(phaseFinishedSpy.count(), 2);
}

void tst_WashPlant::testStartWithoutPhases() {
    // test starting with no phases
    QSignalSpy allFinishedSpy(m_washPlant.get(), &WashPlant::allPhasesFinished);

    m_washPlant->start(); // no phases set, direct start

    // should emit allPhasesFinished immediately
    QCOMPARE(allFinishedSpy.count(), 1);
}

void tst_WashPlant::testGetNextPhaseWithPhases() {
    // NOTE: basically the same test as testSetPhasesMultiple
    // test getting next phase when phases exist
    std::vector<std::string> phases = {"PRE_WASH", "MAIN_WASH"};
    m_washPlant->setPhases(phases);

    QCOMPARE(m_washPlant->getNextPhase(), WashphaseType::PRE_WASH);
}

void tst_WashPlant::testGetNextPhaseEmpty() {
    // Test getting next phase when no phases exist
    QCOMPARE(m_washPlant->getNextPhase(), WashphaseType::NONE);
}

void tst_WashPlant::testGetSetIsFirstPhase() {
    // test getter and setter for first phase flag
    QVERIFY(m_washPlant->getIsFirstPhase() == true); // default should be true

    m_washPlant->setIsFirstPhase(false);
    QVERIFY(m_washPlant->getIsFirstPhase() == false);

    m_washPlant->setIsFirstPhase(true);
    QVERIFY(m_washPlant->getIsFirstPhase() == true);
}

void tst_WashPlant::testEmergencyStopViaSensor() {
    // test emergency stop via sensor
    auto mockMsgBox = std::make_unique<MockMessageBox>();
    MockMessageBox* msgBoxPtr = mockMsgBox.get(); // keep reference
    m_washPlant->setMessageBox(std::move(mockMsgBox));

    std::vector<std::string> phases = {"ACTIVE_FOAM"};
    m_washPlant->setPhases(phases);

    // trigger emergency stop
    m_washPlant->emergencyStopViaSensor((Sensor *)m_mockSensor, 999.0);

    // check that dialog has been shown
    QCOMPARE(msgBoxPtr->getCallCount(), 1);
    QVERIFY(msgBoxPtr->getLastMessage().contains("TestSensor"));
    QVERIFY(msgBoxPtr->getLastMessage().contains("999"));

    // check that emergency stop status has been set
    QCOMPARE(m_washPlant->getNextPhase(), WashphaseType::NONE); // phases should be cleared
}

void tst_WashPlant::testEmergencyStopViaStopButton() {
    // test emergency stop via stop button
    auto mockMsgBox = std::make_unique<MockMessageBox>();
    MockMessageBox* msgBoxPtr = mockMsgBox.get(); // keep reference
    m_washPlant->setMessageBox(std::move(mockMsgBox));

    std::vector<std::string> phases = {"MAIN_WASH"};
    m_washPlant->setPhases(phases);

    // trigger emergency stop
    m_washPlant->emergencyStopViaStopButton();

    // check that dialog has been shown
    QCOMPARE(msgBoxPtr->getCallCount(), 1);
    QVERIFY(msgBoxPtr->getLastMessage().contains("emergency stop button press"));

    // check that emergency stop status has been set
    QCOMPARE(m_washPlant->getNextPhase(), WashphaseType::NONE); // phases should be cleared
}

void tst_WashPlant::testPhaseStartedSignal() {
    // redundant test cuz basically already tested in all phase related tests, e.g. testStartWithMultiplePhases
    // test that phaseStarted signal is emitted
    QSignalSpy phaseStartedSpy(m_washPlant.get(), &WashPlant::phaseStarted);

    std::vector<std::string> phases = {"ACTIVE_FOAM"};
    m_washPlant->setPhases(phases);

    m_washPlant->start();

    QCOMPARE(phaseStartedSpy.count(), 1);
}

void tst_WashPlant::testAllPhasesFinishedSignal() {
    // test that allPhasesFinished signal is emitted when no phases
    QSignalSpy allFinishedSpy(m_washPlant.get(), &WashPlant::allPhasesFinished);

    m_washPlant->start(); // no phases set

    QCOMPARE(allFinishedSpy.count(), 1);
}

std::vector<std::string> tst_WashPlant::createValidPhaseList() {
    return {"ACTIVE_FOAM", "PRE_WASH", "MAIN_WASH", "RINSE", "POLISH"};
}

std::vector<std::string> tst_WashPlant::createMixedPhaseList() {
    return {"ACTIVE_FOAM", "INVALID_PHASE", "MAIN_WASH", "ANOTHER_INVALID", "RINSE"};
}

// register test class with Qt's test framework
QTEST_MAIN(tst_WashPlant)
