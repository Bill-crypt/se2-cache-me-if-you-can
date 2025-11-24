#include "Actuator.h"

#include <QDebug>

Actuator::Actuator(int id, const std::string& name, ActuatorType type) : Hardware(id, name, 0.0f), type(type) {}

ActuatorType Actuator::getType() const { return type; }
