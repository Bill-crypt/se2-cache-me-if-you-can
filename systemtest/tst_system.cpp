#include "tst_system.h"

void tst_System::initTestCase() {
    // initialize hardware manager
    hardwareManager_ = std::make_unique<HardwareManager>(0, nullptr);

    // setup basic hardware states for portal-based phases
    setupHardwareForPortalBasedPhases();
}

void tst_System::cleanupTestCase() {
    hardwareManager_.reset();
}

void tst_System::init() {
    // create fresh WashPlant instance for each test
    washPlant_ = std::make_unique<WashPlant>(nullptr, hardwareManager_.get());
}

void tst_System::cleanup() {
    washPlant_.reset();
}

void tst_System::setupHardwareForPortalBasedPhases() {
    // set up realistic sensor values for portal-based phases to work
    // these values simulate a vehicle being present and sensors working correctly

    // portal position sensor: start at initial position
    if (hardwareManager_->portalPositionSensor) {
        hardwareManager_->portalPositionSensor->setValue(1.0);
    }

    // portal side ultrasonic sensor:
    if (hardwareManager_->portalSideUltrasonicSensor) {
        hardwareManager_->portalSideUltrasonicSensor->setValue(0.95); // No vehicle initially
    }

    // dryer front/back top ultrasonic sensor: set directly at expected value for phase continuation
    if (hardwareManager_->dryerFrontTopUltrasonicSensor && hardwareManager_->dryerBackTopUltrasonicSensor) {
        hardwareManager_->dryerFrontTopUltrasonicSensor->setValue(0.15);
        hardwareManager_->dryerBackTopUltrasonicSensor->setValue(0.15);
    }

    // dryer fan airflow sensor:
    if (hardwareManager_->dryerFanAirflowSensor) {
        hardwareManager_->dryerFanAirflowSensor->setValue(50.0);
    }

    // brush RPM sensors: set to reasonable values
    if (hardwareManager_->brushLeftRPMSensor) {
        hardwareManager_->brushLeftRPMSensor->setValue(120.0);
    }
    if (hardwareManager_->brushRightRPMSensor) {
        hardwareManager_->brushRightRPMSensor->setValue(120.0);
    }
    if (hardwareManager_->brushTopRPMSensor) {
        hardwareManager_->brushTopRPMSensor->setValue(120.0);
    }

    // brush pressure sensors: set to target values
    if (hardwareManager_->leftBrushPressureSensor) {
        hardwareManager_->leftBrushPressureSensor->setValue(25.0);
    }
    if (hardwareManager_->rightBrushPressureSensor) {
        hardwareManager_->rightBrushPressureSensor->setValue(25.0);
    }
    if (hardwareManager_->topBrushPressureSensor) {
        hardwareManager_->topBrushPressureSensor->setValue(25.0);
    }
}

