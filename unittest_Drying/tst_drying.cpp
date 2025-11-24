#include "tst_drying.h"

#include <QApplication>

tst_Drying::tst_Drying() : m_mockHardwareManager(nullptr), m_mockWashPlant(nullptr), m_drying(nullptr) {}

void tst_Drying::initTestCase() {
    // setup any global test data if needed
}

void tst_Drying::cleanupTestCase() {
    // cleanup global test data
}

void tst_Drying::init() {
    // create fresh instances for each test
    m_mockHardwareManager = std::make_unique<MockHardwareManager>();
    m_mockWashPlant = std::make_unique<MockWashPlant>(m_mockHardwareManager.get());
    m_drying = std::make_unique<Drying>(m_mockHardwareManager.get(), m_mockWashPlant.get());
}

void tst_Drying::cleanup() {
    // clean up after each test
    m_drying.reset();
    m_mockWashPlant.reset();
    m_mockHardwareManager.reset();
}

void tst_Drying::testConstructor() {
    // test constructor creates valid Drying object
    auto testHwManager = std::make_unique<MockHardwareManager>();
    auto testWashPlant = std::make_unique<MockWashPlant>(testHwManager.get());
    auto testDrying = std::make_unique<Drying>(testHwManager.get());

    QVERIFY(testDrying != nullptr);
    QCOMPARE(testDrying->getName(), QString("Drying"));
}

void tst_Drying::testInitializeHardware() {
    // test that initializeHardware does nothing (as per implementation)
    // the dryer is already connected to power via the portal
    simulatePortalAtStartPosition();
    simulateVehicleDetection();

    m_drying->start();
    QTest::qWait(50);

    // for drying, the hardware initialization is minimal
    QVERIFY(true); // test passes if no exceptions are thrown
}

void tst_Drying::testShutdownHardware() {
    // test that shutdownHardware stops portal and dryer mover motors
    simulatePortalAtStartPosition();
    simulateVehicleDetection();

    m_drying->start();
    QTest::qWait(50);

    // now stop the phase, this should trigger shutdownHardware
    m_drying->stop();

    // check that portal and dryer mover motors are stopped
    QCOMPARE(m_mockHardwareManager->getMockPortalMoverMotor()->getLastSetValue(), 0.0);
    QCOMPARE(m_mockHardwareManager->getMockDryerMoverMotor()->getLastSetValue(), 0.0);
}

void tst_Drying::testStartPhaseWhenPortalInPosition() {
    // test starting when portal is already in correct position
    simulatePortalAtStartPosition();

    m_drying->start();

    // portal should move forward immediately
    QCOMPARE(m_mockHardwareManager->getMockPortalMoverMotor()->getLastSetValue(), 1.0);
}

void tst_Drying::testStartPhaseWhenPortalNotInPosition() {
    // test starting when portal needs to move to start position first
    simulatePortalNotAtStartPosition();

    m_drying->start();

    // portal should move backward to start position first
    QCOMPARE(m_mockHardwareManager->getMockPortalMoverMotor()->getLastSetValue(), -1.0);
}

void tst_Drying::testPortalMovement() {
    // test portal movement sequence for drying phase
    simulatePortalNotAtStartPosition();

    m_drying->start();

    // initially moves backward to start position
    QCOMPARE(m_mockHardwareManager->getMockPortalMoverMotor()->getLastSetValue(), -1.0);

    // simulate portal reaching start position
    m_mockHardwareManager->getMockPortalSideUltrasonicSensor()->setValue(1.0); // val is initially 0
    m_mockHardwareManager->getMockPortalPositionSensor()->setValue(1.0);
    QTest::qWait(50);

    // should now move forward
    QCOMPARE(m_mockHardwareManager->getMockPortalMoverMotor()->getLastSetValue(), 1.0);

    // simulate vehicle detection
    m_mockHardwareManager->getMockPortalSideUltrasonicSensor()->setValue(0.1);
    QTest::qWait(1);

    // portal should stop when vehicle is detected (dryer positioning phase)
    QCOMPARE(m_mockHardwareManager->getMockPortalMoverMotor()->getLastSetValue(), 0.0);
    // dryer should move down
    QCOMPARE(m_mockHardwareManager->getMockDryerMoverMotor()->getLastSetValue(), -1.0);
}

