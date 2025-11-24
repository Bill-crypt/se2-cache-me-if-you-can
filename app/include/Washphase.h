#pragma once

#include <QElapsedTimer>
#include <QObject>
#include <QTime>
#include <QTimer>

#include "HardwareManager.h"
#include "WashPlant.h"
#include "WashphaseType.h"

class Washphase : public QObject {
    Q_OBJECT

protected:
    QString name;
    float duration;
    float progress;
    WashphaseType type;
    bool active = false;
    QElapsedTimer phaseTimer_;
    HardwareManager *hwM_;
    void log(const QString &msg);
    WashPlant *wp = nullptr;

    static constexpr int SENSOR_CHECK_INTERVAL_MS = 1;
    /* DEFAULT_TOLERANCE is necessary mostly cuz by polling a sensor value it will almost never be the exact one we are checking for.
     * This is cuz we are working with floats and doubles and at the fifth to sixth decimal place the polled value it extremely timing sensitive. */
    static constexpr double DEFAULT_TOLERANCE = 0.025;

public:
    explicit Washphase(HardwareManager *hwM_, QObject *parent = nullptr);
    virtual ~Washphase() = default;
    virtual void start() = 0;
    virtual void stop() = 0;
    const QString &getName() const;

signals:
    void phaseFinished(const WashphaseType &type);
};
