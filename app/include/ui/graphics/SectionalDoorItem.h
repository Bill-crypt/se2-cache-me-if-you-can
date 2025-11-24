#pragma once

#include <QBrush>
#include <QGraphicsItem>
#include <QPainterPath>
#include <QPen>
#include <QTimer>
#include <vector>

#include "qpainter.h"

class SectionalDoorSegmentItem : public QGraphicsRectItem {
public:
    SectionalDoorSegmentItem(qreal width, qreal height, qreal ypos, QGraphicsItem* parent = nullptr) : QGraphicsRectItem(parent) {
        setRect(0, 0, width, height);
        setPos(0, ypos);
        setTransformOriginPoint(width / 2, 0);

        setPen(Qt::NoPen);

        QImage textureImage(":/assets/white-texture.jpg");
        QBrush textureBrush(textureImage);
        setBrush(textureBrush);
    }

protected:
    void paint(QPainter* painter, const QStyleOptionGraphicsItem* option, QWidget* widget) override {
        QGraphicsRectItem::paint(painter, option, widget);

        QPen bottomLinePen(Qt::black);
        bottomLinePen.setWidth(2);
        painter->setPen(bottomLinePen);
        painter->drawLine(0, boundingRect().bottom(), boundingRect().width(), boundingRect().bottom());
    }
};

class SectionalDoorItem : public QObject, public QGraphicsItem {
    Q_OBJECT
    Q_INTERFACES(QGraphicsItem)
public:
    enum Position { LEFT, RIGHT };

    SectionalDoorItem(int segmentWidth, int height, Position position, QGraphicsItem* parent = nullptr);

    QRectF boundingRect() const override;

    void paint(QPainter*, const QStyleOptionGraphicsItem*, QWidget*) override;

    void open();

    void close();

    bool isOpen();

private:
    void advanceAnimation();
    void updatePositions();

    bool m_opening;
    int segmentCount = 12;
    std::vector<SectionalDoorSegmentItem*> m_segments;
    std::vector<QPainterPath> m_segmentsPaths;
    QTimer m_timer;
    qreal m_progress;
    int m_segmentWidth;
    qreal m_segmentHeight;
    int m_height;
    QPainterPath m_path;
};
