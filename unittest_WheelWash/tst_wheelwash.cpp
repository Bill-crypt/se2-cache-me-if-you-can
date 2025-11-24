#include "tst_wheelwash.h"

#include <QApplication>

tst_WheelWash::tst_WheelWash() : m_mockHardwareManager(nullptr), m_mockWashPlant(nullptr), m_wheelWash(nullptr) {}

void tst_WheelWash::initTestCase() {
    // setup any global test data if needed
}

void tst_WheelWash::cleanupTestCase() {
    // cleanup global test data
}

void tst_WheelWash::init() {
    // create fresh instances for each test
    m_mockHardwareManager = std::make_unique<MockHardwareManager>();
    m_mockWashPlant = std::make_unique<MockWashPlant>(m_mockHardwareManager.get());
    m_wheelWash = std::make_unique<WheelWash>(m_mockHardwareManager.get(), m_mockWashPlant.get());
}

void tst_WheelWash::cleanup() {
    // clean up after each test
    m_wheelWash.reset();
    m_mockWashPlant.reset();
    m_mockHardwareManager.reset();
}

void tst_WheelWash::testConstructor() {
    // test constructor creates valid WheelWash object
    auto testHwManager = std::make_unique<MockHardwareManager>();
    auto testWashPlant = std::make_unique<MockWashPlant>(testHwManager.get());
    auto testWheelWash = std::make_unique<WheelWash>(testHwManager.get(), testWashPlant.get());

    QVERIFY(testWheelWash != nullptr);
    QCOMPARE(testWheelWash->getName(), QString("WheelWash"));
}

void tst_WheelWash::testInitializeHardware() {
    // test that initializeHardware sets correct values for water/soap mixture and wheel brushes
    simulatePortalAtStartPosition();
    simulateVehicleDetection();

    // start the wheel wash phase, this will trigger initializeHardware when vehicle is detected
    m_wheelWash->start();

    // wait for some time for the phase to detect vehicle and initialize hardware
    QTest::qWait(50);

    // check that hardware was initialized correctly (80% water, 20% soap, 2 bar pump)
    QCOMPARE(m_mockHardwareManager->getMockWaterTankValve()->getLastSetValue(), 80.0);
    QCOMPARE(m_mockHardwareManager->getMockSoapTankValve()->getLastSetValue(), 20.0);
    QCOMPARE(m_mockHardwareManager->getMockMainPump()->getLastSetValue(), 2.0);

    // check that wheel brush hardware was initialized correctly (servo motors at 0.0)
    QCOMPARE(m_mockHardwareManager->getMockLeftWheelBrushServoMotor()->getLastSetValue(), 0.0);
    QCOMPARE(m_mockHardwareManager->getMockRightWheelBrushServoMotor()->getLastSetValue(), 0.0);
}

void tst_WheelWash::testShutdownHardware() {
    // test that shutdownHardware closes all valves and stops motors
    simulatePortalAtStartPosition();
    simulateVehicleDetection();

    m_wheelWash->start();
    QTest::qWait(50);  // let it initialize

    // now stop the phase, this should trigger shutdownHardware
    m_wheelWash->stop();

    // check that all hardware was shut down
    QCOMPARE(m_mockHardwareManager->getMockWaterTankValve()->getLastSetValue(), 0.0);
    QCOMPARE(m_mockHardwareManager->getMockSoapTankValve()->getLastSetValue(), 0.0);
    QCOMPARE(m_mockHardwareManager->getMockMainPump()->getLastSetValue(), 0.0);
    QCOMPARE(m_mockHardwareManager->getMockPortalMoverMotor()->getLastSetValue(), 0.0);
}

void tst_WheelWash::testStartPhaseWhenPortalInPosition() {
    // test starting when portal is already in correct position
    simulatePortalAtStartPosition();

    m_wheelWash->start();

    // portal should move forward immediately
    QCOMPARE(m_mockHardwareManager->getMockPortalMoverMotor()->getLastSetValue(), 1.0);
}

void tst_WheelWash::testStartPhaseWhenPortalNotInPosition() {
    // test starting when portal needs to move to start position first
    simulatePortalNotAtStartPosition();

    m_wheelWash->start();

    // portal should move backward to start position first
    QCOMPARE(m_mockHardwareManager->getMockPortalMoverMotor()->getLastSetValue(), -1.0);
}

