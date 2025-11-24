#pragma once

#include "Hardware.h"

class BaseHardwareItem {
public:
    BaseHardwareItem(Hardware* hw, std::string label, const char* colorHex) : hw(hw), label(label), colorHex(colorHex) {}

    Hardware* getHardware() { return hw; }

protected:
    Hardware* hw;
    std::string label;
    const char* colorHex;

    int itemSize = 20;
    int itemRadius = 5;
};
