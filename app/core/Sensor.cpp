#include "Sensor.h"

#include <QDebug>

Sensor::Sensor(int id, const std::string& name, SensorType type, double minThreshold, double maxThreshold, ErrorSeverity errSeverity)
    : Hardware(id, name, minThreshold), type(type), minThreshold(minThreshold), maxThreshold(maxThreshold), errSeverity(errSeverity) {}

bool Sensor::isOutOfRange() const { return value < minThreshold || value > maxThreshold; }

double Sensor::getMinThreshold() const { return minThreshold; }

double Sensor::getMaxThreshold() const { return maxThreshold; }

ErrorSeverity Sensor::getErrSeverity() const { return errSeverity; }

SensorType Sensor::getType() const { return type; }
