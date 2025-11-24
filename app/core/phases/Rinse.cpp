#include "Rinse.h"

Rinse::Rinse(HardwareManager *hwM_, QObject *parent) : PortalBasedWashPhase(hwM_, parent) {
    name = "Rinse";
    type = WashphaseType::RINSE;
}

void Rinse::initializeHardware() {
    // The pump pressures value should be held by some kind of controller even if more valves are opened
    hwM_->waterTankValve->setValue(100.0);  // fully open
    log("Water tank valve fully opened.");

    hwM_->mainPump->setValue(2.0);  // 2 bar pressure
    log("Main pump pressure set to 2 bar.");

    hwM_->portalTubeValve->setValue(100.0);  // fully open the valve of the tube to the portal nozzles
    log("Portal tube valve fully opened.");
}

void Rinse::shutdownHardware() {
    // close all valves and stop pump as well as the motor
    hwM_->waterTankValve->setValue(0.0);
    hwM_->portalTubeValve->setValue(0.0);
    hwM_->mainPump->setValue(0.0);
    hwM_->portalMoverMotor->setValue(0.0);

    log("All valves closed and main pump / portal moving motor stopped.");
}
