#include "tst_sensormonitorservice.h"

#include <QApplication>
#include <QTest>

tst_SensorMonitorService::tst_SensorMonitorService() {}

void tst_SensorMonitorService::initTestCase() {
    // setup any global test data if needed
}

void tst_SensorMonitorService::cleanupTestCase() {
    // cleanup global test data
}

void tst_SensorMonitorService::init() {
    // create fresh instance for each test
    m_monitorService = std::make_unique<SensorMonitorService>();
    m_mockSensors.clear();
}

void tst_SensorMonitorService::cleanup() {
    // clean up after each test
    if (m_monitorService) {
        m_monitorService->stopMonitoring();
        m_monitorService.reset();
    }

    // cleanup mock sensors
    m_mockSensors.clear();
}

void tst_SensorMonitorService::testConstructor() {
    // test constructor creates valid SensorMonitorService
    auto testService = std::make_unique<SensorMonitorService>();

    QVERIFY(testService != nullptr);
    QVERIFY(testService->isMonitoring() == false); // should not be monitoring initially
    QVERIFY(testService->getRegisteredSensors().isEmpty()); // should have no sensors initially
}

void tst_SensorMonitorService::testAddSensor() {
    // test adding a single sensor
    auto mockSensor = createMockSensor("TestSensor");
    MockSensor* sensorPtr = mockSensor.get();

    m_monitorService->addSensor(sensorPtr);

    QVector<Sensor*> sensors = m_monitorService->getRegisteredSensors();
    QCOMPARE(sensors.size(), 1);
    QCOMPARE(sensors[0], sensorPtr);
}

void tst_SensorMonitorService::testAddMultipleSensors() {
    // test adding multiple sensors
    auto sensor1 = createMockSensor("Sensor1");
    auto sensor2 = createMockSensor("Sensor2");
    auto sensor3 = createMockSensor("Sensor3");

    MockSensor* ptr1 = sensor1.get();
    MockSensor* ptr2 = sensor2.get();
    MockSensor* ptr3 = sensor3.get();

    m_monitorService->addSensor(ptr1);
    m_monitorService->addSensor(ptr2);
    m_monitorService->addSensor(ptr3);

    QVector<Sensor*> sensors = m_monitorService->getRegisteredSensors();
    QCOMPARE(sensors.size(), 3);
    QVERIFY(sensors.contains(ptr1));
    QVERIFY(sensors.contains(ptr2));
    QVERIFY(sensors.contains(ptr3));
}

void tst_SensorMonitorService::testGetRegisteredSensors() {
    // test getting registered sensors
    QVERIFY(m_monitorService->getRegisteredSensors().isEmpty());

    auto sensor = createMockSensor("TestSensor");
    m_monitorService->addSensor(sensor.get());

    QVector<Sensor*> sensors = m_monitorService->getRegisteredSensors();
    QCOMPARE(sensors.size(), 1);
    QCOMPARE(sensors[0]->getName(), "TestSensor");
}

void tst_SensorMonitorService::testStartMonitoring() {
    // test starting monitoring with default interval
    QVERIFY(m_monitorService->isMonitoring() == false);

    m_monitorService->startMonitoring();

    QVERIFY(m_monitorService->isMonitoring() == true);
    QCOMPARE(m_monitorService->getCurrMonitorInterval(), 1000); // default interval
}

void tst_SensorMonitorService::testStartMonitoringWithCustomInterval() {
    // test starting monitoring with custom interval
    int customInterval = 500;

    m_monitorService->startMonitoring(customInterval);

    QVERIFY(m_monitorService->isMonitoring() == true);
    QCOMPARE(m_monitorService->getCurrMonitorInterval(), customInterval);
}

void tst_SensorMonitorService::testStopMonitoring() {
    // test stopping monitoring
    m_monitorService->startMonitoring();
    QVERIFY(m_monitorService->isMonitoring() == true);

    m_monitorService->stopMonitoring();

    QVERIFY(m_monitorService->isMonitoring() == false);
}

