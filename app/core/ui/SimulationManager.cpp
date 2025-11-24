#include "SimulationManager.h"

#include <QDebug>

#include "mainwindow.h"

SimulationManager::SimulationManager(HardwareManager *hwM, QObject *parent) : QObject(parent), hwM_(hwM) {
    // Default sensors
    hwM->portalPositionSensor->setValue(1);
    hwM->portalTopUltrasonicSensor->setValue(1);
    hwM->portalSideUltrasonicSensor->setValue(1);
    hwM->waterTankLevelSensor->setValue(1200);
    hwM->soapTankLevelSensor->setValue(1200);
    hwM->insectRepellentTankLevelSensor->setValue(1200);
    hwM->foamWaxTankLevelSensor->setValue(1200);
    hwM->polishTankLevelSensor->setValue(1200);
    hwM->dryerFanTiltSensor->setValue(0);

    connect((MainWindow *)parent, &MainWindow::resetPortalPosToInit, this, &SimulationManager::portalBackToInitPosOnAllPhasesFinished);
}

SimulationManager::~SimulationManager() { stopCurrentSimulation(); }

void SimulationManager::startPhaseSimulation(const WashphaseType &washphaseType) {
    // stop any current simulation first, if for some unknown reason there is still one running
    stopCurrentSimulation();

    currentWashphaseType_ = washphaseType;
    simulationState_.clear();

    if (!(washphaseType == WashphaseType::WHEEL_WASH || washphaseType == WashphaseType::UNDERBODY_WASH)) {
        bool *phaseEventLoopEnd = new bool(false);

        bool isDryingPhase = washphaseType == WashphaseType::DRYING;
        bool isPolishPhase = washphaseType == WashphaseType::POLISH;
        bool isBrushPhase = washphaseType == WashphaseType::PRE_WASH || washphaseType == WashphaseType::MAIN_WASH || isPolishPhase;
        double interpolationMultiplier = (isPolishPhase || isDryingPhase) ? 0.5 : 1.0;

        bool *portalPositionedStartPtr = new bool(false);
        bool *portalPositionedSecondStartPtr = new bool(false);
        bool *portalPositionedEndPtr = new bool(false);

        MainWindow *mw = ((MainWindow *)parent());
        QPointF posStart, posEnd;
        // move portal from back of the wash plant to front of the vehicle
        posStart = mw->mapToNormalized(mw->getVehicleItem()->vehicleContourPoints.at(mw->getVehicleItem()->vehicleContourPoints.size() - 1));

        if (isBrushPhase || isDryingPhase) {
            /* for isDryingPhase dryerFrontTopUltrasonicSensor and dryerBackTopUltrasonicSensor with an offset in both directions from posStart.y(),
             * could be used instead of portalTopUltrasonicSensor */
            // clang-format off
            interpolateSensorValues(
                {
                    {hwM_->portalPositionSensor},
                    {hwM_->portalTopUltrasonicSensor}
                },
                {posStart.x(), posStart.y()},
                portalPositionedStartPtr,
                {1.0, 2.0}
            );


            if (isDryingPhase) {
                interpolateSensorValues(
                    {
                        {hwM_->dryerFrontTopUltrasonicSensor},
                        {hwM_->dryerBackTopUltrasonicSensor},
                        {hwM_->dryerFanTiltSensor}
                    },
                    {posStart.y(), posStart.y(), 0.0},
                    nullptr,
                    {2.0, 2.0, 90.0}
                );
            }
            // clang-format on
        } else {
            interpolateSensorValue(hwM_->portalPositionSensor, posStart.x(), portalPositionedStartPtr);
        }

        posEnd = mw->mapToNormalized(mw->getVehicleItem()->vehicleContourPoints.at(0));

        QTimer *yUpdateTimer = createTimer(2);
        bool *yUpdateActive = new bool(true);
        connect(yUpdateTimer, &QTimer::timeout, this, [=]() {
            if (*yUpdateActive) {
                double xNorm = hwM_->portalPositionSensor->readValue();

                QPointF closestPoint;
                double minDist = std::numeric_limits<double>::max();
                for (const QPointF &ptLocal : std::as_const(mw->getVehicleItem()->vehicleContourPoints)) {
                    QPointF ptScene = mw->mapToNormalized(ptLocal);
                    double dist = std::abs(ptScene.x() - xNorm);
                    if (dist < minDist) {
                        minDist = dist;
                        closestPoint = ptScene;
                    }
                }

                double yNorm = closestPoint.y();
                hwM_->portalTopUltrasonicSensor->setValue(yNorm);
            }
        });

        QTimer *portalLoop = createTimer(2);
        connect(portalLoop, &QTimer::timeout, this, [=]() {
            if (*portalPositionedStartPtr) {
                *portalPositionedStartPtr = false;

                if (isBrushPhase) {
                    // clang-format off
                    interpolateSensorValues(
                        {
                            {hwM_->leftBrushPressureSensor, hwM_->rightBrushPressureSensor, hwM_->topBrushPressureSensor},
                            {hwM_->brushLeftRPMSensor, hwM_->brushRightRPMSensor, hwM_->brushTopRPMSensor}
                        },
                        {25.0, 120.0},
                        nullptr,
                        {200.0, 1000.0}
                    );
                    // clang-format on
                }
                else if (isDryingPhase) {
                    interpolateSensorValue(hwM_->dryerFanAirflowSensor, 50.0, nullptr, 400.0);
                }

                QTimer::singleShot(1000, [=]() {
                    hwM_->portalSideUltrasonicSensor->setValue(0.2);

                    interpolateSensorValue(hwM_->portalPositionSensor, posEnd.x(), portalPositionedEndPtr, interpolationMultiplier);
                    if (isBrushPhase || isDryingPhase) {
                        // activates contour ui tracking on y-axis TO-DO: for drying brush image has to be replaces with static dryer box
                        yUpdateTimer->start();
                    }
                });
            }

            if (*portalPositionedEndPtr) {
                *portalPositionedEndPtr = false;
                hwM_->portalSideUltrasonicSensor->setValue(1);
                QTimer::singleShot(1000, [=]() {
                    hwM_->portalSideUltrasonicSensor->setValue(0.2);
                    interpolateSensorValue(hwM_->portalPositionSensor, posStart.x(), portalPositionedSecondStartPtr, interpolationMultiplier);
                });
            }

            if (*portalPositionedSecondStartPtr) {
                *portalPositionedSecondStartPtr = false;
                *yUpdateActive = false;
                yUpdateTimer->stop();
                if (isBrushPhase) {
                    // clang-format off
                    interpolateSensorValues(
                        {
                            {hwM_->leftBrushPressureSensor, hwM_->rightBrushPressureSensor, hwM_->topBrushPressureSensor},
                            {hwM_->brushLeftRPMSensor, hwM_->brushRightRPMSensor, hwM_->brushTopRPMSensor}
                        },
                        {0.0, 0.0},
                        nullptr,
                        {200.0, 1000.0}
                    );
                    // clang-format on
                    interpolateSensorValue(hwM_->portalTopUltrasonicSensor, 1.0, nullptr, 3.0);
                }
                else if (isDryingPhase) {
                    interpolateSensorValue(hwM_->dryerFanAirflowSensor, 0.0, nullptr, 400.0);
                    // clang-format off
                    interpolateSensorValues(
                        {
                            {hwM_->dryerFrontTopUltrasonicSensor},
                            {hwM_->dryerBackTopUltrasonicSensor}
                        },
                        {1.0, 1.0},
                        nullptr,
                        {2.0, 2.0}
                        );
                    // clang-format on
                    interpolateSensorValue(hwM_->portalTopUltrasonicSensor, 1.0, nullptr, 3.0);
                }

                QTimer::singleShot(1300, [=]() {
                    hwM_->portalSideUltrasonicSensor->setValue(1);
                    *phaseEventLoopEnd = true;
                });
            }

            if (*phaseEventLoopEnd) {
                portalLoop->stop();
            }
        });
        /* the "potential" mem leak warning here is stupid cuz the ptr's seem to be garbage collected in some way cuz by explicitly freeing them
         * in the "if (*phaseEventLoopEnd)" condition which is called once upon a phase finishing, we get a double free exception */
        portalLoop->start();
    }

    // Setup phase-specific simulation
    switch (washphaseType) {
        case WashphaseType::WHEEL_WASH:
            setupWheelWashSim();
            break;
        case WashphaseType::UNDERBODY_WASH:
            setupUnderbodyWashSim();
            break;
        default:
            // TO-DO: IDK what do we do if the phase could not be found?
            break;
    }

    qDebug() << "Started simulation for phase:" << EnumUtils::toString(washphaseType);
}

