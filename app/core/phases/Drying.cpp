#include "Drying.h"

Drying::Drying(HardwareManager *hwM_, QObject *parent) : PortalBasedWashPhase(hwM_, parent) {
    name = "Drying";
    type = WashphaseType::DRYING;
    isDryingPhase_ = true;
}

void Drying::initializeHardware() {
    // nothing has to be done here, the dryer is already connected to power via the portal
}

void Drying::shutdownHardware() {
    // process has basically finished, only clean up left --> stop portal and dryer mover motors
    hwM_->portalMoverMotor->setValue(0.0);
    hwM_->dryerMoverMotor->setValue(0.0);
    log("Portal moving motor and dryer moving motor stopped.");
}