void tst_SensorMonitorService::testIsMonitoring() {
    // test monitoring state
    QVERIFY(m_monitorService->isMonitoring() == false);

    m_monitorService->startMonitoring();
    QVERIFY(m_monitorService->isMonitoring() == true);

    m_monitorService->stopMonitoring();
    QVERIFY(m_monitorService->isMonitoring() == false);
}

void tst_SensorMonitorService::testGetCurrMonitorInterval() {
    // test getting current monitor interval
    int interval = 750;

    m_monitorService->startMonitoring(interval);

    QCOMPARE(m_monitorService->getCurrMonitorInterval(), interval);
}

void tst_SensorMonitorService::testGetCurrMonitorIntervalSlot() {
    // test getting current monitor interval via slot
    int interval = 250;

    m_monitorService->startMonitoring(interval);

    QCOMPARE(m_monitorService->getCurrMonitorIntervalSlot(), interval);
}

void tst_SensorMonitorService::testCheckSensorsNormal() {
    // test checking sensors when all are in range
    auto sensor1 = createMockSensor("Sensor1", SensorType::UNKNOWN, 0.0, 100.0);
    auto sensor2 = createMockSensor("Sensor2", SensorType::UNKNOWN, 0.0, 100.0);

    sensor1->setMockValue(50.0);
    sensor1->setMockOutOfRange(false);
    sensor2->setMockValue(30.0);
    sensor2->setMockOutOfRange(false);

    m_monitorService->addSensor(sensor1.get());
    m_monitorService->addSensor(sensor2.get());

    QSignalSpy outOfRangeSpy(m_monitorService.get(), &SensorMonitorService::sensorOutOfRange);

    // manually trigger checkSensors (private method, so we use timer)
    m_monitorService->startMonitoring(50); // short interval

    QTest::qWait(100); // wait for at least one check

    QCOMPARE(outOfRangeSpy.count(), 0); // no signals should be emitted
}

void tst_SensorMonitorService::testCheckSensorsOutOfRange() {
    // test checking sensors when one is out of range
    auto sensor = createMockSensor("OutOfRangeSensor", SensorType::UNKNOWN, 0.0, 100.0);

    sensor->setMockValue(150.0); // out of range
    sensor->setMockOutOfRange(true);

    m_monitorService->addSensor(sensor.get());

    QSignalSpy outOfRangeSpy(m_monitorService.get(), &SensorMonitorService::sensorOutOfRange);

    m_monitorService->startMonitoring(50);

    waitForSignal(outOfRangeSpy, 1);

    QVERIFY(outOfRangeSpy.count() >= 1);

    // check signal arguments
    QList<QVariant> arguments = outOfRangeSpy.takeFirst();
    QCOMPARE(arguments.size(), 2);

    const Sensor* signalSensor = qvariant_cast<const Sensor*>(arguments[0]);
    double signalValue = arguments[1].toDouble();

    QCOMPARE(signalSensor, sensor.get());
    QCOMPARE(signalValue, 150.0);
}

void tst_SensorMonitorService::testCheckSensorsMultipleOutOfRange() {
    // test checking multiple sensors when several are out of range
    auto sensor1 = createMockSensor("Sensor1", SensorType::UNKNOWN, 0.0, 100.0);
    auto sensor2 = createMockSensor("Sensor2", SensorType::UNKNOWN, 0.0, 100.0);
    auto sensor3 = createMockSensor("Sensor3", SensorType::UNKNOWN, 0.0, 100.0);

    sensor1->setMockValue(150.0);
    sensor1->setMockOutOfRange(true);
    sensor2->setMockValue(50.0);
    sensor2->setMockOutOfRange(false);
    sensor3->setMockValue(-10.0);
    sensor3->setMockOutOfRange(true);

    m_monitorService->addSensor(sensor1.get());
    m_monitorService->addSensor(sensor2.get());
    m_monitorService->addSensor(sensor3.get());

    QSignalSpy outOfRangeSpy(m_monitorService.get(), &SensorMonitorService::sensorOutOfRange);

    m_monitorService->startMonitoring(50);

    waitForSignal(outOfRangeSpy, 2);

    QVERIFY(outOfRangeSpy.count() >= 2);
}