void SimulationManager::stopCurrentSimulation() {
    if (currentWashphaseType_ != WashphaseType::NONE) {
        qDebug() << "Stopping simulation for phase:" << QString(EnumUtils::toString(currentWashphaseType_));
        clearCurrentSimulation();
    }
}

void SimulationManager::clearCurrentSimulation() {
    // stop and delete all active timers
    for (auto *timer : std::as_const(activeTimers_)) {
        timer->stop();
        timer->deleteLater();
    }
    activeTimers_.clear();
    simulationState_.clear();
    currentWashphaseType_ = WashphaseType::NONE;
}

QTimer *SimulationManager::createTimer(int intervalMs) {
    QTimer *timer = new QTimer(this);
    timer->setInterval(intervalMs);
    activeTimers_.append(timer);
    return timer;
}

void SimulationManager::setupUnderbodyWashSim() {
    // hwM_->underbodyNozzleRod1TiltSensor->setValue(5000.0); // sensor out of range -> emergency stop trigger

    // Initialize "persistent" variables that we need during multiple update function calls
    simulationState_["rod1_tilt"] = 0.0;
    simulationState_["rod2_tilt"] = 0.0;
    simulationState_["rod1_dir"] = 1;
    simulationState_["rod2_dir"] = 1;

    QTimer *rod1Timer = createTimer(200);
    QTimer *rod2Timer = createTimer(200);

    connect(rod1Timer, &QTimer::timeout, this, &SimulationManager::updateUnderbodyRod1);
    connect(rod2Timer, &QTimer::timeout, this, &SimulationManager::updateUnderbodyRod2);

    rod1Timer->start();
    rod2Timer->start();
}