void tst_WheelWash::testPortalMovement() {
    // test portal movement sequence
    simulatePortalNotAtStartPosition();

    m_wheelWash->start();

    // initially moves backward to start position
    QCOMPARE(m_mockHardwareManager->getMockPortalMoverMotor()->getLastSetValue(), -1.0);

    // simulate portal reaching start position
    movePortalToPosition(1.0);
    QTest::qWait(50);  // Wait for timer to trigger

    // should now move forward
    QCOMPARE(m_mockHardwareManager->getMockPortalMoverMotor()->getLastSetValue(), 1.0);
}

void tst_WheelWash::testVehicleDetection() {
    // test vehicle detection logic
    simulatePortalAtStartPosition();

    m_wheelWash->start();

    // initially, no vehicle detected (sensor reads high value)
    m_mockHardwareManager->getMockPortalSideUltrasonicSensor()->setValue(1.0);

    // simulate vehicle detection (sensor reads low value)
    simulateVehicleDetection();
    QTest::qWait(50);

    // hardware should be initialized when vehicle is detected
    QCOMPARE(m_mockHardwareManager->getMockWaterTankValve()->getLastSetValue(), 80.0);
    QCOMPARE(m_mockHardwareManager->getMockSoapTankValve()->getLastSetValue(), 20.0);
}

void tst_WheelWash::testWheelDetectionFirstWheel() {
    // test first wheel detection and positioning
    simulatePortalAtStartPosition();
    simulateVehicleDetection();

    m_wheelWash->start();
    QTest::qWait(50);

    // simulate wheel gap detection sequence for first wheel
    m_mockHardwareManager->getMockPortalPositionSensor()->setValue(2.0);
    simulateWheelGapDetection(0.1, 0.2);  // start of first wheel
    QTest::qWait(50);

    // simulate end of first wheel
    m_mockHardwareManager->getMockPortalPositionSensor()->setValue(1.8);
    simulateWheelGapDetection(0.2, 0.3);  // end of first wheel
    QTest::qWait(50);

    // portal should stop and move to wheel center
    QCOMPARE(m_mockHardwareManager->getMockPortalMoverMotor()->getLastSetValue(), -1.0);
}

void tst_WheelWash::testWheelDetectionSecondWheel() {
    // test second wheel detection after first wheel wash
    simulatePortalAtStartPosition();
    simulateVehicleDetection();

    m_wheelWash->start();
    QTest::qWait(50);

    // simulate first wheel detection and washing
    m_mockHardwareManager->getMockPortalPositionSensor()->setValue(2.0);
    simulateWheelGapDetection(0.1, 0.2);  // start of first wheel
    QTest::qWait(50);

    m_mockHardwareManager->getMockPortalPositionSensor()->setValue(1.8);
    simulateWheelGapDetection(0.2, 0.3);  // end of first wheel
    QTest::qWait(50);

    // simulate portal at first wheel center and brushes ready
    movePortalToPosition(1.9);
    simulateBrushesReady();
    QTest::qWait(50);

    // wait for first wheel washing to complete (7.5 seconds)
    QTest::qWait(8000);

    // now simulate second wheel detection
    m_mockHardwareManager->getMockPortalPositionSensor()->setValue(3.0);
    simulateWheelGapDetection(0.1, 0.2);  // start of second wheel
    QTest::qWait(50);

    m_mockHardwareManager->getMockPortalPositionSensor()->setValue(2.8);
    simulateWheelGapDetection(0.2, 0.3);  // end of second wheel
    QTest::qWait(50);

    // portal should move to second wheel center
    QCOMPARE(m_mockHardwareManager->getMockPortalMoverMotor()->getLastSetValue(), -1.0);
}

void tst_WheelWash::testWheelWashingSequence() {
    // test complete wheel washing sequence
    simulatePortalAtStartPosition();
    simulateVehicleDetection();

    m_wheelWash->start();
    QTest::qWait(50);

    // simulate first wheel detection
    m_mockHardwareManager->getMockPortalPositionSensor()->setValue(2.0);
    simulateWheelGapDetection(0.1, 0.2);
    QTest::qWait(50);

    m_mockHardwareManager->getMockPortalPositionSensor()->setValue(1.8);
    simulateWheelGapDetection(0.2, 0.3);
    QTest::qWait(50);

    // simulate portal at wheel center
    movePortalToPosition(1.9);
    QTest::qWait(50);

    // simulate brushes ready
    simulateBrushesReady();
    QTest::qWait(50);

    // wheel wash tube valve should be opened
    QCOMPARE(m_mockHardwareManager->getMockPortalWheelWashTubeValve()->getLastSetValue(), 100.0);
}

