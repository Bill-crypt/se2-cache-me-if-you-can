#include "FluidTankItem.h"

#include <QPainter>
#include <QTransform>

#include "Colors.h"

FluidTankItem::FluidTankItem(QGraphicsView *parent, Sensor *pressureSensor, int x, int y, std::string label, QColor color)
    : parent(parent), pressureSensor(pressureSensor), x(x), y(y), label(label), color(color) {}

FluidTankItem::~FluidTankItem() {}

QRectF FluidTankItem::boundingRect() const { return QRectF(x, y, width + 2 * frameWidth, height); }

void FluidTankItem::paint(QPainter *painter, const QStyleOptionGraphicsItem *, QWidget *) {
    // frame
    painter->setPen(QPen(Qt::black));
    painter->setBrush(QColor(Color::Gray500));
    painter->drawRect(x, y, frameWidth, height);
    painter->drawRect(x + frameWidth + width, y, frameWidth, height);
    painter->drawRect(x, y + height, width + 2 * frameWidth, frameWidth);

    if (pressureSensor) {
        double pressure = pressureSensor->readValue();
        pressure = std::clamp(pressure / pressureSensor->getMaxThreshold(), 0.0, 1.0);
        int fluidHeight = static_cast<int>(pressure * (height - 20));

        QRect fluidRect(x + frameWidth, y + height - fluidHeight, width, fluidHeight);

        painter->setBrush(color);
        painter->setPen(Qt::NoPen);
        painter->drawRect(fluidRect);

        QPainterPath fluidPath;
        int fluidTop = y + height - fluidHeight;
        fluidPath.moveTo(x + frameWidth, y + height);

        for (int i = 0; i <= width; i += 2) {
            double wave = std::sin((i + wavePhase) / 12.0) * 4.0;
            fluidPath.lineTo(x + frameWidth + i, fluidTop + wave);
        }
        fluidPath.lineTo(x + frameWidth + width, y + height);
        fluidPath.closeSubpath();

        painter->setBrush(color);
        painter->drawPath(fluidPath);

        // Text item mittig unter dem Rahmen
        QFont font = painter->font();
        font.setPointSize(12);
        painter->setFont(font);
        painter->setPen(color);

        QString text = QString::fromStdString(label);
        QFontMetrics fm(font);
        int textWidth = fm.horizontalAdvance(text);

        int textX = x + ((width + 2 * frameWidth) - textWidth) / 2;
        int textY = y + height + frameWidth + fm.height();

        painter->drawText(textX, textY, text);
    }
}

void FluidTankItem::advanceAnimation() {
    wavePhase += 0.7;
    update();
}
