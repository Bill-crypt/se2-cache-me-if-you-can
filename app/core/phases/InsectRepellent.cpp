#include "InsectRepellent.h"

InsectRepellent::InsectRepellent(HardwareManager *hwM_, QObject *parent) : PortalBasedWashPhase(hwM_, parent) {
    name = "InsectRepellent";
    type = WashphaseType::INSECT_REPELLENT;
}

void InsectRepellent::initializeHardware() {
    // The pump pressures value should be held by some kind of controller even if more valves are opened
    hwM_->insectRepellentTankValve->setValue(100.0);  // fully open
    log("Insect repellent tank valve fully opened.");

    hwM_->portalTubeValve->setValue(100.0);  // fully open
    log("Portal tube valve fully opened.");

    hwM_->mainPump->setValue(2.0);  // 2 bar pressure
    log("Main pump pressure set to 2 bar.");
}

void InsectRepellent::shutdownHardware() {
    // process has basically finished, only clean up left -> close all valves and stop pump and portal mover motor
    hwM_->portalMoverMotor->setValue(0.0);
    hwM_->insectRepellentTankValve->setValue(0.0);
    hwM_->mainPump->setValue(0.0);
    hwM_->portalTubeValve->setValue(0.0);

    log("All valves closed and main pump / portal moving motor stopped.");
}
