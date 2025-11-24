#include "BrushItem.h"

#include <QPainterPath>

BrushItem::BrushItem(PortalItem *parent, Sensor *ySensor)
    : parent(parent), ySensor(ySensor), diameter(25.0), brushWidth(12.0), numBristles(20) {  // setFlags(ItemIsMovable | ItemIsSelectable);
}

QRectF BrushItem::boundingRect() const {
    qreal overallRadius = diameter / 2 + brushWidth;
    qreal width = overallRadius * 2;
    qreal height = overallRadius * 2;
    return QRectF(-width / 2, -height / 2, width, height);
}

void BrushItem::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) {
    Q_UNUSED(option);
    Q_UNUSED(widget);

    int safetyMargin = 10;

    setPos(parent->pos().x() + parent->boundingRect().width() / 2, parent->pos().y() + diameter + safetyMargin);

    painter->setRenderHint(QPainter::Antialiasing);

    painter->setPen(Qt::NoPen);
    painter->setBrush(Qt::gray);

    painter->drawEllipse(transformOriginPoint(), diameter / 2, diameter / 2);
    painter->setPen(QPen(Qt::red, 4));

    qreal innerRadius = diameter / 2;
    qreal outerRadius = innerRadius + brushWidth;

    painter->setPen(Qt::NoPen);

    QRadialGradient gradient(transformOriginPoint(), outerRadius);
    gradient.setColorAt(0.0, Qt::gray);
    gradient.setColorAt(innerRadius / outerRadius, Qt::gray);
    gradient.setColorAt(1.0, Qt::blue);
    painter->setPen(QPen(QBrush(gradient), 4.0));

    qreal startAngle = 0 + brushAngle;
    qreal endAngle = 360 + brushAngle;
    qreal angleStep = (endAngle - startAngle) / numBristles;

    for (int i = 0; i < numBristles; ++i) {
        qreal currentAngle = startAngle + i * angleStep;
        qreal radianAngle = qDegreesToRadians(currentAngle);

        QPointF circleCenter(transformOriginPoint());

        // Borsten
        qreal sx = circleCenter.x();
        qreal sy = circleCenter.y();
        qreal ex = circleCenter.x() + outerRadius * std::cos(radianAngle);
        qreal ey = circleCenter.y() + outerRadius * std::sin(radianAngle);
        painter->drawLine(sx, sy, ex, ey);
    }
    if (active) brushAngle += 2;

    safetyMargin = 20;
    int yRange = parent->boundingRect().height() - 2 * safetyMargin;
    QPointF parentPos = parent->pos();
    qreal y = parentPos.y() + safetyMargin + (1.0 - ySensor->readValue()) * yRange;

    setPos(parentPos.x() + parent->boundingRect().width() / 2, y);

    painter->setPen(QPen(Qt::blue, 2));
    painter->setBrush(Qt::NoBrush);
    painter->drawRect(boundingRect());
}

void BrushItem::toggleActive() { active = !active; }

bool BrushItem::getActive() { return active; }

void BrushItem::setActive(bool newActive) { active = newActive; }
