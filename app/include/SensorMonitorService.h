#pragma once

#include <QObject>
#include <QTimer>
#include <QVector>

#include "Sensor.h"

class SensorMonitorService : public QObject {
    Q_OBJECT

private:
    QVector<Sensor*> sensors_;
    QTimer timer_;
    int intervalMs_;
    bool isActive_;

public:
    explicit SensorMonitorService(QObject* parent = nullptr);
    ~SensorMonitorService() = default;

    void addSensor(Sensor* sensor);
    void startMonitoring(int intervalMs = 1000);
    int getCurrMonitorInterval() const;
    bool isMonitoring() const { return isActive_; }
    void stopMonitoring();
    QVector<Sensor*> getRegisteredSensors() const { return sensors_; }

signals:
    void sensorOutOfRange(const Sensor *sensor, double value);

public slots:
    int getCurrMonitorIntervalSlot();

private slots:
    void checkSensors();
};
