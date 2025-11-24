#pragma once

#include <Sensor.h>

#include <QGraphicsItem>
#include <QGraphicsView>
#include <QPixmap>

class FluidTankItem : public QGraphicsItem {
public:
    FluidTankItem(QGraphicsView* parent, Sensor* pressureSensor, int x, int y, std::string label, QColor color);
    ~FluidTankItem();

    QRectF boundingRect() const override;
    void paint(QPainter* painter, const QStyleOptionGraphicsItem*, QWidget*) override;

    void advanceAnimation();

private:
    QGraphicsView* parent;
    Sensor* pressureSensor;

    int x, y;
    std::string label;
    QColor color;
    int frameWidth = 15;
    int width = 140;
    int height = 160;

    float wavePhase = 0;
};
