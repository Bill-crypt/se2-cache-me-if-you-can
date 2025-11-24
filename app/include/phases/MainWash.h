#pragma once

#include <QObject>
#include <QTimer>

#include "PortalBasedWashPhase.h"

class MainWash : public PortalBasedWashPhase {
    Q_OBJECT

public:
    explicit MainWash(HardwareManager *hwM_, QObject *parent = nullptr);

private:
    void initializeHardware() override;
    void shutdownHardware() override;
};
