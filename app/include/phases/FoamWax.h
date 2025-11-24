#pragma once

#include <QObject>
#include <QTimer>

#include "PortalBasedWashPhase.h"

class FoamWax : public PortalBasedWashPhase {
    Q_OBJECT

public:
    explicit FoamWax(HardwareManager *hwM_, QObject *parent = nullptr);

private:
    void initializeHardware() override;
    void shutdownHardware() override;
};
