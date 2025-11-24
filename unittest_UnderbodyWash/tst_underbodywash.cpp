#include "tst_underbodywash.h"

#include <QApplication>

tst_UnderbodyWash::tst_UnderbodyWash() : m_mockHardwareManager(nullptr), m_underbodyWash(nullptr) {}

void tst_UnderbodyWash::initTestCase() {
    // setup any global test data if needed
}

void tst_UnderbodyWash::cleanupTestCase() {
    // cleanup global test data
}

void tst_UnderbodyWash::init() {
    // create fresh instances for each test
    m_mockHardwareManager = std::make_unique<MockHardwareManager>();
    m_underbodyWash = std::make_unique<UnderbodyWash>(m_mockHardwareManager.get());
}

void tst_UnderbodyWash::cleanup() {
    // clean up after each test
    m_underbodyWash.reset();
    m_mockHardwareManager.reset();
}

void tst_UnderbodyWash::testConstructor() {
    // test constructor creates valid UnderbodyWash object
    auto testHwManager = std::make_unique<MockHardwareManager>();
    auto testUnderbodyWash = std::make_unique<UnderbodyWash>(testHwManager.get());

    QVERIFY(testUnderbodyWash != nullptr);
    QCOMPARE(testUnderbodyWash->getName(), QString("UnderbodyWash"));
}

void tst_UnderbodyWash::testInitializeHardwareFirstRun() {
    // test that initializeHardware sets correct values for first run (80% water, 20% soap)
    m_underbodyWash->start();
    QTest::qWait(50);  // wait for initialization

    // check that hardware was initialized correctly for first run
    QCOMPARE(m_mockHardwareManager->getMockWaterTankValve()->getLastSetValue(), 80.0);
    QCOMPARE(m_mockHardwareManager->getMockSoapTankValve()->getLastSetValue(), 20.0);
    QCOMPARE(m_mockHardwareManager->getMockMainPump()->getLastSetValue(), 2.0);
    QCOMPARE(m_mockHardwareManager->getMockUnderbodyTubeValve()->getLastSetValue(), 100.0);
}

void tst_UnderbodyWash::testInitializeHardwareSecondRun() {
    // test that initializeHardware sets correct values for second run (100% water, 0% soap)
    m_underbodyWash->start();

    // wait for first phase to complete and second phase to start
    QTest::qWait(10500);  // WASH_DURATION_MS + some buffer

    // check that hardware was initialized correctly for second run (rinse)
    QCOMPARE(m_mockHardwareManager->getMockWaterTankValve()->getLastSetValue(), 100.0);
    QCOMPARE(m_mockHardwareManager->getMockSoapTankValve()->getLastSetValue(), 0.0);
    QCOMPARE(m_mockHardwareManager->getMockMainPump()->getLastSetValue(), 2.0);
    QCOMPARE(m_mockHardwareManager->getMockUnderbodyTubeValve()->getLastSetValue(), 100.0);
}

void tst_UnderbodyWash::testShutdownHardware() {
    // test that shutdownHardware closes all valves and stops motors
    m_underbodyWash->start();
    QTest::qWait(50);  // let it initialize

    // now stop the phase, this should trigger shutdownHardware
    m_underbodyWash->stop();

    // check that all hardware was shut down
    QCOMPARE(m_mockHardwareManager->getMockWaterTankValve()->getLastSetValue(), 0.0);
    QCOMPARE(m_mockHardwareManager->getMockSoapTankValve()->getLastSetValue(), 0.0);
    QCOMPARE(m_mockHardwareManager->getMockMainPump()->getLastSetValue(), 0.0);
    QCOMPARE(m_mockHardwareManager->getMockUnderbodyTubeValve()->getLastSetValue(), 0.0);
    QCOMPARE(m_mockHardwareManager->getMockUnderbodyNozzleRodMotor1()->getLastSetValue(), 0.0);
    QCOMPARE(m_mockHardwareManager->getMockUnderbodyNozzleRodMotor2()->getLastSetValue(), 0.0);
}

