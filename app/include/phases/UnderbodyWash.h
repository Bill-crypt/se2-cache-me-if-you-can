#pragma once

#include <QObject>
#include <QTimer>

#include "Washphase.h"

class UnderbodyWash : public Washphase {
    Q_OBJECT

public:
    explicit UnderbodyWash(HardwareManager *hwM_, QObject *parent = nullptr);
    void start() override;
    void stop() override;

private slots:
    void stopUnderbodyWash();
    void checkRod1Position();
    void checkRod2Position();

private:
    struct RodController {
        QTimer *sensorTimer;
        bool isClockwise;
        float currentTiltValue;

        RodController() : sensorTimer(nullptr), isClockwise(true), currentTiltValue(0.0f) {}
    };

    void initializeHardware(bool);
    void runPhase();
    void shutdownHardware();
    void setupRodController(RodController &rod, int rodNumber);
    void updateRodDirection(int rodNumber, RodController &rod);

    RodController rod1Controller_;
    RodController rod2Controller_;

    static constexpr float TILT_THRESHOLD = 45.0f;
    static constexpr int WASH_DURATION_MS = 10000;
};
