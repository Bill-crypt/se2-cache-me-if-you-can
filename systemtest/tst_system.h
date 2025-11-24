#include <QCoreApplication>
#include <QSignalSpy>
#include <QTest>
#include <QTimer>
#include <memory>

#include "WashPlant.h"
#include "HardwareManager.h"
#include "WashphaseType.h"

class tst_System : public QObject {
    Q_OBJECT

private slots:
    void initTestCase();
    void cleanupTestCase();
    void init();
    void cleanup();

    // test cases
    void testSingleMainWashPhase();
    void testMultipleSequentialPhases();
    void testSamePhasesMultipleTimes();
    void testAllAvailablePhases();
    void testEmptyPhaseList();
    void testMixedPhaseSequence();
    void testPortalBasedPhasesSequence();
    void testSignalEmissionOrder();

private:
    std::unique_ptr<WashPlant> washPlant_;
    std::unique_ptr<HardwareManager> hardwareManager_;

    // helper methods
    void waitForPhasesToComplete(int expectedPhaseCount, int timeoutMs = 30000);
    void setupHardwareForPortalBasedPhases();
};
