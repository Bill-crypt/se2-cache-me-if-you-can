#pragma once

#include "Hardware.h"
#include "ActuatorType.h"

class Actuator : public Hardware {
private:
    ActuatorType type;

public:
    Actuator(int id, const std::string& name, ActuatorType type);
    ~Actuator() override = default;

    ActuatorType getType() const;
};
