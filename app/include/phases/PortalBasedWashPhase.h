#pragma once

#include "Washphase.h"

class PortalBasedWashPhase : public Washphase {
    Q_OBJECT

public:
    explicit PortalBasedWashPhase(HardwareManager *hwM_, QObject *parent = nullptr);
    void start() override;
    void stop() override;

protected:
    bool isBrushlessPhase_ = true;
    bool isDryingPhase_ = false;

    virtual void initializeHardware() = 0;
    virtual void shutdownHardware() = 0;

private slots:
    void checkForPortalStartPosition();
    void checkForStartOfVehicle();
    void checkForEndOfVehicle();
    void checkForPortalPosition();
    void updateBrushes();
    void checkIfBrushesRdy();
    void updateDryer();
    void checkIfDryerRdy();
    void checkDryerPosition();

private:
    // portal movement timer
    QTimer *portalStartPositionTimer_;
    QTimer *startOfVehicleTimer_;
    QTimer *endOfVehicleTimer_;
    QTimer *portalBackToStartPositionTimer_;
    // brushes timer
    QTimer *updateBrushesTimer_;
    QTimer *waitForBrushesToBeRdy_;
    // dryer timer
    QTimer *updateDryerTimer_;
    QTimer *waitForDryerToBeRdy_;
    QTimer *moveDryerDownTimer_;

    bool isFirstStartOfVehicleDetection_ = true;
    bool isFirstEndOfVehicleDetection_ = true;
    bool isDryingBackwardPhase_ = false;
    void adjustActuatorIfSensorDeviates(Sensor *s, float targetSensorVal, float tolerance, Actuator *a, float adjustment);

    static constexpr float TARGET_BRUSH_RPM = 120.0f;                  // 120 RPM
    static constexpr float TOLERANCE_RPM_MOTOR = 0.1f;                 // 10% (multiplicative)
    static constexpr float ADJUSTMENT_STEP_RPM_MOTOR = 5.0f;           // 5% (scale 0-100%)
    static constexpr float TARGET_BRUSH_PRESSURE = 25.0f;              // 25 Newton
    static constexpr float TOLERANCE_PRESSURE_POS_MOTOR = 0.05f;       // 5% (multiplicative)
    static constexpr float ADJUSTMENT_STEP_PRESSURE_POS_MOTOR = 2.0f;  // 2% (scale 0-100%)
    static constexpr float TARGET_DRYER_AIRFLOW = 50.0f;               // 50 m³/h
    static constexpr float TOLERANCE_DRYER_AIRFLOW = 0.1f;             // 10% (multiplicative)
    static constexpr float ADJUSTMENT_STEP_DRYER_AIRFLOW = 5.0f;       // 5% (scale 0-100%)
};
