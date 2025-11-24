#include "WashPhaseListItem.h"

#include <QHBoxLayout>
#include <QPushButton>

WashPhaseListItem::WashPhaseListItem(const QString &text, QWidget *parent) : QWidget(parent) {
    auto layout = new QHBoxLayout(this);
    layout->setContentsMargins(5, 2, 5, 2);

    auto handle = new QLabel("☰", this);  // Drag-Handle Symbol
    handle->setFixedWidth(20);

    label = new QLabel(text, this);

    auto removeBtn = new QPushButton("✕", this);
    removeBtn->setFixedSize(20, 20);

    layout->addWidget(handle);
    layout->addWidget(label);
    layout->addStretch();
    layout->addWidget(removeBtn);

    connect(removeBtn, &QPushButton::clicked, this, [=]() { emit removeRequested(this); });
}

std::string WashPhaseListItem::getLabelText() { return label->text().toStdString(); }
