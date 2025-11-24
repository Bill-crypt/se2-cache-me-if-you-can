#pragma once

#include <QGraphicsItem>
#include <QGraphicsView>

#include "Hardware.h"
#include "BaseHardwareItem.h"

class IndicatorItem : public QGraphicsItem, public BaseHardwareItem {
public:
    IndicatorItem(QGraphicsView* parent, Hardware* hw, std::string label, int x, int y, const char* colorHex);

    QRectF boundingRect() const override;
    void paint(QPainter* painter, const QStyleOptionGraphicsItem*, QWidget*) override;

private:
    QGraphicsView* parent;

    int x, y;
};
