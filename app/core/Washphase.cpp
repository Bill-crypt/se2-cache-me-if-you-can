#include "Washphase.h"

#include <QDebug>

Washphase::Washphase(HardwareManager *hwM_, QObject *parent) : QObject(parent), hwM_(hwM_) { wp = ((WashPlant *)parent); }

void Washphase::log(const QString &msg) {
    QString timestamp = QTime(0, 0).addMSecs(phaseTimer_.elapsed()).toString("hh:mm:ss");
    qDebug() << "(" + timestamp + ") " + msg;
}

const QString &Washphase::getName() const { return name; }
