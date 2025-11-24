#pragma once

#include <QObject>
#include <QTimer>

#include "PortalBasedWashPhase.h"

class InsectRepellent : public PortalBasedWashPhase {
    Q_OBJECT

public:
    explicit InsectRepellent(HardwareManager *hwM_, QObject *parent = nullptr);

private:
    void initializeHardware() override;
    void shutdownHardware() override;
};