void SimulationManager::updateUnderbodyRod1() {
    // check if we are really in the phase that needs this update call
    if (currentWashphaseType_ != WashphaseType::UNDERBODY_WASH && currentWashphaseType_ != WashphaseType::RINSE) return;

    double tilt = simulationState_["rod1_tilt"].toDouble();
    int dir = simulationState_["rod1_dir"].toInt();

    if (dir == 1) {
        tilt += 5.0;
        if (tilt >= 45.0) dir = -1;
    } else {
        tilt -= 5.0;
        if (tilt <= -45.0) dir = 1;
    }

    simulationState_["rod1_tilt"] = tilt;
    simulationState_["rod1_dir"] = dir;

    hwM_->underbodyNozzleRod1TiltSensor->setValue(tilt);
}

void SimulationManager::updateUnderbodyRod2() {
    // check if we are really in the phase that needs this update call
    if (currentWashphaseType_ != WashphaseType::UNDERBODY_WASH && currentWashphaseType_ != WashphaseType::RINSE) return;

    double tilt = simulationState_["rod2_tilt"].toDouble();
    int dir = simulationState_["rod2_dir"].toInt();

    if (dir == 1) {
        tilt += 5.0;
        if (tilt >= 45.0) dir = -1;
    } else {
        tilt -= 5.0;
        if (tilt <= -45.0) dir = 1;
    }

    simulationState_["rod2_tilt"] = tilt;
    simulationState_["rod2_dir"] = dir;

    // update hardware
    hwM_->underbodyNozzleRod2TiltSensor->setValue(tilt);
}

