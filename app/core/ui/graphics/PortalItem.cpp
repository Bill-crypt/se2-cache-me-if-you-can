#include "PortalItem.h"

PortalItem::PortalItem(QGraphicsView *parent, Sensor *portalPositionSensor, int w, int h, int space)
    : parent(parent), portalPositionSensor(portalPositionSensor), width(w), height(h), space(space) {
    updatePosition();
}

PortalItem::~PortalItem() {}

QRectF PortalItem::boundingRect() const { return QRectF(0, 0, width, height); }

void PortalItem::updatePosition() {
    float sensorValue = portalPositionSensor->readValue();
    int mappedValue = static_cast<int>(sensorValue * space);
    int xpos = mappedValue - (space / 2);
    int centerX = (parent->width() - width) / 2;
    setPos(centerX + xpos, parent->height() - height);
}

void PortalItem::paint(QPainter *painter, const QStyleOptionGraphicsItem *, QWidget *) {
    updatePosition();

    QLinearGradient gradient(0, 0, width, height);
    gradient.setColorAt(0.0, QColor(160, 160, 160));
    gradient.setColorAt(0.25, QColor(200, 200, 200));
    gradient.setColorAt(0.5, QColor(240, 240, 240));
    gradient.setColorAt(0.75, QColor(200, 200, 200));
    gradient.setColorAt(1.0, QColor(160, 160, 160));
    painter->setBrush(gradient);
    painter->drawRect(0, 0, width, height);
}
