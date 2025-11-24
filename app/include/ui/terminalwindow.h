#pragma once
#include <QWidget>

#include "WashPlant.h"
#include "mainwindow.h"

class MainWindow;

namespace Ui {
class TerminalWindow;
}

class TerminalWindow : public QWidget {
    Q_OBJECT

public:
    explicit TerminalWindow(QWidget *parent = nullptr, WashPlant *wp = nullptr, MainWindow *mw = nullptr);
    ~TerminalWindow();

private slots:
    void on_insertCard_clicked();

    void on_emergencyStop_clicked();

private:
    Ui::TerminalWindow *ui = nullptr;
    MainWindow *mw = nullptr;

    WashPlant *wp = nullptr;

    QTimer *vehiclePositionLoop;
};
