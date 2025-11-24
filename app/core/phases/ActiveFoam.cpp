#include "ActiveFoam.h"

ActiveFoam::ActiveFoam(HardwareManager *hwM_, QObject *parent) : PortalBasedWashPhase(hwM_, parent) {
    name = "ActiveFoam";
    type = WashphaseType::ACTIVE_FOAM;
}

void ActiveFoam::initializeHardware() {
    // The pump pressures value should be held by some kind of controller even if more valves are opened
    // Set up water and soap mixture (70% water, 30% soap)
    hwM_->waterTankValve->setValue(70.0);  // 70% open
    log("Water tank valve opened to 70%.");

    hwM_->soapTankValve->setValue(30.0);  // 30% open
    log("Soap tank valve opened to 30%.");

    hwM_->portalTubeValve->setValue(100.0);  // Fully open
    log("Portal tube valve fully opened.");

    hwM_->mainPump->setValue(2.0);  // 2 bar pressure
    log("Main pump pressure set to 2 bar.");
}

void ActiveFoam::shutdownHardware() {
    // process has basically finished, only clean up left -> close all valves and stop pump and portal mover motor
    hwM_->portalMoverMotor->setValue(0.0);
    hwM_->waterTankValve->setValue(0.0);
    hwM_->soapTankValve->setValue(0.0);
    hwM_->mainPump->setValue(0.0);
    hwM_->portalTubeValve->setValue(0.0);

    log("All valves closed and main pump / portal moving motor stopped.");
}
