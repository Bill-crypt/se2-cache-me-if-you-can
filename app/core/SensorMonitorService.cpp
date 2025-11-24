#include "SensorMonitorService.h"

#include <QDebug>
#include <QString>

SensorMonitorService::SensorMonitorService(QObject* parent) : QObject(parent) {
    connect(&timer_, &QTimer::timeout, this, &SensorMonitorService::checkSensors);
}

void SensorMonitorService::addSensor(Sensor* sensor) { sensors_.append(sensor); }

void SensorMonitorService::startMonitoring(int intervalMs) {
    intervalMs_ = intervalMs;
    timer_.start(intervalMs);
    isActive_ = true;
}

int SensorMonitorService::getCurrMonitorInterval() const { return intervalMs_; }

int SensorMonitorService::getCurrMonitorIntervalSlot() { return intervalMs_; }

void SensorMonitorService::checkSensors() {
    for (Sensor* sensor : std::as_const(sensors_)) {
        if (sensor->isOutOfRange()) {
            qDebug() << "Sensor out of range:" << QString::fromStdString(sensor->getName()) << "Value:" << sensor->readValue();
            emit sensorOutOfRange(sensor, sensor->readValue());
        }
    }
}

void SensorMonitorService::stopMonitoring() {
    timer_.stop();
    isActive_ = false;
}
