#pragma once

#include <Sensor.h>

#include <QGraphicsItem>
#include <QGraphicsView>
#include <QPixmap>

class PositionIndicatorItem : public QGraphicsItem {
public:
    enum class IndicatorState { Initial, MovingOut, MovingIn, Positioned, Transition };

    PositionIndicatorItem(QGraphicsView*, Sensor*, Sensor*, int x, int y);
    ~PositionIndicatorItem();

    QRectF boundingRect() const override;
    void paint(QPainter* painter, const QStyleOptionGraphicsItem*, QWidget*) override;

    void updateFromSensor();

    bool isPositioned();

private:
    QGraphicsView* parent;
    Sensor* lightbarrierFront;
    Sensor* lightbarrierBack;

    int x, y;
    int width = 100;
    int height = 160;

    bool lastLightbarrierFrontState = false;
    bool lastLightbarrierBackState = false;

    IndicatorState state = IndicatorState::Initial;
};
