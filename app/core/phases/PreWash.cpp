#include "PreWash.h"

PreWash::PreWash(HardwareManager *hwM_, QObject *parent) : PortalBasedWashPhase(hwM_, parent) {
    name = "PreWash";
    type = WashphaseType::PRE_WASH;
    isBrushlessPhase_ = false;
}

void PreWash::initializeHardware() {
    // The pump pressures value should be held by some kind of controller even if more valves are opened
    // Set up water and soap mixture (90% water, 10% soap)
    hwM_->waterTankValve->setValue(90.0);  // 90% open
    log("Water tank valve opened to 90%.");

    hwM_->soapTankValve->setValue(10.0);  // 10% open
    log("Soap tank valve opened to 10%.");

    hwM_->portalTubeValve->setValue(100.0);  // Fully open
    log("Portal tube valve fully opened.");

    hwM_->mainPump->setValue(2.0);  // 2 bar pressure
    log("Main pump pressure set to 2 bar.");

    hwM_->brushMotorLeft->setValue(50.0);
    hwM_->brushMotorRight->setValue(50.0);
    hwM_->brushMotorTop->setValue(50.0);
    log("Set top/left/right brush RPM motor to 50%.");

    /* Top/Left/Right brush set to the furthest position from the vehicle right at the portal (0.0).
     * It will be moved towards the vehicle until a certain pressure value is reached by the updateBrushes func implemented in PortalBasedWashPhase.
     * Dev-NOTE: Do not arbitrarily change the Init value of one of the following parameters, as otherwise the adjustActuatorIfSensorDeviates func
     * in PortalBasedWashPhase will behave undesirably. */
    hwM_->brushLeft->setValue(0.0);
    hwM_->brushRight->setValue(0.0);
    hwM_->brushTop->setValue(0.0);
    log("Top/Left/Right brush set to initial position.");
}

void PreWash::shutdownHardware() {
    // process has basically finished, only clean up left -> close all valves and stop pump and portal mover motor
    hwM_->portalMoverMotor->setValue(0.0);
    hwM_->waterTankValve->setValue(0.0);
    hwM_->soapTankValve->setValue(0.0);
    hwM_->mainPump->setValue(0.0);
    hwM_->portalTubeValve->setValue(0.0);
    log("All valves closed and main pump / portal moving motor stopped.");

    hwM_->brushMotorLeft->setValue(0.0);
    hwM_->brushMotorRight->setValue(0.0);
    hwM_->brushMotorTop->setValue(0.0);
    hwM_->brushLeft->setValue(0.0);
    hwM_->brushRight->setValue(0.0);
    hwM_->brushTop->setValue(0.0);
    log("Stopped top/left/right brush motor and disabled them.");
}