void SimulationManager::setupWheelWashSim() {
    bool *phaseEventLoopEnd = new bool(false);

    bool *portalPositionedStartPtr = new bool(false);
    bool *portalAtFirstWheelPtr = new bool(false);
    bool *portalAtCentreOfFirstWheelPtr = new bool(false);
    bool *portalAtSecondWheelPtr = new bool(false);
    bool *portalAtCentreOfSecondWheelPtr = new bool(false);

    MainWindow *mw = ((MainWindow *)parent());
    // move portal from back of the wash plant to front of the vehicle
    QPointF posStart = mw->mapToNormalized(mw->getVehicleItem()->vehicleContourPoints.at(mw->getVehicleItem()->vehicleContourPoints.size() - 1));
    interpolateSensorValue(hwM_->portalPositionSensor, posStart.x(), portalPositionedStartPtr);

    /*
     * The start of the wheel is considered as a point on a circle right of that center (unit circle angle = 0°)
     * The end of the wheel is considered as a point on a circle left of that center (unit circle angle = 180°)
     * Each wheel is basically a square, with its origin top left
     */
    std::vector<std::vector<int>> wheelPositions = mw->getVehicleItem()->getWheelPositions();
    float wheelRadius = mw->getVehicleItem()->getWheelSize() / 2.0;

    // Front
    QPointF wheelFrontStart = QPointF(wheelPositions[0][0] + wheelRadius * 2.0, wheelPositions[0][1] + wheelRadius);
    QPointF wheelFrontCenter = QPointF(wheelPositions[0][0] + wheelRadius, wheelPositions[0][1] + wheelRadius);
    QPointF wheelFrontEnd = QPointF(wheelPositions[0][0], wheelPositions[0][1] + wheelRadius);
    wheelFrontStart = mw->mapToNormalized(wheelFrontStart);
    wheelFrontCenter = mw->mapToNormalized(wheelFrontCenter);
    wheelFrontEnd = mw->mapToNormalized(wheelFrontEnd);

    // Rear
    QPointF wheelRearStart = QPointF(wheelPositions[1][0] + wheelRadius * 2.0, wheelPositions[1][1] + wheelRadius);
    QPointF wheelRearCenter = QPointF(wheelPositions[1][0] + wheelRadius, wheelPositions[1][1] + wheelRadius);
    QPointF wheelRearEnd = QPointF(wheelPositions[1][0], wheelPositions[1][1] + wheelRadius);
    wheelRearStart = mw->mapToNormalized(wheelRearStart);
    wheelRearCenter = mw->mapToNormalized(wheelRearCenter);
    wheelRearEnd = mw->mapToNormalized(wheelRearEnd);

    QTimer *portalLoop = createTimer(2);
    connect(portalLoop, &QTimer::timeout, this, [=]() {
        if (*portalPositionedStartPtr) {
            *portalPositionedStartPtr = false;

            QTimer::singleShot(1000, [=]() {
                hwM_->portalSideUltrasonicSensor->setValue(0.2);
                interpolateSensorValue(hwM_->portalPositionSensor, wheelFrontStart.x(), portalAtFirstWheelPtr);
            });
        }

        if (*portalAtFirstWheelPtr) {
            *portalAtFirstWheelPtr = false;
            hwM_->portalSideUltrasonicSensor->setValue(0.3);
            QTimer::singleShot(1000, [=]() {
                interpolateSensorValue(hwM_->portalPositionSensor, wheelFrontEnd.x(), nullptr);
                hwM_->portalSideUltrasonicSensor->setValue(0.2);
                QTimer::singleShot(1000, [=]() {
                    hwM_->portalSideUltrasonicSensor->setValue(0.3);
                    interpolateSensorValue(hwM_->portalPositionSensor, wheelFrontCenter.x(), portalAtCentreOfFirstWheelPtr);
                    QTimer::singleShot(250, [=]() { hwM_->portalSideUltrasonicSensor->setValue(0.2); });
                });
            });
        }

        if (*portalAtCentreOfFirstWheelPtr) {
            *portalAtCentreOfFirstWheelPtr = false;

            activateWheelWashBrushesAndOpenValve();
            QTimer::singleShot(7500, [=]() {
                deactivateWheelWashBrushesAndCloseValve();
                interpolateSensorValue(hwM_->portalPositionSensor, wheelRearStart.x(), portalAtSecondWheelPtr);
            });
        }

        if (*portalAtSecondWheelPtr) {
            *portalAtSecondWheelPtr = false;

            hwM_->portalSideUltrasonicSensor->setValue(0.3);
            QTimer::singleShot(1000, [=]() {
                interpolateSensorValue(hwM_->portalPositionSensor, wheelRearEnd.x(), nullptr);
                hwM_->portalSideUltrasonicSensor->setValue(0.2);
                QTimer::singleShot(1000, [=]() {
                    hwM_->portalSideUltrasonicSensor->setValue(0.3);
                    interpolateSensorValue(hwM_->portalPositionSensor, wheelRearCenter.x(), portalAtCentreOfSecondWheelPtr);
                });
            });
        }

        if (*portalAtCentreOfSecondWheelPtr) {
            *portalAtCentreOfSecondWheelPtr = false;

            activateWheelWashBrushesAndOpenValve();
            QTimer::singleShot(7500, [=]() {
                deactivateWheelWashBrushesAndCloseValve();
                interpolateSensorValue(hwM_->portalPositionSensor, posStart.x(), phaseEventLoopEnd);
                hwM_->portalSideUltrasonicSensor->setValue(0.2);
            });
        }

        if (*phaseEventLoopEnd) {
            portalLoop->stop();

            hwM_->portalSideUltrasonicSensor->setValue(1.0);
        }
    });
    /* the "potential" mem leak warning here is stupid cuz the ptr's seem to be garbage collected in some way cuz by explicitly freeing them
     * in the "if (*phaseEventLoopEnd)" condition which is called once upon a phase finishing, we get a double free exception */
    portalLoop->start();
}