void tst_SensorMonitorService::testCheckSensorsMixed() {
    // test mixed scenario: some sensors in range, some out of range
    auto normalSensor = createMockSensor("NormalSensor", SensorType::UNKNOWN, 0.0, 100.0);
    auto outOfRangeSensor = createMockSensor("OutOfRangeSensor", SensorType::UNKNOWN, 0.0, 100.0);

    normalSensor->setMockValue(50.0);
    normalSensor->setMockOutOfRange(false);
    outOfRangeSensor->setMockValue(200.0);
    outOfRangeSensor->setMockOutOfRange(true);

    m_monitorService->addSensor(normalSensor.get());
    m_monitorService->addSensor(outOfRangeSensor.get());

    QSignalSpy outOfRangeSpy(m_monitorService.get(), &SensorMonitorService::sensorOutOfRange);

    m_monitorService->startMonitoring(50);

    waitForSignal(outOfRangeSpy, 1);

    QVERIFY(outOfRangeSpy.count() >= 1);

    // verify only the out-of-range sensor triggered signal
    QList<QVariant> arguments = outOfRangeSpy.takeFirst();
    const Sensor* signalSensor = qvariant_cast<const Sensor*>(arguments[0]);
    QCOMPARE(signalSensor, outOfRangeSensor.get());
}

void tst_SensorMonitorService::testSensorOutOfRangeSignal() {
    // test that sensorOutOfRange signal is emitted correctly
    auto sensor = createMockSensor("TestSensor", SensorType::UNKNOWN, 0.0, 100.0);

    sensor->setMockValue(999.0);
    sensor->setMockOutOfRange(true);

    m_monitorService->addSensor(sensor.get());

    QSignalSpy outOfRangeSpy(m_monitorService.get(), &SensorMonitorService::sensorOutOfRange);

    m_monitorService->startMonitoring(50);

    waitForSignal(outOfRangeSpy, 1);

    QCOMPARE(outOfRangeSpy.count(), 1);

    QList<QVariant> arguments = outOfRangeSpy.first();
    const Sensor* signalSensor = qvariant_cast<const Sensor*>(arguments[0]);
    double signalValue = arguments[1].toDouble();

    QCOMPARE(signalSensor->getName(), "TestSensor");
    QCOMPARE(signalValue, 999.0);
}

void tst_SensorMonitorService::testSensorOutOfRangeSignalMultiple() {
    // test multiple out-of-range signals
    auto sensor1 = createMockSensor("Sensor1", SensorType::UNKNOWN, 0.0, 100.0);
    auto sensor2 = createMockSensor("Sensor2", SensorType::UNKNOWN, 0.0, 100.0);

    sensor1->setMockValue(150.0);
    sensor1->setMockOutOfRange(true);
    sensor2->setMockValue(-50.0);
    sensor2->setMockOutOfRange(true);

    m_monitorService->addSensor(sensor1.get());
    m_monitorService->addSensor(sensor2.get());

    QSignalSpy outOfRangeSpy(m_monitorService.get(), &SensorMonitorService::sensorOutOfRange);

    m_monitorService->startMonitoring(50);

    waitForSignal(outOfRangeSpy, 2);

    QCOMPARE(outOfRangeSpy.count(), 2);
}

void tst_SensorMonitorService::testNoSignalWhenInRange() {
    // test that no signal is emitted when all sensors are in range
    auto sensor1 = createMockSensor("Sensor1", SensorType::UNKNOWN, 0.0, 100.0);
    auto sensor2 = createMockSensor("Sensor2", SensorType::UNKNOWN, 0.0, 100.0);

    sensor1->setMockValue(25.0);
    sensor1->setMockOutOfRange(false);
    sensor2->setMockValue(75.0);
    sensor2->setMockOutOfRange(false);

    m_monitorService->addSensor(sensor1.get());
    m_monitorService->addSensor(sensor2.get());

    QSignalSpy outOfRangeSpy(m_monitorService.get(), &SensorMonitorService::sensorOutOfRange);

    m_monitorService->startMonitoring(50);

    QTest::qWait(200); // wait for multiple checks

    QCOMPARE(outOfRangeSpy.count(), 0);
}

