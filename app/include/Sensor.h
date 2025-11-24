#pragma once

#include "Hardware.h"
#include "ErrorSeverity.h"
#include "SensorType.h"

class Sensor : public Hardware {
private:
    SensorType type;
    double minThreshold;
    double maxThreshold;
    ErrorSeverity errSeverity;

public:
    Sensor(int id, const std::string &name, SensorType type, double minThreshold, double maxThreshold, ErrorSeverity errSeverity = ErrorSeverity::LOW);
    ~Sensor() override = default;

    virtual bool isOutOfRange() const;

    double getMinThreshold() const;
    double getMaxThreshold() const;
    ErrorSeverity getErrSeverity() const;
    virtual SensorType getType() const;
};
