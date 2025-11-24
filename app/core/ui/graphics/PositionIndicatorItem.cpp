#include "PositionIndicatorItem.h"

#include <QPainter>
#include <QTransform>

#include "Colors.h"

PositionIndicatorItem::PositionIndicatorItem(QGraphicsView *parent, Sensor *lightbarrierFront, Sensor *lightbarrierBack, int x, int y)
    : parent(parent), lightbarrierFront(lightbarrierFront), lightbarrierBack(lightbarrierBack), x(x), y(y) {}

PositionIndicatorItem::~PositionIndicatorItem() {}

QRectF PositionIndicatorItem::boundingRect() const { return QRectF(0, 0, width, height); }

void drawDot(QPainter *p, QPoint pt, QColor c, int r = 5) {
    QRadialGradient gradient(pt, r * 1.5);
    gradient.setColorAt(0.0, c.lighter(150));
    gradient.setColorAt(0.6, c);
    gradient.setColorAt(1.0, Qt::transparent);
    p->setBrush(gradient);
    p->setPen(Qt::NoPen);
    p->drawEllipse(pt, r * 3, r * 3);
}

void drawChevron(QPainter *p, QPoint center, bool up) {
    int spacing = 30;
    int halfHeight = 15;
    int halfWidth = 24;

    int yOffsets[3] = {-spacing, 0, spacing};

    for (int i = 0; i < 3; ++i) {
        int currentYOffset = yOffsets[i];
        int chevronPeakOrValleyY = center.y() + currentYOffset + (up ? -halfHeight : halfHeight);

        QPoint p1, p2, p3;
        if (up) {
            p1 = QPoint(center.x() - halfWidth, chevronPeakOrValleyY + 2 * halfHeight);
            p2 = QPoint(center.x(), chevronPeakOrValleyY);
            p3 = QPoint(center.x() + halfWidth, chevronPeakOrValleyY + 2 * halfHeight);
        } else {
            p1 = QPoint(center.x() - halfWidth, chevronPeakOrValleyY - 2 * halfHeight);
            p2 = QPoint(center.x(), chevronPeakOrValleyY);
            p3 = QPoint(center.x() + halfWidth, chevronPeakOrValleyY - 2 * halfHeight);
        }

        QPoint midLeft = (p1 + p2) / 2;
        QPoint midRight = (p2 + p3) / 2;

        p->setPen(QPen(QColor(Color::Emerald), 1.5));
        p->drawLine(p1, p2);
        p->drawLine(p2, p3);
        for (QPoint pt : {p1, midLeft, p2, midRight, p3}) {
            drawDot(p, pt, QColor(Color::Emerald));
        }
    }
}

void drawStop(QPainter *p, QPoint center) {
    QPolygon octagon;
    for (int i = 0; i < 8; ++i) {
        double angle = M_PI / 8.0 + i * M_PI / 4.0;  // 22.5°
        int x = center.x() + 36 * std::cos(angle);
        int y = center.y() + 36 * std::sin(angle);
        octagon << QPoint(x, y);
    }
    p->setBrush(QColor(Color::Red));
    p->setPen(QPen(Qt::white, 2));
    p->drawPolygon(octagon);

    for (const QPoint &pt : std::as_const(octagon)) {
        drawDot(p, pt, QColor(Color::Red), 3);
    }
}

void PositionIndicatorItem::paint(QPainter *painter, const QStyleOptionGraphicsItem *, QWidget *) {
    painter->setPen(QPen(Qt::black));
    painter->setBrush(QColor(Color::Gray600));
    painter->drawRect(x, y, width, height);

    QPoint center(x + width / 2, y + height / 2);

    bool currentLightbarrierFrontState = (lightbarrierFront->readValue() == 0);
    bool currentLightbarrierBackState = (lightbarrierBack->readValue() == 0);

    int halfHeight = 6;
    int halfWidth = 12;

    bool front = (lightbarrierFront->readValue() == 0);
    bool back = (lightbarrierBack->readValue() == 0);

    // Zustandsübergänge
    if (back && front) {
        state = IndicatorState::Positioned;
    } else if (front && !back) {
        state = IndicatorState::MovingOut;
    } else if (!front && back) {
        state = IndicatorState::MovingIn;
    } else if (lastLightbarrierFrontState || lastLightbarrierBackState) {
        state = IndicatorState::Transition;
    } else {
        state = IndicatorState::Initial;
    }

    // state-machine
    switch (state) {
        case IndicatorState::Initial:
            // Nichts
            break;
        case IndicatorState::MovingOut:
            drawChevron(painter, center, false);
            break;
        case IndicatorState::MovingIn:
            drawChevron(painter, center, true);
            break;
        case IndicatorState::Positioned:
            drawStop(painter, center);
            break;
        case IndicatorState::Transition:
            painter->setPen(QPen(Qt::red, 2));
            painter->drawLine(center.x() - halfWidth, center.y() - halfHeight, center.x() + halfWidth, center.y() + halfHeight);
            painter->drawLine(center.x() - halfWidth, center.y() + halfHeight, center.x() + halfWidth, center.y() - halfHeight);
            break;
    }

    lastLightbarrierFrontState = currentLightbarrierFrontState;
    lastLightbarrierBackState = currentLightbarrierBackState;
}

void PositionIndicatorItem::updateFromSensor() { update(); }

bool PositionIndicatorItem::isPositioned() { return state == IndicatorState::Positioned; }
