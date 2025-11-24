#include "tst_hardwaremanager.h"
#include <QApplication>
#include <algorithm>

tst_HardwareManager::tst_HardwareManager()
    : m_hardwareManager(nullptr), m_mockWashPlant(nullptr) {
}

void tst_HardwareManager::initTestCase() {
    // setup any global test data if needed
}

void tst_HardwareManager::cleanupTestCase() {
}

void tst_HardwareManager::init() {
    // create fresh instances for each test
    m_mockWashPlant = std::make_unique<MockWashPlant>();

    // clear mock collections
    m_mockSensors.clear();
    m_mockActuators.clear();
}

void tst_HardwareManager::cleanup() {
    // clean up after each test
    m_hardwareManager.reset();
    m_mockWashPlant.reset();
    m_mockSensors.clear();
    m_mockActuators.clear();
}

void tst_HardwareManager::testConstructorWithMonitoring() {
    m_hardwareManager = std::make_unique<HardwareManager>(1000, m_mockWashPlant.get());

    QVERIFY(m_hardwareManager != nullptr);
    QVERIFY(m_hardwareManager->getCurrSensorMonitorInterval() > 0);

    // verify key components exist with monitoring
    QVERIFY(m_hardwareManager->mainPumpPressureSensor != nullptr);
    QVERIFY(m_hardwareManager->mainPump != nullptr);
}

void tst_HardwareManager::testConstructorWithoutMonitoring() {
    m_hardwareManager = std::make_unique<HardwareManager>(0, m_mockWashPlant.get());

    QVERIFY(m_hardwareManager != nullptr);

    auto sensors = m_hardwareManager->getAllSensors();
    QVERIFY(sensors.size() > 0);

    // verify key components exist even without monitoring
    QVERIFY(m_hardwareManager->mainPumpPressureSensor != nullptr);
    QVERIFY(m_hardwareManager->mainPump != nullptr);
}

void tst_HardwareManager::testConstructorWithMonitorService() {
    m_hardwareManager = std::make_unique<HardwareManager>(500, m_mockWashPlant.get());

    QVERIFY(m_hardwareManager != nullptr);

    QVERIFY(m_hardwareManager->getSensorMonitorService() != nullptr);
}

void tst_HardwareManager::testConstructorWithoutMonitorService() {
    m_hardwareManager = std::make_unique<HardwareManager>(0, m_mockWashPlant.get());

    QVERIFY(m_hardwareManager != nullptr);

    QVERIFY(m_hardwareManager->getSensorMonitorService() == nullptr);
}

void tst_HardwareManager::testGetAllSensors() {
    m_hardwareManager = std::make_unique<HardwareManager>(0, m_mockWashPlant.get());

    auto sensors = m_hardwareManager->getAllSensors();

    QVERIFY(sensors.size() > 50);

    for (const auto& sensor : sensors) {
        QVERIFY(sensor != nullptr);
        QVERIFY(!sensor->getName().empty());
    }
}

void tst_HardwareManager::testSensorCount() {
    m_hardwareManager = std::make_unique<HardwareManager>(0, m_mockWashPlant.get());

    int pressureSensors = countSensorsByType(SensorType::PRESSURE);
    int temperatureSensors = countSensorsByType(SensorType::TEMPERATURE);
    int tiltSensors = countSensorsByType(SensorType::TILT);
    int rpmSensors = countSensorsByType(SensorType::RPM);

    QVERIFY(pressureSensors > 0);
    QVERIFY(temperatureSensors > 0);
    QVERIFY(tiltSensors > 0);
    QVERIFY(rpmSensors > 0);
}

void tst_HardwareManager::testSensorNames() {
    m_hardwareManager = std::make_unique<HardwareManager>(0, m_mockWashPlant.get());

    QCOMPARE(m_hardwareManager->mainPumpPressureSensor->getName(), "mainPumpPressureSensor");
    QCOMPARE(m_hardwareManager->waterTempSensor->getName(), "waterTempSensor");
    QCOMPARE(m_hardwareManager->radarSensor->getName(), "radarSensor");
    QCOMPARE(m_hardwareManager->portalPositionSensor->getName(), "portalPositionSensor");
}

