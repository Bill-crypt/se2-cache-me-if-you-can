#pragma once

#include <QGraphicsItemGroup>
#include <QGraphicsScene>
#include <QGraphicsView>
#include <QTimer>

#include "SectionalDoorItem.h"

class WashPlantItem : public QGraphicsItem {
    // Q_OBJECT
public:
    WashPlantItem(QGraphicsView* parent, int length, int height);
    ~WashPlantItem();

    QRectF boundingRect() const override;
    void paint(QPainter* painter, const QStyleOptionGraphicsItem*, QWidget*) override;

    void open();
    void close();
    bool isOpen();

    QGraphicsRectItem* glassTexture;
    QGraphicsRectItem* glassOverlay;
    SectionalDoorItem* doorLeft;
    SectionalDoorItem* doorRight;

private:
    QGraphicsView* parent;

    QGraphicsRectItem* backWall;
    QGraphicsRectItem* frameLeft;
    QGraphicsRectItem* frameTop;
    QGraphicsRectItem* frameRight;
    QGraphicsPolygonItem* roofItem;

    // Billboard
    QGraphicsLineItem* leftStrut;
    QGraphicsLineItem* rightStrut;
    QGraphicsRectItem* billboard;

    QVector<QGraphicsTextItem*> textItems;
    QGraphicsRectItem* ledFrame;

    QTimer* colorTimer;
    float colorPhase = 0.0f;
    int colorIndex = 0;

    QVector<QColor> colorCycle;

    void updateColors();
    QColor interpolateColor(const QColor& c1, const QColor& c2, float t);
};