void tst_UnderbodyWash::testStartPhase() {
    // test that start phase initializes motors correctly
    m_underbodyWash->start();
    QTest::qWait(50);  // wait for initialization

    // both rod motors should be started clockwise (positive value)
    QCOMPARE(m_mockHardwareManager->getMockUnderbodyNozzleRodMotor1()->getLastSetValue(), 1.0);
    QCOMPARE(m_mockHardwareManager->getMockUnderbodyNozzleRodMotor2()->getLastSetValue(), 1.0);
}

void tst_UnderbodyWash::testRunPhase() {
    // test that runPhase starts both rod motors in clockwise direction
    m_underbodyWash->start();
    QTest::qWait(50);

    // verify both motors are running clockwise
    QCOMPARE(m_mockHardwareManager->getMockUnderbodyNozzleRodMotor1()->getLastSetValue(), 1.0);
    QCOMPARE(m_mockHardwareManager->getMockUnderbodyNozzleRodMotor2()->getLastSetValue(), 1.0);
}

void tst_UnderbodyWash::testDualPhaseExecution() {
    // test that both phases (soap wash and rinse) are executed
    m_underbodyWash->start();
    QTest::qWait(50);

    // first phase: soap wash (80/20)
    QCOMPARE(m_mockHardwareManager->getMockWaterTankValve()->getLastSetValue(), 80.0);
    QCOMPARE(m_mockHardwareManager->getMockSoapTankValve()->getLastSetValue(), 20.0);

    // wait for transition to second phase
    QTest::qWait(10500);  // WASH_DURATION_MS + buffer

    // second phase: rinse (100/0)
    QCOMPARE(m_mockHardwareManager->getMockWaterTankValve()->getLastSetValue(), 100.0);
    QCOMPARE(m_mockHardwareManager->getMockSoapTankValve()->getLastSetValue(), 0.0);
}

void tst_UnderbodyWash::testRodControllerSetup() {
    // test that rod controllers are set up correctly
    m_underbodyWash->start();
    QTest::qWait(50);

    // set neutral position for both rods
    simulateRodAtNeutralPosition(1);
    simulateRodAtNeutralPosition(2);
    QTest::qWait(100);  // wait for sensor timer to trigger

    // motors should still be running in their initial direction
    QCOMPARE(m_mockHardwareManager->getMockUnderbodyNozzleRodMotor1()->getLastSetValue(), 1.0);
    QCOMPARE(m_mockHardwareManager->getMockUnderbodyNozzleRodMotor2()->getLastSetValue(), 1.0);
}

void tst_UnderbodyWash::testRod1DirectionChange() {
    // test that rod 1 changes direction when hitting limits
    m_underbodyWash->start();
    QTest::qWait(50);

    // simulate rod 1 hitting positive limit
    simulateRod1AtPositiveLimit();
    QTest::qWait(100);  // wait for sensor timer to trigger

    // rod 1 should change to counter-clockwise
    QCOMPARE(m_mockHardwareManager->getMockUnderbodyNozzleRodMotor1()->getLastSetValue(), -1.0);

    // simulate rod 1 hitting negative limit
    simulateRod1AtNegativeLimit();
    QTest::qWait(100);

    // rod 1 should change back to clockwise
    QCOMPARE(m_mockHardwareManager->getMockUnderbodyNozzleRodMotor1()->getLastSetValue(), 1.0);
}

void tst_UnderbodyWash::testRod2DirectionChange() {
    // test that rod 2 changes direction when hitting limits
    m_underbodyWash->start();
    QTest::qWait(50);

    // simulate rod 2 hitting positive limit
    simulateRod2AtPositiveLimit();
    QTest::qWait(100);  // wait for sensor timer to trigger

    // rod 2 should change to counter-clockwise
    QCOMPARE(m_mockHardwareManager->getMockUnderbodyNozzleRodMotor2()->getLastSetValue(), -1.0);

    // simulate rod 2 hitting negative limit
    simulateRod2AtNegativeLimit();
    QTest::qWait(100);

    // rod 2 should change back to clockwise
    QCOMPARE(m_mockHardwareManager->getMockUnderbodyNozzleRodMotor2()->getLastSetValue(), 1.0);
}