void tst_WheelWash::testBrushInitialization() {
    // test that wheel brushes are initialized correctly
    simulatePortalAtStartPosition();
    simulateVehicleDetection();

    m_wheelWash->start();
    QTest::qWait(50);

    // wheel brush servo motors should be set to initial position (0.0)
    QCOMPARE(m_mockHardwareManager->getMockLeftWheelBrushServoMotor()->getLastSetValue(), 0.0);
    QCOMPARE(m_mockHardwareManager->getMockRightWheelBrushServoMotor()->getLastSetValue(), 0.0);
}

void tst_WheelWash::testBrushReadinessCheck() {
    // test that phase waits for brushes to be ready before proceeding
    simulatePortalAtStartPosition();
    simulateVehicleDetection();

    m_wheelWash->start();
    QTest::qWait(50);

    // simulate wheel detection and positioning
    m_mockHardwareManager->getMockPortalPositionSensor()->setValue(2.0);
    simulateWheelGapDetection(0.1, 0.2);
    QTest::qWait(50);

    m_mockHardwareManager->getMockPortalPositionSensor()->setValue(1.8);
    simulateWheelGapDetection(0.2, 0.3);
    QTest::qWait(50);

    // simulate portal at wheel center
    movePortalToPosition(1.9);
    QTest::qWait(50);

    // simulate brushes not ready
    simulateBrushesNotReady();
    QTest::qWait(100);

    // wheel wash tube valve should not be opened yet
    QVERIFY(m_mockHardwareManager->getMockPortalWheelWashTubeValve()->getLastSetValue() != 100.0);

    // now simulate brushes ready
    simulateBrushesReady();
    QTest::qWait(50);

    // now wheel wash tube valve should be opened
    QCOMPARE(m_mockHardwareManager->getMockPortalWheelWashTubeValve()->getLastSetValue(), 100.0);
}

void tst_WheelWash::testBrushAdjustment() {
    // test brush adjustment mechanism during operation
    simulatePortalAtStartPosition();
    simulateVehicleDetection();

    m_wheelWash->start();
    QTest::qWait(50);

    // simulate wheel detection and positioning
    m_mockHardwareManager->getMockPortalPositionSensor()->setValue(2.0);
    simulateWheelGapDetection(0.1, 0.2);
    QTest::qWait(50);

    m_mockHardwareManager->getMockPortalPositionSensor()->setValue(1.8);
    simulateWheelGapDetection(0.2, 0.3);
    QTest::qWait(50);

    movePortalToPosition(1.9);
    QTest::qWait(50);

    // initially set brushes ready
    simulateBrushesReady();
    QTest::qWait(50);

    // simulate RPM deviation (too low)
    m_mockHardwareManager->getMockLeftWheelBrushRPMSensor()->setValue(100.0);  // below target
    QTest::qWait(100);  // wait for updateBrushes timer to trigger

    // brush RPM motor should have been increased
    QVERIFY(m_mockHardwareManager->getMockLeftWheelBrushRPMMotor()->getLastSetValue() > 0.0);

    // simulate pressure deviation (too high)
    m_mockHardwareManager->getMockLeftWheelBrushPressureSensor()->setValue(30.0);  // above target
    QTest::qWait(100);

    // brush servo motor should have been decreased
    QVERIFY(m_mockHardwareManager->getMockLeftWheelBrushServoMotor()->getLastSetValue() < 0.0);
}

void tst_WheelWash::testPhaseCompletion() {
    // test complete phase execution from start to finish
    simulatePortalAtStartPosition();
    simulateVehicleDetection();

    // setup signal spy to catch phase finished signal
    QSignalSpy phaseFinishedSpy(m_wheelWash.get(), &WheelWash::phaseFinished);

    m_wheelWash->start();
    QTest::qWait(50);

    // simulate complete wheel wash sequence
    // first wheel detection
    m_mockHardwareManager->getMockPortalPositionSensor()->setValue(2.0);
    simulateWheelGapDetection(0.1, 0.2);
    QTest::qWait(50);

    m_mockHardwareManager->getMockPortalPositionSensor()->setValue(1.8);
    simulateWheelGapDetection(0.2, 0.3);
    QTest::qWait(50);

    // move to first wheel center
    movePortalToPosition(1.9);
    simulateBrushesReady();
    QTest::qWait(50);

    // wait for first wheel wash to complete
    QTest::qWait(8000);

    // second wheel detection
    m_mockHardwareManager->getMockPortalPositionSensor()->setValue(3.0);
    simulateWheelGapDetection(0.1, 0.2);
    QTest::qWait(50);

    m_mockHardwareManager->getMockPortalPositionSensor()->setValue(2.8);
    simulateWheelGapDetection(0.2, 0.3);
    QTest::qWait(50);

    // move to second wheel center
    movePortalToPosition(2.9);
    simulateBrushesReady();
    QTest::qWait(50);

    // wait for second wheel wash to complete
    QTest::qWait(8000);

    // simulate end of vehicle detection
    simulateEndOfVehicleDetection();
    QTest::qWait(50);

    // move back to start position
    movePortalToPosition(1.0);
    QTest::qWait(50);

    // verify phase completed signal was emitted
    QVERIFY(phaseFinishedSpy.count() > 0);
}

