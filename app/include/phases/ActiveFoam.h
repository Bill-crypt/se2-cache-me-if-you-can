#pragma once

#include <QObject>
#include <QTimer>

#include "PortalBasedWashPhase.h"

class ActiveFoam : public PortalBasedWashPhase {
    Q_OBJECT

public:
    explicit ActiveFoam(HardwareManager *hwM_, QObject *parent = nullptr);

private:
    void initializeHardware() override;
    void shutdownHardware() override;
};