void tst_UnderbodyWash::testRodPositionMonitoring() {
    // test that rod position monitoring works correctly
    m_underbodyWash->start();
    QTest::qWait(50);

    // set rod 1 to various positions and verify no direction change within threshold
    m_mockHardwareManager->getMockUnderbodyNozzleRod1TiltSensor()->setValue(30.0);
    QTest::qWait(100);
    QCOMPARE(m_mockHardwareManager->getMockUnderbodyNozzleRodMotor1()->getLastSetValue(), 1.0);

    m_mockHardwareManager->getMockUnderbodyNozzleRod1TiltSensor()->setValue(-30.0);
    QTest::qWait(100);
    QCOMPARE(m_mockHardwareManager->getMockUnderbodyNozzleRodMotor1()->getLastSetValue(), 1.0);

    // test boundary conditions
    m_mockHardwareManager->getMockUnderbodyNozzleRod1TiltSensor()->setValue(44.9);
    QTest::qWait(100);
    QCOMPARE(m_mockHardwareManager->getMockUnderbodyNozzleRodMotor1()->getLastSetValue(), 1.0);

    m_mockHardwareManager->getMockUnderbodyNozzleRod1TiltSensor()->setValue(45.0);
    QTest::qWait(100);
    QCOMPARE(m_mockHardwareManager->getMockUnderbodyNozzleRodMotor1()->getLastSetValue(), -1.0);
}

void tst_UnderbodyWash::testPhaseDuration() {
    // test that each phase runs for the correct duration
    QElapsedTimer timer;
    timer.start();

    m_underbodyWash->start();
    QTest::qWait(50);

    // wait for first phase to complete
    QTest::qWait(10500);  // WASH_DURATION_MS + buffer

    // verify we are in the second phase now
    QCOMPARE(m_mockHardwareManager->getMockWaterTankValve()->getLastSetValue(), 100.0);
    QCOMPARE(m_mockHardwareManager->getMockSoapTankValve()->getLastSetValue(), 0.0);

    // wait for second phase to complete
    QTest::qWait(10500);  // WASH_DURATION_MS + buffer

    // total elapsed time should be approximately 2 * WASH_DURATION_MS
    qint64 elapsed = timer.elapsed();
    QVERIFY(elapsed >= 20000);  // at least 20 seconds
    QVERIFY(elapsed <= 25000);  // but not too much longer due to test overhead
}

void tst_UnderbodyWash::testSensorTimerInterval() {
    // test that sensor timers are running at correct intervals
    m_underbodyWash->start();
    QTest::qWait(50);

    // set rod to neutral position
    simulateRodAtNeutralPosition(1);
    simulateRodAtNeutralPosition(2);

    // verify sensor readings are being checked regularly
    int initialChecks = 0;
    for (int i = 0; i < 10; ++i) {
        QTest::qWait(100);  // wait for sensor timer interval
        // we cannot directly verify timer calls, but we can verify the system is responsive
        simulateRod1AtPositiveLimit();
        QTest::qWait(50);
        if (m_mockHardwareManager->getMockUnderbodyNozzleRodMotor1()->getLastSetValue() == -1.0) {
            initialChecks++;
            break;
        }
    }
    QVERIFY(initialChecks > 0);
}

void tst_UnderbodyWash::testPhaseFinishedSignal() {
    // test that phase finished signal is emitted correctly
    QSignalSpy phaseFinishedSpy(m_underbodyWash.get(), &UnderbodyWash::phaseFinished);

    // start and immediately stop to trigger phase finished
    m_underbodyWash->start();
    m_underbodyWash->stop();

    // verify signal was emitted
    QCOMPARE(phaseFinishedSpy.count(), 1);

    // verify correct phase type was emitted
    QList<QVariant> arguments = phaseFinishedSpy.takeFirst();
    QVERIFY(arguments.at(0).canConvert<WashphaseType>());
    QCOMPARE(arguments.at(0).value<WashphaseType>(), WashphaseType::UNDERBODY_WASH);
}

