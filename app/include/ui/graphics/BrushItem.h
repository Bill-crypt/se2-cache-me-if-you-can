#pragma once

#include <QBrush>
#include <QGraphicsItem>
#include <QPainter>
#include <QRectF>

#include "Sensor.h"
#include "PortalItem.h"

class BrushItem : public QGraphicsItem {
public:
    BrushItem(PortalItem *parent, Sensor *ySensor);

    QRectF boundingRect() const override;
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) override;

    void toggleActive();
    bool getActive();
    void setActive(bool newActive);

private:
    PortalItem *parent;
    Sensor *ySensor;

    qreal diameter;
    qreal handleHeight;
    qreal brushWidth;
    int numBristles;

    bool active = false;
    int brushAngle;
};