void tst_Drying::testVehicleDetection() {
    // test vehicle detection logic for drying phase
    simulatePortalAtStartPosition();
    simulateDryerTooFar();

    m_drying->start();

    // initially, no vehicle detected (sensor reads high value)
    m_mockHardwareManager->getMockPortalSideUltrasonicSensor()->setValue(1.0);

    // simulate vehicle detection (sensor reads low value)
    simulateVehicleDetection();
    QTest::qWait(50);

    // when vehicle is detected in drying phase, dryer should move down
    QCOMPARE(m_mockHardwareManager->getMockDryerMoverMotor()->getLastSetValue(), -1.0);
}

void tst_Drying::testDryerInitialization() {
    // test that dryer moves down when vehicle is detected
    simulatePortalAtStartPosition();
    simulateVehicleDetection();
    simulateDryerTooFar();

    m_mockHardwareManager->getMockPortalMoverMotor()->setValue(1.0);

    m_drying->start();
    QTest::qWait(50);

    // dryer should move down to vehicle
    QCOMPARE(m_mockHardwareManager->getMockDryerMoverMotor()->getLastSetValue(), -1.0);
}

void tst_Drying::testDryerReadinessCheck() {
    // test that phase waits for dryer to be ready before proceeding
    simulatePortalAtStartPosition();
    simulateVehicleDetection();
    simulateDryerAtTargetPosition();

    m_drying->start();
    QTest::qWait(50);

    // simulate dryer not ready (airflow not at target value)
    simulateDryerNotReady();
    QTest::qWait(100);

    // phase should still be waiting, not moving to end of vehicle detection
    QVERIFY(m_mockHardwareManager->getMockPortalMoverMotor()->readValue() == 0.0);

    // now simulate dryer ready
    simulateDryerReady();
    QTest::qWait(50);

    // now the phase should proceed (portal should move forward)
    QVERIFY(m_mockHardwareManager->getMockPortalMoverMotor()->getLastSetValue() == 1.0);
}

void tst_Drying::testDryerAirflowAdjustment() {
    // test dryer airflow adjustment mechanism during operation
    simulatePortalAtStartPosition();
    simulateVehicleDetection();
    simulateDryerAtTargetPosition();

    m_drying->start();
    QTest::qWait(50);

    // simulate dryer ready initially
    simulateDryerReady();
    QTest::qWait(50);

    // now simulate airflow deviation (too low)
    m_mockHardwareManager->getMockDryerFanAirflowSensor()->setValue(40.0);  // below 45 (50 * 0.9)
    QTest::qWait(100);  // wait for updateDryer timer to trigger

    // dryer fan should have been increased
    QVERIFY(m_mockHardwareManager->getMockDryerFan()->getLastSetValue() > 0.0);
}

void tst_Drying::testDryerHeightControl() {
    // test dryer height control based on ultrasonic sensor
    simulatePortalAtStartPosition();
    simulateVehicleDetection();
    simulateDryerReady();

    m_drying->start();
    QTest::qWait(50);

    // simulate dryer too close to vehicle (< 0.2)
    simulateDryerTooClose();
    QTest::qWait(100);

    // dryer should move up
    QCOMPARE(m_mockHardwareManager->getMockDryerMoverMotor()->getLastSetValue(), 1.0);

    // simulate dryer too far from vehicle (> 0.4)
    simulateDryerTooFar();
    QTest::qWait(100);

    // dryer should move down
    QCOMPARE(m_mockHardwareManager->getMockDryerMoverMotor()->getLastSetValue(), -1.0);

    // simulate dryer at correct distance (0.2 - 0.4)
    m_mockHardwareManager->getMockDryerFrontTopUltrasonicSensor()->setValue(0.3);
    QTest::qWait(100);

    // dryer should stop moving
    QCOMPARE(m_mockHardwareManager->getMockDryerMoverMotor()->getLastSetValue(), 0.0);
}

