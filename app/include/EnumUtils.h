#pragma once

#include <QString>

#include "ActuatorType.h"
#include "SensorType.h"
#include "WashphaseType.h"

namespace EnumUtils {

inline const char* toString(SensorType sT) {
    switch (sT) {
        case SensorType::LIGHTBARRIER:
            return "LIGHTBARRIER";
        case SensorType::SPEED:
            return "SPEED";
        case SensorType::TILT:
            return "TILT";
        case SensorType::RADAR:
            return "RADAR";
        case SensorType::TEMPERATURE:
            return "TEMPERATURE";
        case SensorType::AIRFLOW:
            return "AIRFLOW";
        case SensorType::PRESSURE:
            return "PRESSURE";
        case SensorType::POSITION:
            return "POSITION";
        case SensorType::RPM:
            return "RPM";
        case SensorType::ULTRASONIC:
            return "ULTRASONIC";
        default:
            return "UNKNOWN_SENSOR_TYPE";
    }
}

inline const char* toString(WashphaseType wpT) {
    switch (wpT) {
        case WashphaseType::PRE_WASH:
            return "Vorwäsche";
        case WashphaseType::INSECT_REPELLENT:
            return "Insektenlöser";
        case WashphaseType::ACTIVE_FOAM:
            return "Aktivschaum";
        case WashphaseType::MAIN_WASH:
            return "Hauptwäsche";
        case WashphaseType::WHEEL_WASH:
            return "Radreinigung";
        case WashphaseType::UNDERBODY_WASH:
            return "Unterbodenwäsche";
        case WashphaseType::RINSE:
            return "Klarspülen";
        case WashphaseType::FOAM_WAX:
            return "Schaumwachs";
        case WashphaseType::DRYING:
            return "Trocknen";
        case WashphaseType::POLISH:
            return "Polieren";
        default:
            return "---";
    }
}

inline const char* toString(ActuatorType aT) {
    switch (aT) {
        case ActuatorType::PUMP:
            return "PUMP";
        case ActuatorType::NOZZLE:
            return "NOZZLE";
        case ActuatorType::HEATER:
            return "HEATER";
        case ActuatorType::FAN:
            return "FAN";
        case ActuatorType::MOTOR:
            return "MOTOR";
        case ActuatorType::BRUSH:
            return "BRUSH";
        case ActuatorType::PORTAL:
            return "PORTAL";
        case ActuatorType::VALVE:
            return "VALVE";
        case ActuatorType::LIGHT:
            return "LIGHT";
        default:
            return "UNKNOWN_ACTUATOR_TYPE";
    }
}

inline SensorType toSensorType(const QString& str) {
    if (str == "TEMPERATURE") return SensorType::TEMPERATURE;
    if (str == "PRESSURE") return SensorType::PRESSURE;
    if (str == "TILT") return SensorType::TILT;
    if (str == "SPEED") return SensorType::SPEED;
    if (str == "LIGHTBARRIER") return SensorType::LIGHTBARRIER;
    if (str == "RADAR") return SensorType::RADAR;
    if (str == "AIRFLOW") return SensorType::AIRFLOW;
    if (str == "POSITION") return SensorType::POSITION;
    if (str == "RPM") return SensorType::RPM;
    return SensorType::UNKNOWN;
}

inline ActuatorType toActuatorType(const QString& str) {
    if (str == "PUMP") return ActuatorType::PUMP;
    if (str == "NOZZLE") return ActuatorType::NOZZLE;
    if (str == "HEATER") return ActuatorType::HEATER;
    if (str == "FAN") return ActuatorType::FAN;
    if (str == "MOTOR") return ActuatorType::MOTOR;
    if (str == "BRUSH") return ActuatorType::BRUSH;
    if (str == "PORTAL") return ActuatorType::PORTAL;
    return ActuatorType::UNKNOWN;
}

inline WashphaseType toWashphaseType(const QString& str) {
    if (str == "Vorwäsche") return WashphaseType::PRE_WASH;
    if (str == "Insektenlöser") return WashphaseType::INSECT_REPELLENT;
    if (str == "Aktivschaum") return WashphaseType::ACTIVE_FOAM;
    if (str == "Hauptwäsche") return WashphaseType::MAIN_WASH;
    if (str == "Radreinigung") return WashphaseType::WHEEL_WASH;
    if (str == "Unterbodenwäsche") return WashphaseType::UNDERBODY_WASH;
    if (str == "Klarspülen") return WashphaseType::RINSE;
    if (str == "Schaumwachs") return WashphaseType::FOAM_WAX;
    if (str == "Trocknen") return WashphaseType::DRYING;
    if (str == "Polieren") return WashphaseType::POLISH;
    return WashphaseType::NONE;
}

}  // namespace EnumUtils
