#include "IndicatorItem.h"

#include <QPainter>
#include <QTransform>

IndicatorItem::IndicatorItem(QGraphicsView* parent, Hardware* hw, std::string label, int x, int y, const char* colorHex)
    : BaseHardwareItem(hw, label, colorHex), parent(parent), x(x), y(y) {
    setPos(x, y);
}

QRectF IndicatorItem::boundingRect() const { return QRectF(0, -itemSize, itemSize, itemSize); }

void IndicatorItem::paint(QPainter* painter, const QStyleOptionGraphicsItem*, QWidget*) {
    painter->setRenderHint(QPainter::Antialiasing);

    // body
    painter->setBrush(QColor(colorHex));
    painter->setPen(Qt::NoPen);
    QPainterPath path;
    path.addRoundedRect(0, -itemSize, itemSize, itemSize, itemRadius, itemRadius);
    painter->drawPath(path);

    // text
    painter->setPen(Qt::black);
    painter->setFont(QFont("Arial", 10, QFont::Bold));
    painter->drawText(path.boundingRect(), Qt::AlignCenter, QString::fromStdString(label));
}
