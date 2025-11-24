#pragma once

#include "Washphase.h"

class WheelWash : public Washphase {
    Q_OBJECT

public:
    explicit WheelWash(HardwareManager *hwM_, QObject *parent = nullptr);
    void start() override;
    void stop() override;

protected:
    void initializeHardware();
    void shutdownHardware();

private slots:
    void checkForStartOfVehicle();
    void checkForEndOfVehicle();
    void checkForWheel();
    void checkForPortalPosition(double pos = 1.0, double tolerance = 0.1);
    void updateBrushes();
    void checkIfBrushesRdy();

private:
    QTimer *portalStartPositionTimer_ = nullptr;
    QTimer *startOfVehicleTimer_;
    QTimer *endOfVehicleTimer_;
    QTimer *portalBackToStartPositionTimer_;
    QTimer *updateBrushesTimer_;
    QTimer *waitForBrushesToBeRdy_;
    QTimer *wheelDetectionTimer_;
    QTimer *portalToFirstWheelPositionTimer_;
    QTimer *portalToSecondWheelPositionTimer_;
    bool isSecondWheelDetected_ = false;
    double oldSensorVal_ = 1.0;
    int gapCounter_ = 0;

    void adjustActuatorIfSensorDeviates(Sensor *s, float targetSensorVal, float tolerance, Actuator *a, float adjustment);

    static constexpr float TARGET_BRUSH_RPM = 120.0f;                  // 120 RPM
    static constexpr float TOLERANCE_RPM_MOTOR = 0.1f;                 // 10% (multiplicative)
    static constexpr float ADJUSTMENT_STEP_RPM_MOTOR = 5.0f;           // 5% (scale 0-100%)
    static constexpr float TARGET_BRUSH_PRESSURE = 25.0f;              // 25 Newton
    static constexpr float TOLERANCE_PRESSURE_POS_MOTOR = 0.05f;       // 5% (multiplicative)
    static constexpr float ADJUSTMENT_STEP_PRESSURE_POS_MOTOR = 2.0f;  // 2% (scale 0-100%)
    static constexpr int WASH_DURATION_MS = 7500;                      // 7,5 sec
};