void tst_SensorMonitorService::testTimerIntegration() {
    // test timer integration and multiple checks
    auto sensor = createMockSensor("TestSensor", SensorType::UNKNOWN, 0.0, 100.0);

    sensor->setMockValue(200.0);
    sensor->setMockOutOfRange(true);

    m_monitorService->addSensor(sensor.get());

    QSignalSpy outOfRangeSpy(m_monitorService.get(), &SensorMonitorService::sensorOutOfRange);

    m_monitorService->startMonitoring(100); // check every 100ms

    QTest::qWait(350); // wait for ~3 checks

    QVERIFY(outOfRangeSpy.count() >= 3); // should have multiple signals
}

void tst_SensorMonitorService::testTimerIntervalChange() {
    // test changing monitoring interval
    m_monitorService->startMonitoring(1000);
    QCOMPARE(m_monitorService->getCurrMonitorInterval(), 1000);

    m_monitorService->stopMonitoring();
    m_monitorService->startMonitoring(500);
    QCOMPARE(m_monitorService->getCurrMonitorInterval(), 500);
}

void tst_SensorMonitorService::testEmptyMonitoring() {
    // test monitoring without any sensors
    QSignalSpy outOfRangeSpy(m_monitorService.get(), &SensorMonitorService::sensorOutOfRange);

    m_monitorService->startMonitoring(50);

    QTest::qWait(150);

    QCOMPARE(outOfRangeSpy.count(), 0);
    QVERIFY(m_monitorService->isMonitoring() == true);
}

void tst_SensorMonitorService::testMonitoringWithoutSensors() {
    // test starting monitoring before adding sensors
    m_monitorService->startMonitoring(100);
    QVERIFY(m_monitorService->isMonitoring() == true);

    // add sensor after monitoring started
    auto sensor = createMockSensor("LateSensor", SensorType::UNKNOWN, 0.0, 100.0);
    sensor->setMockValue(150.0);
    sensor->setMockOutOfRange(true);

    m_monitorService->addSensor(sensor.get());

    QSignalSpy outOfRangeSpy(m_monitorService.get(), &SensorMonitorService::sensorOutOfRange);

    waitForSignal(outOfRangeSpy, 1);

    QVERIFY(outOfRangeSpy.count() >= 1);
}

void tst_SensorMonitorService::testRestartMonitoring() {
    // test restarting monitoring
    auto sensor = createMockSensor("TestSensor", SensorType::UNKNOWN, 0.0, 100.0);
    sensor->setMockValue(150.0);
    sensor->setMockOutOfRange(true);

    m_monitorService->addSensor(sensor.get());

    // start monitoring
    m_monitorService->startMonitoring(100);
    QVERIFY(m_monitorService->isMonitoring() == true);

    // stop monitoring
    m_monitorService->stopMonitoring();
    QVERIFY(m_monitorService->isMonitoring() == false);

    // restart monitoring
    m_monitorService->startMonitoring(50);
    QVERIFY(m_monitorService->isMonitoring() == true);

    QSignalSpy outOfRangeSpy(m_monitorService.get(), &SensorMonitorService::sensorOutOfRange);

    waitForSignal(outOfRangeSpy, 1);

    QVERIFY(outOfRangeSpy.count() >= 1);
}

// helper methods implementation
std::unique_ptr<MockSensor> tst_SensorMonitorService::createMockSensor(const std::string& name,
                                                                       SensorType type,
                                                                       double minVal,
                                                                       double maxVal) {
    auto sensor = std::make_unique<MockSensor>(
        static_cast<int>(m_mockSensors.size()) + 1,
        name,
        type,
        minVal,
        maxVal
        );

    m_mockSensors.push_back(std::move(sensor));
    return std::move(m_mockSensors.back());
}

void tst_SensorMonitorService::waitForSignal(QSignalSpy& spy, int expectedCount, int timeout) {
    int elapsed = 0;
    const int interval = 10;

    while (spy.count() < expectedCount && elapsed < timeout) {
        QTest::qWait(interval);
        elapsed += interval;
    }
}

// register test class with Qt's test framework
QTEST_MAIN(tst_SensorMonitorService)