void tst_UnderbodyWash::testStopPhase() {
    // test stopping the phase at various points
    m_underbodyWash->start();
    QTest::qWait(50);

    // stop the phase
    m_underbodyWash->stop();

    // verify all hardware is shut down
    QCOMPARE(m_mockHardwareManager->getMockWaterTankValve()->getLastSetValue(), 0.0);
    QCOMPARE(m_mockHardwareManager->getMockSoapTankValve()->getLastSetValue(), 0.0);
    QCOMPARE(m_mockHardwareManager->getMockMainPump()->getLastSetValue(), 0.0);
    QCOMPARE(m_mockHardwareManager->getMockUnderbodyTubeValve()->getLastSetValue(), 0.0);
    QCOMPARE(m_mockHardwareManager->getMockUnderbodyNozzleRodMotor1()->getLastSetValue(), 0.0);
    QCOMPARE(m_mockHardwareManager->getMockUnderbodyNozzleRodMotor2()->getLastSetValue(), 0.0);
}

void tst_UnderbodyWash::testStopDuringSecondPhase() {
    // test stopping during the second phase
    m_underbodyWash->start();
    QTest::qWait(50);

    // wait for second phase to start
    QTest::qWait(10500);  // WASH_DURATION_MS + buffer

    // verify we are in second phase
    QCOMPARE(m_mockHardwareManager->getMockWaterTankValve()->getLastSetValue(), 100.0);
    QCOMPARE(m_mockHardwareManager->getMockSoapTankValve()->getLastSetValue(), 0.0);

    // stop during second phase
    m_underbodyWash->stop();

    // verify all hardware is shut down
    QCOMPARE(m_mockHardwareManager->getMockWaterTankValve()->getLastSetValue(), 0.0);
    QCOMPARE(m_mockHardwareManager->getMockSoapTankValve()->getLastSetValue(), 0.0);
    QCOMPARE(m_mockHardwareManager->getMockMainPump()->getLastSetValue(), 0.0);
    QCOMPARE(m_mockHardwareManager->getMockUnderbodyTubeValve()->getLastSetValue(), 0.0);
    QCOMPARE(m_mockHardwareManager->getMockUnderbodyNozzleRodMotor1()->getLastSetValue(), 0.0);
    QCOMPARE(m_mockHardwareManager->getMockUnderbodyNozzleRodMotor2()->getLastSetValue(), 0.0);
}

// helper method implementations
void tst_UnderbodyWash::simulateRod1AtPositiveLimit() {
    m_mockHardwareManager->getMockUnderbodyNozzleRod1TiltSensor()->setValue(45.0);
}

void tst_UnderbodyWash::simulateRod1AtNegativeLimit() {
    m_mockHardwareManager->getMockUnderbodyNozzleRod1TiltSensor()->setValue(-45.0);
}

void tst_UnderbodyWash::simulateRod2AtPositiveLimit() {
    m_mockHardwareManager->getMockUnderbodyNozzleRod2TiltSensor()->setValue(45.0);
}

void tst_UnderbodyWash::simulateRod2AtNegativeLimit() {
    m_mockHardwareManager->getMockUnderbodyNozzleRod2TiltSensor()->setValue(-45.0);
}

void tst_UnderbodyWash::simulateRodAtNeutralPosition(int rodNumber) {
    if (rodNumber == 1) {
        m_mockHardwareManager->getMockUnderbodyNozzleRod1TiltSensor()->setValue(0.0);
    } else if (rodNumber == 2) {
        m_mockHardwareManager->getMockUnderbodyNozzleRod2TiltSensor()->setValue(0.0);
    }
}

void tst_UnderbodyWash::waitForPhaseTransition() {
    QTest::qWait(10500);  // WASH_DURATION_MS + buffer for phase transition
}

QTEST_MAIN(tst_UnderbodyWash)
