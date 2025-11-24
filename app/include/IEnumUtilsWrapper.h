#pragma once

#include "EnumUtils.h"
#include <QString>
#include <map>

class IEnumUtilsWrapper {
public:
    virtual ~IEnumUtilsWrapper() = default;
    virtual WashphaseType toWashphaseType(const QString& str) = 0;
    virtual QString toString(WashphaseType type) = 0;
    virtual SensorType toSensorType(const QString& str) = 0;
    virtual QString toString(SensorType type) = 0;
    virtual ActuatorType toActuatorType(const QString& str) = 0;
    virtual QString toString(ActuatorType type) = 0;
};

// productive implementation, simply delegates to the namespace
class EnumUtilsWrapper : public IEnumUtilsWrapper {
public:
    WashphaseType toWashphaseType(const QString& str) override {
        return EnumUtils::toWashphaseType(str);
    }

    QString toString(WashphaseType type) override {
        return QString::fromUtf8(EnumUtils::toString(type));
    }

    SensorType toSensorType(const QString& str) override {
        return EnumUtils::toSensorType(str);
    }

    QString toString(SensorType type) override {
        return QString::fromUtf8(EnumUtils::toString(type));
    }

    ActuatorType toActuatorType(const QString& str) override {
        return EnumUtils::toActuatorType(str);
    }

    QString toString(ActuatorType type) override {
        return QString::fromUtf8(EnumUtils::toString(type));
    }
};

// moc for tests
class MockEnumUtilsWrapper : public IEnumUtilsWrapper {
private:
    std::map<QString, WashphaseType> stringToWashphase_;
    std::map<WashphaseType, QString> washphaseToString_;
    std::map<QString, SensorType> stringToSensor_;
    std::map<SensorType, QString> sensorToString_;
    std::map<QString, ActuatorType> stringToActuator_;
    std::map<ActuatorType, QString> actuatorToString_;

public:
    MockEnumUtilsWrapper() {
        // standard mappings for tests
        setupDefaultMappings();
    }

    WashphaseType toWashphaseType(const QString& str) override {
        auto it = stringToWashphase_.find(str);
        return (it != stringToWashphase_.end()) ? it->second : WashphaseType::NONE;
    }

    QString toString(WashphaseType type) override {
        auto it = washphaseToString_.find(type);
        return (it != washphaseToString_.end()) ? it->second : "UNKNOWN";
    }

    SensorType toSensorType(const QString& str) override {
        auto it = stringToSensor_.find(str);
        return (it != stringToSensor_.end()) ? it->second : SensorType::UNKNOWN;
    }

    QString toString(SensorType type) override {
        auto it = sensorToString_.find(type);
        return (it != sensorToString_.end()) ? it->second : "UNKNOWN_SENSOR";
    }

    ActuatorType toActuatorType(const QString& str) override {
        auto it = stringToActuator_.find(str);
        return (it != stringToActuator_.end()) ? it->second : ActuatorType::UNKNOWN;
    }

    QString toString(ActuatorType type) override {
        auto it = actuatorToString_.find(type);
        return (it != actuatorToString_.end()) ? it->second : "UNKNOWN_ACTUATOR";
    }

    // test helper methods
    void addWashphaseMapping(const QString& str, WashphaseType type) {
        stringToWashphase_[str] = type;
        washphaseToString_[type] = str;
    }

private:
    void setupDefaultMappings() {
        // engl.
        addWashphaseMapping("ActiveFoam", WashphaseType::ACTIVE_FOAM);
        addWashphaseMapping("Drying", WashphaseType::DRYING);
        addWashphaseMapping("FoamWax", WashphaseType::FOAM_WAX);
        addWashphaseMapping("InsectRepellent", WashphaseType::INSECT_REPELLENT);
        addWashphaseMapping("MainWash", WashphaseType::MAIN_WASH);
        addWashphaseMapping("Polish", WashphaseType::POLISH);
        addWashphaseMapping("PreWash", WashphaseType::PRE_WASH);
        addWashphaseMapping("Rinse", WashphaseType::RINSE);
        addWashphaseMapping("UnderbodyWash", WashphaseType::UNDERBODY_WASH);
        addWashphaseMapping("WheelWash", WashphaseType::WHEEL_WASH);
        // ger.
        addWashphaseMapping("Aktivschaum", WashphaseType::ACTIVE_FOAM);
        addWashphaseMapping("Trocknen", WashphaseType::DRYING);
        addWashphaseMapping("Schaumwachs", WashphaseType::FOAM_WAX);
        addWashphaseMapping("Insektenlöser", WashphaseType::INSECT_REPELLENT);
        addWashphaseMapping("Hauptwäsche", WashphaseType::MAIN_WASH);
        addWashphaseMapping("Polieren", WashphaseType::POLISH);
        addWashphaseMapping("Vorwäsche", WashphaseType::PRE_WASH);
        addWashphaseMapping("Klarspülen", WashphaseType::RINSE);
        addWashphaseMapping("Unterbodenwäsche", WashphaseType::UNDERBODY_WASH);
        addWashphaseMapping("Radreinigung", WashphaseType::WHEEL_WASH);
        // enums
        addWashphaseMapping("ACTIVE_FOAM", WashphaseType::ACTIVE_FOAM);
        addWashphaseMapping("DRYING", WashphaseType::DRYING);
        addWashphaseMapping("FOAM_WAX", WashphaseType::FOAM_WAX);
        addWashphaseMapping("INSECT_REPELLENT", WashphaseType::INSECT_REPELLENT);
        addWashphaseMapping("MAIN_WASH", WashphaseType::MAIN_WASH);
        addWashphaseMapping("POLISH", WashphaseType::POLISH);
        addWashphaseMapping("PRE_WASH", WashphaseType::PRE_WASH);
        addWashphaseMapping("RINSE", WashphaseType::RINSE);
        addWashphaseMapping("UNDERBODY_WASH", WashphaseType::UNDERBODY_WASH);
        addWashphaseMapping("WHEEL_WASH", WashphaseType::WHEEL_WASH);

        stringToSensor_["TEMPERATURE"] = SensorType::TEMPERATURE;
        sensorToString_[SensorType::TEMPERATURE] = "TEMPERATURE";
        // other sensors ...

        stringToActuator_["NOZZLE"] = ActuatorType::NOZZLE;
        actuatorToString_[ActuatorType::NOZZLE] = "NOZZLE";
        // other sensors ...
    }
};
