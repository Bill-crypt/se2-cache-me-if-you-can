#pragma once

#include <QObject>
#include <QTimer>

#include "PortalBasedWashPhase.h"

class Rinse : public PortalBasedWashPhase {
    Q_OBJECT

public:
    explicit Rinse(HardwareManager *hwM_, QObject *parent = nullptr);

private:
    void initializeHardware() override;
    void shutdownHardware() override;
};