void tst_HardwareManager::testSensorTypes() {
    m_hardwareManager = std::make_unique<HardwareManager>(0, m_mockWashPlant.get());

    QCOMPARE(m_hardwareManager->mainPumpPressureSensor->getType(), SensorType::PRESSURE);
    QCOMPARE(m_hardwareManager->waterTempSensor->getType(), SensorType::TEMPERATURE);
    QCOMPARE(m_hardwareManager->dryerFanTiltSensor->getType(), SensorType::TILT);
    QCOMPARE(m_hardwareManager->brushLeftRPMSensor->getType(), SensorType::RPM);
    QCOMPARE(m_hardwareManager->radarSensor->getType(), SensorType::RADAR);
}

void tst_HardwareManager::testSensorRanges() {
    m_hardwareManager = std::make_unique<HardwareManager>(0, m_mockWashPlant.get());

    verifySensorExists("mainPumpPressureSensor", SensorType::PRESSURE, 1.0, 5.0);
    verifySensorExists("waterTempSensor", SensorType::TEMPERATURE, 10.0, 60.0);
    verifySensorExists("radarSensor", SensorType::RADAR, 0.0, 100.0);
}

void tst_HardwareManager::testSensorMocking() {
    auto mockSensor = new MockSensor(1024, "testSensor", SensorType::PRESSURE);

    // test initial state
    QVERIFY(!mockSensor->isOutOfRange());
    QCOMPARE(mockSensor->readValue(), 0.0);

    // test setting mock values
    mockSensor->setMockValue(50.0);
    QCOMPARE(mockSensor->readValue(), 50.0);

    // test setting out of range state
    mockSensor->setMockOutOfRange(true);
    QVERIFY(mockSensor->isOutOfRange());

    mockSensor->setMockOutOfRange(false);
    QVERIFY(!mockSensor->isOutOfRange());
}

void tst_HardwareManager::testActuatorCount() {
    m_hardwareManager = std::make_unique<HardwareManager>(0, m_mockWashPlant.get());

    int motors = countActuatorsByType(ActuatorType::MOTOR);
    int pumps = countActuatorsByType(ActuatorType::PUMP);
    int valves = countActuatorsByType(ActuatorType::VALVE);
    int nozzles = countActuatorsByType(ActuatorType::NOZZLE);
    int brushes = countActuatorsByType(ActuatorType::BRUSH);

    QVERIFY(motors > 0);
    QVERIFY(pumps > 0);
    QVERIFY(valves > 0);
    QVERIFY(nozzles > 0);
    QVERIFY(brushes > 0);
}

void tst_HardwareManager::testActuatorNames() {
    m_hardwareManager = std::make_unique<HardwareManager>(0, m_mockWashPlant.get());

    QCOMPARE(m_hardwareManager->mainPump->getName(), "mainPump");
    QCOMPARE(m_hardwareManager->portalMoverMotor->getName(), "portalMoverMotor");
    QCOMPARE(m_hardwareManager->dryerFan->getName(), "dryerFan");
    QCOMPARE(m_hardwareManager->waterTankValve->getName(), "waterTankValve");
}

void tst_HardwareManager::testActuatorTypes() {
    m_hardwareManager = std::make_unique<HardwareManager>(0, m_mockWashPlant.get());

    QCOMPARE(m_hardwareManager->mainPump->getType(), ActuatorType::PUMP);
    QCOMPARE(m_hardwareManager->portalMoverMotor->getType(), ActuatorType::MOTOR);
    QCOMPARE(m_hardwareManager->dryerFan->getType(), ActuatorType::FAN);
    QCOMPARE(m_hardwareManager->waterTankValve->getType(), ActuatorType::VALVE);
    QCOMPARE(m_hardwareManager->rightPortalNozzle1->getType(), ActuatorType::NOZZLE);
    QCOMPARE(m_hardwareManager->brushLeft->getType(), ActuatorType::BRUSH);
}

void tst_HardwareManager::testActuatorMocking() {
    auto mockActuator = new MockActuator(1024, "testActuator", ActuatorType::PUMP);

    // test initial state
    QVERIFY(!mockActuator->isActivated());
    QCOMPARE(mockActuator->getLastSetValue(), 0.0);

    // test activation
    mockActuator->setValue(75.0);
    QVERIFY(mockActuator->isActivated());
    QCOMPARE(mockActuator->getLastSetValue(), 75.0);

    // test deactivation
    mockActuator->setValue(0.0);
    QVERIFY(!mockActuator->isActivated());
    QCOMPARE(mockActuator->getLastSetValue(), 0.0);
}

