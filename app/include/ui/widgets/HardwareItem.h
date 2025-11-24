#pragma once

#include <QWidget>

#include "Hardware.h"
#include "BaseHardwareItem.h"

class HardwareItem : public QWidget, public BaseHardwareItem {
    Q_OBJECT

public:
    HardwareItem(QWidget* parent, Hardware* hw, std::string label, const char* colorHex);
    QSize sizeHint() const override;

protected:
    void paintEvent(QPaintEvent* event) override;
};
