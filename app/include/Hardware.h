#pragma once

#include <string>

class Hardware {
protected:
    int id;
    std::string name;
    double value;

public:
    Hardware(int id, const std::string& name, double val);
    virtual ~Hardware() = default;

    int getId() const;
    std::string getName() const;

    virtual double readValue() const;
    virtual void setValue(double val);
};