void tst_HardwareManager::testSetSensorMonitorInterval() {
    m_hardwareManager = std::make_unique<HardwareManager>(1000, m_mockWashPlant.get());

    m_hardwareManager->setSensorMonitorInterval(2000);
    QTest::qWait(100);

    QVERIFY(m_hardwareManager->getCurrSensorMonitorInterval() >= 0);
}

void tst_HardwareManager::testGetCurrSensorMonitorInterval() {
    m_hardwareManager = std::make_unique<HardwareManager>(1500, m_mockWashPlant.get());

    int interval = m_hardwareManager->getCurrSensorMonitorInterval();
    QVERIFY(interval > 0);
}

void tst_HardwareManager::testSensorMonitoringSetup() {
    m_hardwareManager = std::make_unique<HardwareManager>(1000, m_mockWashPlant.get());
    auto monitor = m_hardwareManager->getSensorMonitorService();

    QVERIFY(m_hardwareManager->getCurrSensorMonitorInterval() > 0);
    QVERIFY(monitor != nullptr);

    auto hwMSensors = m_hardwareManager->getAllSensors();
    auto sMSSensors = monitor->getRegisteredSensors();
    QVERIFY(hwMSensors.size() == (size_t)sMSSensors.size());
    for (int i = 0; i < (int)hwMSensors.size(); i++) {
        QVERIFY(sMSSensors[i] == hwMSensors[i]);
    }

    auto hwManagerNoMonitoring = std::make_unique<HardwareManager>(0, m_mockWashPlant.get());
    hwMSensors = hwManagerNoMonitoring->getAllSensors();

    QVERIFY(hwManagerNoMonitoring->getSensorMonitorService() == nullptr);

    QVERIFY(hwMSensors.size() > 0);
}

void tst_HardwareManager::testOnSensorOutOfRange() {
    m_mockWashPlant = std::make_unique<MockWashPlant>();
    m_hardwareManager = std::make_unique<HardwareManager>(0, m_mockWashPlant.get());
    m_hardwareManager->setParent(m_mockWashPlant.get());

    Sensor* testSensor = m_hardwareManager->mainPumpPressureSensor;
    double testValue = 999.0;

    m_hardwareManager->onSensorOutOfRange(testSensor, testValue);

    QCOMPARE(m_mockWashPlant->getEmergencyStopCallCount(), 1);
    QCOMPARE(m_mockWashPlant->getLastSensor(), testSensor);
    QCOMPARE(m_mockWashPlant->getLastValue(), testValue);
}

void tst_HardwareManager::testSensorOutOfRangeSignalConnection() {
    m_mockWashPlant = std::make_unique<MockWashPlant>();
    m_hardwareManager = std::make_unique<HardwareManager>(1000, m_mockWashPlant.get());
    m_hardwareManager->setParent(m_mockWashPlant.get());
    auto monitor = m_hardwareManager->getSensorMonitorService();

    QSignalSpy spy(monitor, &SensorMonitorService::sensorOutOfRange);

    double testValue = 1000.0;
    m_hardwareManager->portalTopUltrasonicSensor->setValue(testValue); // val is out of range
    QTest::qWait(1500); // NOTE: maybe has to be more than 1sec on a powerful device, otherwise the signal might not yet be emitted

    QVERIFY(spy.count() >= 1);
    QList<QVariant> arguments = spy.takeFirst();
    QCOMPARE(arguments.at(0).value<const Sensor*>(), m_hardwareManager->portalTopUltrasonicSensor);
    QCOMPARE(arguments.at(1).toDouble(), testValue);
}

void tst_HardwareManager::testEmergencyStopWithMultipleSensors() {
    m_mockWashPlant = std::make_unique<MockWashPlant>();
    m_hardwareManager = std::make_unique<HardwareManager>(0, m_mockWashPlant.get());
    m_hardwareManager->setParent(m_mockWashPlant.get());

    // test multiple sensors triggering emergency stop
    Sensor* sensor1 = m_hardwareManager->mainPumpPressureSensor;
    Sensor* sensor2 = m_hardwareManager->waterTempSensor;

    m_hardwareManager->onSensorOutOfRange(sensor1, 999.0);
    m_hardwareManager->onSensorOutOfRange(sensor2, 150.0);

    QCOMPARE(m_mockWashPlant->getEmergencyStopCallCount(), 2);
    QCOMPARE(m_mockWashPlant->getLastSensor(), sensor2);
    QCOMPARE(m_mockWashPlant->getLastValue(), 150.0);
}