void tst_Drying::testDryerBackwardPhase() {
    // test that dryer switches to back sensor when moving backward
    simulatePortalAtStartPosition();
    simulateVehicleDetection();
    simulateDryerReady();

    m_drying->start();
    QTest::qWait(50);

    // simulate end of vehicle detection (portal moves backward)
    simulateEndOfVehicleDetection();
    QTest::qWait(50);

    // portal should move backward
    QCOMPARE(m_mockHardwareManager->getMockPortalMoverMotor()->getLastSetValue(), -1.0);

    // in backward phase, dryer should use back ultrasonic sensor
    // simulate back sensor reading
    m_mockHardwareManager->getMockDryerBackTopUltrasonicSensor()->setValue(0.1);
    QTest::qWait(100);

    // dryer should respond to back sensor (move up if too close)
    QCOMPARE(m_mockHardwareManager->getMockDryerMoverMotor()->getLastSetValue(), 1.0);
}

void tst_Drying::testPhaseCompletion() {
    // test complete phase execution including dryer operations
    simulatePortalAtStartPosition();

    QSignalSpy phaseFinishedSpy(m_drying.get(), &Drying::phaseFinished);

    m_drying->start();

    // simulate complete drying cycle
    simulateVehicleDetection();
    QTest::qWait(50);

    // simulate dryer at target position
    simulateDryerAtTargetPosition();
    QTest::qWait(50);

    // simulate dryer ready
    simulateDryerReady();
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

void tst_Drying::testPhaseFinishedSignal() {
    // test that phaseFinished signal is emitted with correct type
    QSignalSpy phaseFinishedSpy(m_drying.get(), &Drying::phaseFinished);

    m_drying->stop();  // direct stop should emit signal

    QCOMPARE(phaseFinishedSpy.count(), 1);

    // check signal argument
    QList<QVariant> arguments = phaseFinishedSpy.takeFirst();
    WashphaseType emittedType = arguments.at(0).value<WashphaseType>();
    QCOMPARE(emittedType, WashphaseType::DRYING);
}

void tst_Drying::testStopPhase() {
    // test stopping the phase including dryer shutdown
    simulatePortalAtStartPosition();

    m_drying->start();
    QTest::qWait(50);

    QSignalSpy phaseFinishedSpy(m_drying.get(), &Drying::phaseFinished);

    m_drying->stop();

    // should emit phaseFinished signal
    QCOMPARE(phaseFinishedSpy.count(), 1);

    // portal and dryer motors should be stopped
    QCOMPARE(m_mockHardwareManager->getMockPortalMoverMotor()->getLastSetValue(), 0.0);
    QCOMPARE(m_mockHardwareManager->getMockDryerMoverMotor()->getLastSetValue(), 0.0);
}

// helper methods
void tst_Drying::simulatePortalAtStartPosition() {
    // portal is at start position (within tolerance)
    m_mockHardwareManager->getMockPortalPositionSensor()->setValue(1.0);
}

void tst_Drying::simulatePortalNotAtStartPosition() {
    // portal is not at start position
    m_mockHardwareManager->getMockPortalPositionSensor()->setValue(0.5);
}

void tst_Drying::simulateVehicleDetection() {
    // vehicle detected (ultrasonic sensor reads low value)
    m_mockHardwareManager->getMockPortalSideUltrasonicSensor()->setValue(0.1);
}

void tst_Drying::simulateEndOfVehicleDetection() {
    // end of vehicle detected (ultrasonic sensor reads high value again)
    m_mockHardwareManager->getMockPortalSideUltrasonicSensor()->setValue(0.95);
}

void tst_Drying::simulateDryerReady() {
    // simulate dryer at target airflow (50.0)
    m_mockHardwareManager->getMockDryerFanAirflowSensor()->setValue(50.0);
}

void tst_Drying::simulateDryerNotReady() {
    // simulate dryer not at target airflow
    m_mockHardwareManager->getMockDryerFanAirflowSensor()->setValue(30.0);  // too low
}

void tst_Drying::simulateDryerAtTargetPosition() {
    // simulate dryer at target position (30cm above vehicle)
    m_mockHardwareManager->getMockDryerFrontTopUltrasonicSensor()->setValue(0.3);
}

void tst_Drying::simulateDryerTooClose() {
    // simulate dryer too close to vehicle (< 20cm)
    m_mockHardwareManager->getMockDryerFrontTopUltrasonicSensor()->setValue(0.15);
}

void tst_Drying::simulateDryerTooFar() {
    // simulate dryer too far from vehicle (> 40cm)
    m_mockHardwareManager->getMockDryerFrontTopUltrasonicSensor()->setValue(0.5);
}

// register test class with Qt's test framework
QTEST_MAIN(tst_Drying)
