#include "Hardware.h"

Hardware::Hardware(int id, const std::string& name, double val) : id(id), name(name), value(val) {}

int Hardware::getId() const { return id; }

std::string Hardware::getName() const { return name; }

double Hardware::readValue() const { return value; }

void Hardware::setValue(double val) { value = val; }