void tst_System::waitForPhasesToComplete(int expectedPhaseCount, int timeoutMs) {
    QSignalSpy phaseStartedSpy(washPlant_.get(), &WashPlant::phaseStarted);
    QSignalSpy phaseFinishedSpy(washPlant_.get(), &WashPlant::phaseFinished);
    QSignalSpy allPhasesFinishedSpy(washPlant_.get(), &WashPlant::allPhasesFinished);

    // start the wash process
    washPlant_->start();

    // create timer for continuous vehicle simulation
    QTimer vehicleSimulationTimer;
    vehicleSimulationTimer.setInterval(50); // check every 50ms for fast simulation

    int simulationStep = 0;
    int completedPhases = 0;
    bool vehicleDetected = false;
    bool portalAtEnd = false;

    connect(&vehicleSimulationTimer, &QTimer::timeout, [this, &simulationStep, &vehicleDetected, &portalAtEnd]() {
        // continuous simulation that cycles through vehicle detection pattern
        // this allows multiple phases to complete by repeating the simulation cycle

        if (hardwareManager_->portalSideUltrasonicSensor && hardwareManager_->portalPositionSensor) {
            // get current portal position
            //double portalPos = hardwareManager_->portalPositionSensor->readValue();

            // simulate complete wash cycle: vehicle detection --> portal movement --> completion
            switch (simulationStep % 20) {
            case 0: // reset for new cycle
                hardwareManager_->portalPositionSensor->setValue(1.0); // start position
                hardwareManager_->portalSideUltrasonicSensor->setValue(0.95); // no vehicle
                vehicleDetected = false;
                portalAtEnd = false;
                break;
            case 1: // vehicle approaching
                hardwareManager_->portalSideUltrasonicSensor->setValue(0.15);
                break;
            case 2: case 3: case 4: case 5: // vehicle detected, portal moves forward
                hardwareManager_->portalSideUltrasonicSensor->setValue(0.1);
                vehicleDetected = true;
                hardwareManager_->portalPositionSensor->setValue(1.0 + (simulationStep % 20) * 0.2);
                break;
            case 6: case 7: case 8: case 9: // portal continues moving, vehicle still there
                hardwareManager_->portalSideUltrasonicSensor->setValue(0.1);
                hardwareManager_->portalPositionSensor->setValue(1.0 + (simulationStep % 20) * 0.2);
                break;
            case 10: case 11: // portal reaches end, vehicle passed
                hardwareManager_->portalSideUltrasonicSensor->setValue(0.95);
                hardwareManager_->portalPositionSensor->setValue(4.0);
                portalAtEnd = true;
                break;
            case 12: case 13: case 14: case 15: // portal moves back
                hardwareManager_->portalSideUltrasonicSensor->setValue(0.15); // vehicle detected again
                hardwareManager_->portalPositionSensor->setValue(4.0 - ((simulationStep % 20) - 12) * 0.5);
                break;
            case 16: case 17: // portal reaches front again
                hardwareManager_->portalSideUltrasonicSensor->setValue(0.95);
                hardwareManager_->portalPositionSensor->setValue(2.0);
                break;
            case 18: case 19: // portal returns to start
                hardwareManager_->portalSideUltrasonicSensor->setValue(0.95);
                hardwareManager_->portalPositionSensor->setValue(1.0);
                break;
            }
        }

        simulationStep++;
    });

    // track phase completion to stop simulation when all phases are done
    connect(washPlant_.get(), &WashPlant::phaseFinished, [&completedPhases]() {
        completedPhases++;
    });

    vehicleSimulationTimer.start();

    // wait for completion
    bool finished = allPhasesFinishedSpy.wait(timeoutMs);
    vehicleSimulationTimer.stop();

    QVERIFY2(finished, QString("Phases did not complete within timeout. Expected: %1, Started: %2, Finished: %3")
                           .arg(expectedPhaseCount).arg(phaseStartedSpy.count()).arg(phaseFinishedSpy.count()).toUtf8());
    QCOMPARE(phaseStartedSpy.count(), expectedPhaseCount);
    QCOMPARE(phaseFinishedSpy.count(), expectedPhaseCount);
    QCOMPARE(allPhasesFinishedSpy.count(), 1);
}

void tst_System::testSingleMainWashPhase() {
    // test single MAIN_WASH phase
    washPlant_->setPhases({"Hauptwäsche"});

    waitForPhasesToComplete(1, 10000);
}

void tst_System::testMultipleSequentialPhases() {
    // test multiple different phases in sequence
    std::vector<std::string> phases = {
        "Vorwäsche",
        "Hauptwäsche",
        "Klarspülen"
    };
    washPlant_->setPhases(phases);

    waitForPhasesToComplete(3, 15000);
}

void tst_System::testSamePhasesMultipleTimes() {
    // test same phase multiple times
    std::vector<std::string> phases = {
        "Klarspülen",
        "Klarspülen",
        "Klarspülen"
    };
    washPlant_->setPhases(phases);

    waitForPhasesToComplete(3, 15000);
}

void tst_System::testAllAvailablePhases() {
    // test all available phases that build on "normal" logic
    std::vector<std::string> phases = {
        "Vorwäsche",
        "Aktivschaum",
        "Insektenlöser",
        "Hauptwäsche",
        "Unterbodenwäsche",
        "Klarspülen",
        "Trocknen",
        "Polieren",
        "Schaumwachs"
    };
    washPlant_->setPhases(phases);

    waitForPhasesToComplete(9, 65000);
}

void tst_System::testEmptyPhaseList() {
    // test empty phase list
    std::vector<std::string> phases = {};
    washPlant_->setPhases(phases);

    QSignalSpy allPhasesFinishedSpy(washPlant_.get(), &WashPlant::allPhasesFinished);

    washPlant_->start();

    // should finish immediately
    if (allPhasesFinishedSpy.count() == 0) {
        QVERIFY(allPhasesFinishedSpy.wait(100));
    }
    QCOMPARE(allPhasesFinishedSpy.count(), 1);
}

void tst_System::testMixedPhaseSequence() {
    // test mixed sequence with repeating and different phases
    std::vector<std::string> phases = {
        "Vorwäsche",
        "Aktivschaum",
        "Hauptwäsche",
        "Klarspülen",
        "Aktivschaum",  // repeat
        "Polieren",
        "Klarspülen",   // repeat
        "Schaumwachs"
    };
    washPlant_->setPhases(phases);

    waitForPhasesToComplete(8, 25000);
}

