#pragma once

#include <Sensor.h>

#include <QGraphicsItem>
#include <QGraphicsView>

class PortalItem : public QGraphicsItem {
public:
    PortalItem(QGraphicsView* parent, Sensor* portalPositionSensor, int w, int h, int space);
    ~PortalItem();

    QRectF boundingRect() const override;
    void paint(QPainter* painter, const QStyleOptionGraphicsItem*, QWidget*) override;

private:
    QGraphicsView* parent;
    Sensor* portalPositionSensor;
    void updatePosition();

    int width;
    int height;
    int space;

    int x, y;
};
