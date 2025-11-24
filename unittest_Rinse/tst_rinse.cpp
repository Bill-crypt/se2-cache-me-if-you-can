#include "tst_rinse.h"

#include <QApplication>

tst_Rinse::tst_Rinse() : m_mockHardwareManager(nullptr), m_mockWashPlant(nullptr), m_rinse(nullptr) {}

void tst_Rinse::initTestCase() {
    // setup any global test data if needed
}

void tst_Rinse::cleanupTestCase() {
    // cleanup global test data
}

void tst_Rinse::init() {
    // create fresh instances for each test
    m_mockHardwareManager = std::make_unique<MockHardwareManager>();
    m_mockWashPlant = std::make_unique<MockWashPlant>(m_mockHardwareManager.get());
    m_rinse = std::make_unique<Rinse>(m_mockHardwareManager.get(), m_mockWashPlant.get());
}

void tst_Rinse::cleanup() {
    // clean up after each test
    m_rinse.reset();
    m_mockWashPlant.reset();
    m_mockHardwareManager.reset();
}

void tst_Rinse::testConstructor() {
    // test constructor creates valid Rinse object
    auto testHwManager = std::make_unique<MockHardwareManager>();
    auto testWashPlant = std::make_unique<MockWashPlant>(testHwManager.get());
    auto testRinse = std::make_unique<Rinse>(testHwManager.get(), testWashPlant.get());

    QVERIFY(testRinse != nullptr);
    QCOMPARE(testRinse->getName(), QString("Rinse"));
}

void tst_Rinse::testInitializeHardware() {
    // test that initializeHardware sets correct values
    simulatePortalAtStartPosition();
    simulateVehicleDetection();

    // start the rinse phase, this will trigger initializeHardware when vehicle is detected
    m_rinse->start();

    // wait for some time for the phase to detect vehicle and initialize hardware
    QTest::qWait(50);

    // check that hardware was initialized correctly
    QCOMPARE(m_mockHardwareManager->getMockWaterTankValve()->getLastSetValue(), 100.0);
    QCOMPARE(m_mockHardwareManager->getMockMainPump()->getLastSetValue(), 2.0);
    QCOMPARE(m_mockHardwareManager->getMockPortalTubeValve()->getLastSetValue(), 100.0);
}

void tst_Rinse::testShutdownHardware() {
    // test that shutdownHardware closes all valves and stops motors
    simulatePortalAtStartPosition();
    simulateVehicleDetection();

    m_rinse->start();
    QTest::qWait(50);  // let it initialize

    // now stop the phase, this should trigger shutdownHardware
    m_rinse->stop();

    // check that all hardware was shut down
    QCOMPARE(m_mockHardwareManager->getMockWaterTankValve()->getLastSetValue(), 0.0);
    QCOMPARE(m_mockHardwareManager->getMockMainPump()->getLastSetValue(), 0.0);
    QCOMPARE(m_mockHardwareManager->getMockPortalTubeValve()->getLastSetValue(), 0.0);
    QCOMPARE(m_mockHardwareManager->getMockPortalMoverMotor()->getLastSetValue(), 0.0);
}

void tst_Rinse::testStartPhaseWhenPortalInPosition() {
    // test starting when portal is already in correct position
    simulatePortalAtStartPosition();

    m_rinse->start();

    // portal should move forward immediately
    QCOMPARE(m_mockHardwareManager->getMockPortalMoverMotor()->getLastSetValue(), 1.0);
}

void tst_Rinse::testStartPhaseWhenPortalNotInPosition() {
    // test starting when portal needs to move to start position first
    simulatePortalNotAtStartPosition();

    m_rinse->start();

    // portal should move backward to start position first
    QCOMPARE(m_mockHardwareManager->getMockPortalMoverMotor()->getLastSetValue(), -1.0);
}

void tst_Rinse::testPortalMovement() {
    // test portal movement sequence
    simulatePortalNotAtStartPosition();

    m_rinse->start();

    // initially moves backward to start position
    QCOMPARE(m_mockHardwareManager->getMockPortalMoverMotor()->getLastSetValue(), -1.0);

    // simulate portal reaching start position
    m_mockHardwareManager->getMockPortalPositionSensor()->setValue(1.0);
    QTest::qWait(50);  // Wait for timer to trigger

    // now should move forward
    QCOMPARE(m_mockHardwareManager->getMockPortalMoverMotor()->getLastSetValue(), 1.0);
}

