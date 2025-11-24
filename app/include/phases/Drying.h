#pragma once

#include <QObject>
#include <QTimer>

#include "PortalBasedWashPhase.h"

class Drying : public PortalBasedWashPhase {
    Q_OBJECT

public:
    explicit Drying(HardwareManager *hwM_, QObject *parent = nullptr);

private:
    void initializeHardware() override;
    void shutdownHardware() override;
};
