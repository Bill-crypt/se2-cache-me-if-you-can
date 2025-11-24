#pragma once

#include <QObject>
#include <QTimer>

#include "PortalBasedWashPhase.h"

class Polish : public PortalBasedWashPhase {
    Q_OBJECT

public:
    explicit Polish(HardwareManager *hwM_, QObject *parent = nullptr);

private:
    void initializeHardware() override;
    void shutdownHardware() override;
};