void tst_Rinse::testVehicleDetection() {
    // test vehicle detection logic
    simulatePortalAtStartPosition();

    m_rinse->start();

    // initially, no vehicle detected (sensor reads high value)
    m_mockHardwareManager->getMockPortalSideUltrasonicSensor()->setValue(1.0);

    // simulate vehicle detection (sensor reads low value)
    simulateVehicleDetection();
    QTest::qWait(50);

    // hardware should be initialized when vehicle is detected
    QCOMPARE(m_mockHardwareManager->getMockWaterTankValve()->getLastSetValue(), 100.0);
}

void tst_Rinse::testPhaseCompletion() {
    // test complete phase execution
    simulatePortalAtStartPosition();

    QSignalSpy phaseFinishedSpy(m_rinse.get(), &Rinse::phaseFinished);

    m_rinse->start();

    // simulate complete wash cycle
    simulateVehicleDetection();
    QTest::qWait(50);

    simulateEndOfVehicleDetection();
    QTest::qWait(50);

    // simulate vehicle detection again (going back)
    simulateVehicleDetection();
    QTest::qWait(50);

    simulateEndOfVehicleDetection();
    QTest::qWait(50);

    // simulate portal back at start position
    m_mockHardwareManager->getMockPortalPositionSensor()->setValue(1.0);
    QTest::qWait(50);

    // phase should be finished
    QVERIFY(phaseFinishedSpy.count() > 0);
}

void tst_Rinse::testPhaseFinishedSignal() {
    // test that phaseFinished signal is emitted with correct type
    QSignalSpy phaseFinishedSpy(m_rinse.get(), &Rinse::phaseFinished);

    m_rinse->stop();  // direct stop should emit signal

    QCOMPARE(phaseFinishedSpy.count(), 1);

    // check signal argument
    QList<QVariant> arguments = phaseFinishedSpy.takeFirst();
    WashphaseType emittedType = arguments.at(0).value<WashphaseType>();
    QCOMPARE(emittedType, WashphaseType::RINSE);
}

void tst_Rinse::testStopPhase() {
    // test stopping the phase
    simulatePortalAtStartPosition();

    m_rinse->start();
    QTest::qWait(50);

    QSignalSpy phaseFinishedSpy(m_rinse.get(), &Rinse::phaseFinished);

    m_rinse->stop();

    // should emit phaseFinished signal
    QCOMPARE(phaseFinishedSpy.count(), 1);

    // hardware should be shut down
    QCOMPARE(m_mockHardwareManager->getMockWaterTankValve()->getLastSetValue(), 0.0);
    QCOMPARE(m_mockHardwareManager->getMockMainPump()->getLastSetValue(), 0.0);
    QCOMPARE(m_mockHardwareManager->getMockPortalTubeValve()->getLastSetValue(), 0.0);
    QCOMPARE(m_mockHardwareManager->getMockPortalMoverMotor()->getLastSetValue(), 0.0);
}

// helper methods
void tst_Rinse::simulatePortalAtStartPosition() {
    // portal is at start position (within tolerance)
    m_mockHardwareManager->getMockPortalPositionSensor()->setValue(1.0);
}

void tst_Rinse::simulatePortalNotAtStartPosition() {
    // portal is not at start position
    m_mockHardwareManager->getMockPortalPositionSensor()->setValue(3.0);
}

void tst_Rinse::simulateVehicleDetection() {
    // vehicle detected (ultrasonic sensor reads low value)
    m_mockHardwareManager->getMockPortalSideUltrasonicSensor()->setValue(0.1);
}

void tst_Rinse::simulateEndOfVehicleDetection() {
    // end of vehicle detected (ultrasonic sensor reads high value again)
    m_mockHardwareManager->getMockPortalSideUltrasonicSensor()->setValue(0.95);
}

// register test class with Qt's test framework
QTEST_MAIN(tst_Rinse)