void SimulationManager::activateWheelWashBrushesAndOpenValve() {
    // portal reached the centre of the front wheel so we "activate" our brushes by interpolating desired pressure vals at 200x
    // portal reached the centre of the front wheel so we "activate" our brushes by interpolating desired rpm vals at 1000x
    // portal reached the centre of the front wheel so we open the valve of the tube leading to the brushes for washing the wheels by interpolating
    // the desired percentage of opening at 800x

    // clang-format off
    interpolateSensorValues(
        {
            {hwM_->leftWheelBrushPressureSensor, hwM_->rightWheelBrushPressureSensor},
            {hwM_->leftWheelBrushRPMSensor, hwM_->rightWheelBrushRPMSensor},
            {hwM_->portalWheelWashTubeValveSensor}
        },
        {25.0, 120.0, 100.0},
        nullptr,
        {200.0, 1000.0, 800.0}
    );
    // clang-format on
}

void SimulationManager::deactivateWheelWashBrushesAndCloseValve() {
    // first wheel wash has finished so we "reset" our brushes by interpolating desired pressure vals at 200x
    // first wheel wash has finished so we "reset" our brushes by interpolating desired rpm vals at 1000x
    // first wheel wash has finished so we close the valve of the tube leading to the brushes for washing the wheels by interpolating the desired
    // percentage of opening at 800x

    // clang-format off
    interpolateSensorValues(
        {
            {hwM_->leftWheelBrushPressureSensor, hwM_->rightWheelBrushPressureSensor},
            {hwM_->leftWheelBrushRPMSensor, hwM_->rightWheelBrushRPMSensor},
            {hwM_->portalWheelWashTubeValveSensor}
        },
        {0.0, 0.0, 0.0},
        nullptr,
        {200.0, 1000.0, 800.0}
    );
    // clang-format on
}

void SimulationManager::portalBackToInitPosOnAllPhasesFinished() {
    if (hwM_->portalPositionSensor->readValue() != 1.0) interpolateSensorValue(hwM_->portalPositionSensor, 1.0, nullptr);
}

void SimulationManager::interpolateSensorValue(Sensor *sensor, double targetValue, bool *done, double speedFactor) {
    double startValue = sensor->readValue();
    double distance = std::abs(targetValue - startValue);
    double baseSpeed = 0.2;  // Sensorwerte pro Sekunde
    double speed = baseSpeed * speedFactor;
    double intervalSec = 16 / 1000.0;
    int interpSteps = std::max(1, static_cast<int>(distance / (speed * intervalSec)));
    int *currentStep = new int(0);
    double *currentSensorValue = new double(startValue);

    QTimer *interpTimer = createTimer(16);
    connect(interpTimer, &QTimer::timeout, this, [sensor, done, currentStep, currentSensorValue, targetValue, interpSteps, interpTimer]() mutable {
        if (*currentStep >= interpSteps) {
            *currentSensorValue = targetValue;
            sensor->setValue(*currentSensorValue);

            if (done != nullptr) *done = true;
            delete currentStep;
            delete currentSensorValue;
            interpTimer->stop();
            return;
        }
        double t = static_cast<double>(*currentStep) / interpSteps;
        double interpolatedValue = (*currentSensorValue) * (1 - t) + targetValue * t;

        sensor->setValue(interpolatedValue);
        (*currentStep)++;
    });
    interpTimer->start();
}

