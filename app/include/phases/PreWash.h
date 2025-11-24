#pragma once

#include <QObject>
#include <QTimer>

#include "PortalBasedWashPhase.h"

class PreWash : public PortalBasedWashPhase {
    Q_OBJECT

public:
    explicit PreWash(HardwareManager *hwM_, QObject *parent = nullptr);

private:
    void initializeHardware() override;
    void shutdownHardware() override;
};