void tst_System::testPortalBasedPhasesSequence() {
    // test sequence of only portal-based phases
    std::vector<std::string> phases = {
        "Vorwäsche",
        "Aktivschaum",
        "Hauptwäsche",
        "Polieren",
        "Klarspülen",
        "Schaumwachs"
    };
    washPlant_->setPhases(phases);

    waitForPhasesToComplete(6, 20000);
}

void tst_System::testSignalEmissionOrder() {
    // test that signals are emitted in the correct order
    std::vector<std::string> phases = {
        "Vorwäsche",
        "Aktivschaum"
    };
    washPlant_->setPhases(phases);

    waitForPhasesToComplete(2, 15000);

    // create new spies to check the final state
    QSignalSpy phaseStartedSpy(washPlant_.get(), &WashPlant::phaseStarted);
    QSignalSpy phaseFinishedSpy(washPlant_.get(), &WashPlant::phaseFinished);

    // since phases are already completed, we need to check the order by running again
    // reset and run again to capture signals
    washPlant_ = std::make_unique<WashPlant>(nullptr, hardwareManager_.get());
    washPlant_->setPhases(phases);

    QSignalSpy newPhaseStartedSpy(washPlant_.get(), &WashPlant::phaseStarted);
    QSignalSpy newPhaseFinishedSpy(washPlant_.get(), &WashPlant::phaseFinished);
    QSignalSpy newAllPhasesFinishedSpy(washPlant_.get(), &WashPlant::allPhasesFinished);

    // use the continuous simulation directly
    QTimer vehicleSimulationTimer;
    vehicleSimulationTimer.setInterval(50);

    int simulationStep = 0;
    connect(&vehicleSimulationTimer, &QTimer::timeout, [this, &simulationStep]() {
        if (hardwareManager_->portalSideUltrasonicSensor && hardwareManager_->portalPositionSensor) {
            switch (simulationStep % 20) {
            case 0:
                hardwareManager_->portalPositionSensor->setValue(1.0);
                hardwareManager_->portalSideUltrasonicSensor->setValue(0.95);
                break;
            case 1:
                hardwareManager_->portalSideUltrasonicSensor->setValue(0.15);
                break;
            case 2: case 3: case 4: case 5:
                hardwareManager_->portalSideUltrasonicSensor->setValue(0.1);
                hardwareManager_->portalPositionSensor->setValue(1.0 + (simulationStep % 20) * 0.2);
                break;
            case 6: case 7: case 8: case 9:
                hardwareManager_->portalSideUltrasonicSensor->setValue(0.1);
                hardwareManager_->portalPositionSensor->setValue(1.0 + (simulationStep % 20) * 0.2);
                break;
            case 10: case 11:
                hardwareManager_->portalSideUltrasonicSensor->setValue(0.95);
                hardwareManager_->portalPositionSensor->setValue(4.0);
                break;
            case 12: case 13: case 14: case 15:
                hardwareManager_->portalSideUltrasonicSensor->setValue(0.15);
                hardwareManager_->portalPositionSensor->setValue(4.0 - ((simulationStep % 20) - 12) * 0.5);
                break;
            case 16: case 17:
                hardwareManager_->portalSideUltrasonicSensor->setValue(0.95);
                hardwareManager_->portalPositionSensor->setValue(2.0);
                break;
            case 18: case 19:
                hardwareManager_->portalSideUltrasonicSensor->setValue(0.95);
                hardwareManager_->portalPositionSensor->setValue(1.0);
                break;
            }
        }
        simulationStep++;
    });

    vehicleSimulationTimer.start();
    washPlant_->start();

    // wait for completion
    QVERIFY(newAllPhasesFinishedSpy.wait(15000));
    vehicleSimulationTimer.stop();

    // verify signal emission order and counts
    QCOMPARE(newPhaseStartedSpy.count(), 2);
    QCOMPARE(newPhaseFinishedSpy.count(), 2);
    QCOMPARE(newAllPhasesFinishedSpy.count(), 1);

    // check that first phase started is PRE_WASH
    auto firstPhaseStarted = newPhaseStartedSpy.at(0).at(0).value<WashphaseType>();
    QCOMPARE(firstPhaseStarted, WashphaseType::PRE_WASH);

    // check that second phase started is ACTIVE_FOAM
    auto secondPhaseStarted = newPhaseStartedSpy.at(1).at(0).value<WashphaseType>();
    QCOMPARE(secondPhaseStarted, WashphaseType::ACTIVE_FOAM);
}

QTEST_MAIN(tst_System)