void tst_WheelWash::testPhaseFinishedSignal() {
    // test that phase finished signal is emitted correctly
    QSignalSpy phaseFinishedSpy(m_wheelWash.get(), &WheelWash::phaseFinished);

    // start and immediately stop to trigger phase finished
    m_wheelWash->start();
    m_wheelWash->stop();

    // verify signal was emitted
    QCOMPARE(phaseFinishedSpy.count(), 1);

    // verify correct phase type was emitted
    QList<QVariant> arguments = phaseFinishedSpy.takeFirst();
    QVERIFY(arguments.at(0).canConvert<WashphaseType>());
    QCOMPARE(arguments.at(0).value<WashphaseType>(), WashphaseType::WHEEL_WASH);
}

void tst_WheelWash::testStopPhase() {
    // test stopping the phase at various points
    simulatePortalAtStartPosition();

    m_wheelWash->start();
    QTest::qWait(50);

    // stop the phase
    m_wheelWash->stop();

    // verify all hardware is shut down
    QCOMPARE(m_mockHardwareManager->getMockWaterTankValve()->getLastSetValue(), 0.0);
    QCOMPARE(m_mockHardwareManager->getMockSoapTankValve()->getLastSetValue(), 0.0);
    QCOMPARE(m_mockHardwareManager->getMockMainPump()->getLastSetValue(), 0.0);
    QCOMPARE(m_mockHardwareManager->getMockPortalMoverMotor()->getLastSetValue(), 0.0);
}

// helper method implementations
void tst_WheelWash::simulatePortalAtStartPosition() {
    m_mockHardwareManager->getMockPortalPositionSensor()->setValue(1.0);
}

void tst_WheelWash::simulatePortalNotAtStartPosition() {
    m_mockHardwareManager->getMockPortalPositionSensor()->setValue(2.5);
}

void tst_WheelWash::simulateVehicleDetection() {
    m_mockHardwareManager->getMockPortalSideUltrasonicSensor()->setValue(0.1);
}

void tst_WheelWash::simulateEndOfVehicleDetection() {
    m_mockHardwareManager->getMockPortalSideUltrasonicSensor()->setValue(0.95);
}

void tst_WheelWash::simulateWheelGapDetection(double oldVal, double newVal) {
    m_mockHardwareManager->getMockPortalSideUltrasonicSensor()->setValue(oldVal);
    QTest::qWait(10);
    m_mockHardwareManager->getMockPortalSideUltrasonicSensor()->setValue(newVal);
}

void tst_WheelWash::simulateBrushesReady() {
    // set all brush sensors to target values (within tolerance)
    m_mockHardwareManager->getMockLeftWheelBrushRPMSensor()->setValue(120.0);   // TARGET_BRUSH_RPM
    m_mockHardwareManager->getMockRightWheelBrushRPMSensor()->setValue(120.0);  // TARGET_BRUSH_RPM
    m_mockHardwareManager->getMockLeftWheelBrushPressureSensor()->setValue(25.0);   // TARGET_BRUSH_PRESSURE
    m_mockHardwareManager->getMockRightWheelBrushPressureSensor()->setValue(25.0);  // TARGET_BRUSH_PRESSURE
}

void tst_WheelWash::simulateBrushesNotReady() {
    // set brush sensors to values outside tolerance
    m_mockHardwareManager->getMockLeftWheelBrushRPMSensor()->setValue(50.0);    // way below target
    m_mockHardwareManager->getMockRightWheelBrushRPMSensor()->setValue(200.0);  // way above target
    m_mockHardwareManager->getMockLeftWheelBrushPressureSensor()->setValue(10.0);   // below target
    m_mockHardwareManager->getMockRightWheelBrushPressureSensor()->setValue(40.0);  // above target
}

void tst_WheelWash::movePortalToPosition(double position) {
    m_mockHardwareManager->getMockPortalPositionSensor()->setValue(position);
}

QTEST_MAIN(tst_WheelWash)
