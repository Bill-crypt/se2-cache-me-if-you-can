#include "HardwareItem.h"

#include <QApplication>
#include <QPainter>
#include <QPainterPath>
#include <iomanip>
#include <sstream>

HardwareItem::HardwareItem(QWidget* parent, Hardware* hw, std::string label, const char* colorHex)
    : QWidget(parent), BaseHardwareItem(hw, label, colorHex) {
    setFixedSize(800, itemSize);
}

void HardwareItem::paintEvent(QPaintEvent* event) {
    Q_UNUSED(event);

    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);

    int gap = 10;

    // body
    painter.setBrush(QColor(colorHex));
    painter.setPen(Qt::NoPen);
    QPainterPath path;
    path.addRoundedRect(0, 0, itemSize, itemSize, itemRadius, itemRadius);
    painter.drawPath(path);

    // text
    painter.setPen(QApplication::palette().color(QPalette::WindowText));
    painter.setFont(QFont("Arial", 10, QFont::Bold));
    painter.drawText(0, 0, itemSize, itemSize, Qt::AlignCenter, QString::fromStdString(label));

    std::ostringstream oss;
    oss << hw->getName();
    oss << " [";
    oss << std::fixed << std::setprecision(1) << hw->readValue();
    oss << "]";

    painter.drawText(itemSize + gap, 2, width() - itemSize - gap, itemSize, Qt::AlignLeft, QString::fromStdString(oss.str()));
}

QSize HardwareItem::sizeHint() const { return QSize(250, itemSize); }
