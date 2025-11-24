#pragma once

#include <QLabel>
#include <QString>
#include <QWidget>

class WashPhaseListItem : public QWidget {
    Q_OBJECT

public:
    WashPhaseListItem(const QString &text, QWidget *parent = nullptr);
    std::string getLabelText();

signals:
    void removeRequested(WashPhaseListItem *);

private:
    QLabel *label;
};
