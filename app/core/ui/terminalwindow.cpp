#include "terminalwindow.h"

#include <QScreen>

#include "ui_terminalwindow.h"

TerminalWindow::TerminalWindow(QWidget *parent, WashPlant *wp, MainWindow *mw) : QWidget(parent), ui(new Ui::TerminalWindow), mw(mw), wp(wp) {
    ui->setupUi(this);

    // setWindowFlag(Qt::FramelessWindowHint);
    setAttribute(Qt::WA_TranslucentBackground);
    ui->emergencyStop->setAutoFillBackground(false);
    ui->insertCard->setAutoFillBackground(false);

    QRect screenGeometry = QGuiApplication::primaryScreen()->geometry();
    move(screenGeometry.width() - width(), 0);

    // Eventloop to overwatch positioning in main
    vehiclePositionLoop = new QTimer(this);
    connect(vehiclePositionLoop, &QTimer::timeout, this, [=]() {
        if (mw) {
            if (!mw->isVehiclePositioned()) {
                ui->currentPhaseLabel->setText("Fahrzeug positionieren");
            } else {
                ui->currentPhaseLabel->setText("Karte einsetzen zum Start");
            }
        }
    });
    vehiclePositionLoop->start(16);
    // --- Connects

    connect(wp, &WashPlant::phaseStarted, this, [this](const WashphaseType &washphaseType) {
        if (vehiclePositionLoop->isActive()) vehiclePositionLoop->stop();
        ui->currentPhaseLabel->setText(EnumUtils::toString(washphaseType));

        switch (washphaseType) {
            case WashphaseType::PRE_WASH:
                ui->currentPhaseImage->setPixmap(QPixmap(":/assets/terminal_pre_wash.png"));
                break;
            case WashphaseType::ACTIVE_FOAM:
                ui->currentPhaseImage->setPixmap(QPixmap(":/assets/terminal_active_foam.png"));
                break;
            case WashphaseType::INSECT_REPELLENT:
                ui->currentPhaseImage->setPixmap(QPixmap(":/assets/terminal_insect_repellent.png"));
                break;
            case WashphaseType::MAIN_WASH:
                ui->currentPhaseImage->setPixmap(QPixmap(":/assets/terminal_main_wash.png"));
                break;
            case WashphaseType::UNDERBODY_WASH:
                ui->currentPhaseImage->setPixmap(QPixmap(":/assets/terminal_underbody.png"));
                break;
            case WashphaseType::POLISH:
                ui->currentPhaseImage->setPixmap(QPixmap(":/assets/termina_polish.png"));
                break;
            case WashphaseType::DRYING:
                ui->currentPhaseImage->setPixmap(QPixmap(":/assets/terminal_drying.png"));
                break;
            case WashphaseType::WHEEL_WASH:
                ui->currentPhaseImage->setPixmap(QPixmap(":/assets/terminal_wheelwash.png"));
                break;
            case WashphaseType::RINSE:
                ui->currentPhaseImage->setPixmap(QPixmap(":/assets/terminal_rinse.png"));
                break;
            case WashphaseType::FOAM_WAX:
                ui->currentPhaseImage->setPixmap(QPixmap(":/assets/terminal_foam_wax.png"));
                break;
            case WashphaseType::NONE:
                break;
        }
    });
}

TerminalWindow::~TerminalWindow() { delete ui; }

void TerminalWindow::on_insertCard_clicked() {
    ui->currentPhaseImage->clear();
    vehiclePositionLoop->start(16);

    if (!mw->isVehiclePositioned()) return;

    mw->setFreeze(true);
    mw->startWashing();
    vehiclePositionLoop->stop();
}

void TerminalWindow::on_emergencyStop_clicked() {
    wp->emergencyStopViaStopButton();
    mw->setFreeze(false);
    ui->currentPhaseImage->clear();
    mw->getWashPlantItem()->open();
}