void SimulationManager::interpolateSensorValues(const QList<Sensor *> &sensors, double targetValue, bool *done, double speedFactor) {
    if (sensors.isEmpty()) {
        if (done) *done = true;
        return;
    }

    QVector<double> startValues;
    for (Sensor *sensor : sensors) {
        startValues.append(sensor->readValue());
    }

    double maxDistance = 0.0;
    for (double startValue : startValues) {
        maxDistance = std::max(maxDistance, std::abs(targetValue - startValue));
    }

    double baseSpeed = 0.2;
    double speed = baseSpeed * speedFactor;
    double intervalSec = 16 / 1000.0;
    int interpSteps = std::max(1, static_cast<int>(maxDistance / (speed * intervalSec)));
    int *currentStep = new int(0);

    QTimer *interpTimer = createTimer(16);
    connect(interpTimer, &QTimer::timeout, this, [=]() mutable {
        if (*currentStep >= interpSteps) {
            for (Sensor *sensor : sensors) sensor->setValue(targetValue);

            if (done) *done = true;
            delete currentStep;
            interpTimer->stop();
            return;
        }

        double t = static_cast<double>(*currentStep) / interpSteps;
        for (int i = 0; i < sensors.size(); ++i) {
            double interpolatedValue = startValues[i] * (1 - t) + targetValue * t;
            sensors[i]->setValue(interpolatedValue);
        }

        (*currentStep)++;
    });

    interpTimer->start();
}

void SimulationManager::interpolateSensorValues(const QList<QList<Sensor *>> &sensorGroups, const QList<double> &targetValues, bool *done,
                                                const QList<double> &speedFactors) {
    Q_ASSERT(sensorGroups.size() == targetValues.size());
    Q_ASSERT(sensorGroups.size() == speedFactors.size());

    QVector<QVector<double>> startValuesGroups;
    QVector<int> interpStepsGroups;
    double intervalSec = 16 / 1000.0;

    int totalGroups = sensorGroups.size();
    for (int i = 0; i < totalGroups; ++i) {
        const auto &group = sensorGroups[i];
        QVector<double> startValues;
        double maxDist = 0.0;
        for (Sensor *sensor : group) {
            double start = sensor->readValue();
            startValues.append(start);
            maxDist = std::max(maxDist, std::abs(targetValues[i] - start));
        }
        startValuesGroups.append(startValues);
        double speed = 0.2 * speedFactors[i];
        int steps = std::max(1, static_cast<int>(maxDist / (speed * intervalSec)));
        interpStepsGroups.append(steps);
    }

    int maxSteps = *std::max_element(interpStepsGroups.begin(), interpStepsGroups.end());
    int *currentStep = new int(0);
    QTimer *interpTimer = createTimer(16);

    connect(interpTimer, &QTimer::timeout, this, [=]() mutable {
        if (*currentStep >= maxSteps) {
            for (int i = 0; i < totalGroups; ++i) {
                for (Sensor *sensor : sensorGroups[i]) {
                    sensor->setValue(targetValues[i]);
                }
            }
            if (done) *done = true;
            delete currentStep;
            interpTimer->stop();
            return;
        }

        for (int i = 0; i < totalGroups; ++i) {
            double t = std::min(1.0, static_cast<double>(*currentStep) / interpStepsGroups[i]);
            for (int j = 0; j < sensorGroups[i].size(); ++j) {
                double val = startValuesGroups[i][j] * (1 - t) + targetValues[i] * t;
                sensorGroups[i][j]->setValue(val);
            }
        }

        (*currentStep)++;
    });

    interpTimer->start();
}