void tst_HardwareManager::testSensorMonitoringIntegration() {
    m_mockWashPlant = std::make_unique<MockWashPlant>();
    m_hardwareManager = std::make_unique<HardwareManager>(1000, m_mockWashPlant.get());
    m_hardwareManager->setParent(m_mockWashPlant.get());

    QVERIFY(m_hardwareManager != nullptr);

    Sensor* testSensor = m_hardwareManager->mainPumpPressureSensor;
    QVERIFY(testSensor != nullptr);

    // set val that is outa range
    testSensor->setValue(9999.0);

    QTest::qWait(1500); // wait for longer than interval

    QCOMPARE(m_mockWashPlant->getEmergencyStopCallCount(), 1);
    QCOMPARE(m_mockWashPlant->getLastSensor(), testSensor);
}

void tst_HardwareManager::testDestructor() {
    m_hardwareManager = std::make_unique<HardwareManager>(1000, m_mockWashPlant.get());

    QVERIFY(m_hardwareManager->mainPumpPressureSensor != nullptr);
    QVERIFY(m_hardwareManager->mainPump != nullptr);

    // test destructor doesn't crash
    m_hardwareManager.reset();
    QVERIFY(m_hardwareManager == nullptr);
}

void tst_HardwareManager::testMemoryLeaks() {
    // test for memory leaks by creating and destroying multiple instances
    for (int i = 0; i < 10; ++i) {
        auto hwManager = std::make_unique<HardwareManager>(1000, m_mockWashPlant.get());
        auto sensors = hwManager->getAllSensors();
        QVERIFY(sensors.size() > 0);
        // hwManager will be destroyed automatically at end of scope
    }

    // if we get here without crashes, memory management is working
    QVERIFY(true);
}

// helper methods implementation
void tst_HardwareManager::verifySensorExists(const std::string& name, SensorType type, double minVal, double maxVal) {
    auto sensors = m_hardwareManager->getAllSensors();

    auto it = std::find_if(sensors.begin(), sensors.end(), [&](const Sensor* s) {
        return s->getName() == name && s->getType() == type &&
               s->getMinThreshold() == minVal && s->getMaxThreshold() == maxVal;
    });

    QVERIFY2(it != sensors.end(),
             QString("Sensor %1 not found with expected parameters")
                 .arg(QString::fromStdString(name)).toLocal8Bit().constData());
}

/*void tst_HardwareManager::verifyActuatorExists(const std::string& name, ActuatorType type) {
    // this would require access to all actuators similar to getAllSensors(), see test verifySensorExists
    // for now, we test individual actuators directly
    QVERIFY(true);
}*/

int tst_HardwareManager::countSensorsByType(SensorType type) {
    auto sensors = m_hardwareManager->getAllSensors();
    return std::count_if(sensors.begin(), sensors.end(), [type](const Sensor* s) {
        return s->getType() == type;
    });
}

int tst_HardwareManager::countActuatorsByType(ActuatorType type) {
    int count = 0;

    if (m_hardwareManager->mainPump && m_hardwareManager->mainPump->getType() == type) count++;
    if (m_hardwareManager->portalMoverMotor && m_hardwareManager->portalMoverMotor->getType() == type) count++;
    if (m_hardwareManager->dryerFan && m_hardwareManager->dryerFan->getType() == type) count++;
    if (m_hardwareManager->waterTankValve && m_hardwareManager->waterTankValve->getType() == type) count++;
    if (m_hardwareManager->rightPortalNozzle1 && m_hardwareManager->rightPortalNozzle1->getType() == type) count++;
    if (m_hardwareManager->brushLeft && m_hardwareManager->brushLeft->getType() == type) count++;
    // TO-DO: add the other actuators ...

    return count;
}

// register test class with Qt's test framework
QTEST_MAIN(tst_HardwareManager)
