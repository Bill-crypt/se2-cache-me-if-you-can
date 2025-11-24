#pragma once

#include <QList>
#include <QObject>
#include <QTimer>
#include <QVariantHash>

#include "HardwareManager.h"
#include "WashphaseType.h"

class SimulationManager : public QObject {
    Q_OBJECT

public:
    explicit SimulationManager(HardwareManager *hwM, QObject *parent = nullptr);
    ~SimulationManager();

    void startPhaseSimulation(const WashphaseType &washphaseType);
    void stopCurrentSimulation();

    void interpolateSensorValue(Sensor *sensor, double targetValue, bool *done, double speedFactor = 1.0);
    void interpolateSensorValues(const QList<Sensor *> &sensors, double targetValue, bool *done = nullptr, double speedFactor = 1.0);
    void interpolateSensorValues(const QList<QList<Sensor *>> &sensorGroups, const QList<double> &targetValues, bool *done = nullptr,
                                 const QList<double> &speedFactorGroup = {});
private slots:
    void updateUnderbodyRod1();
    void updateUnderbodyRod2();

    void portalBackToInitPosOnAllPhasesFinished();

private:
    HardwareManager *hwM_;
    WashphaseType currentWashphaseType_ = WashphaseType::NONE;
    QList<QTimer *> activeTimers_;
    QVariantHash simulationState_;  // basically just holds our simulation variables so we dont need to use static ones

    // phase-specific setup functions
    void setupUnderbodyWashSim();
    void setupWheelWashSim();
    void setupDryingSim();

    // helper to create and track timers
    QTimer *createTimer(int intervalMs = 100);

    void activateWheelWashBrushesAndOpenValve();
    void deactivateWheelWashBrushesAndCloseValve();

    void clearCurrentSimulation();
};
