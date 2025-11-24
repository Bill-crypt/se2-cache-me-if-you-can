#include "mainwindow.h"

#include <QButtonGroup>
#include <QFontDatabase>
#include <QGraphicsDropShadowEffect>
#include <QKeyEvent>
#include <QMessageBox>
#include <QString>
#include <QTimer>
#include <iomanip>

#include "EnumUtils.h"
#include "WashPlant.h"
#include "Colors.h"
#include "HardwareItem.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent), ui(new Ui::MainWindow) {
    // --- Initial UI Setup (without graphics) ---
    move(0, 0);
    ui->setupUi(this);
    ui->view->installEventFilter(this);
    ui->view->setFixedSize(width(), height());
    ui->view->move(0, 0);

    ui->selectedWashPhases->setAcceptDrops(true);
    ui->selectedWashPhases->setDropIndicatorShown(true);

    connect(ui->addInsectRepellent, &QPushButton::clicked, this, &MainWindow::on_addWashPhase_clicked);
    connect(ui->addPreWash, &QPushButton::clicked, this, &MainWindow::on_addWashPhase_clicked);
    connect(ui->addWheelWash, &QPushButton::clicked, this, &MainWindow::on_addWashPhase_clicked);
    connect(ui->addUnderbodyWash, &QPushButton::clicked, this, &MainWindow::on_addWashPhase_clicked);
    connect(ui->addActiveFoam, &QPushButton::clicked, this, &MainWindow::on_addWashPhase_clicked);
    connect(ui->addMainWash, &QPushButton::clicked, this, &MainWindow::on_addWashPhase_clicked);
    connect(ui->addRinse, &QPushButton::clicked, this, &MainWindow::on_addWashPhase_clicked);
    connect(ui->addFoamWax, &QPushButton::clicked, this, &MainWindow::on_addWashPhase_clicked);
    connect(ui->addPolish, &QPushButton::clicked, this, &MainWindow::on_addWashPhase_clicked);
    connect(ui->addDrying, &QPushButton::clicked, this, &MainWindow::on_addWashPhase_clicked);

    menuLeft = new SlideMenu(this, menuLeftWidth, SlideMenu::Position::LEFT);
    menuLeft->setContentLayout(ui->leftSidebar);

    menuRight = new SlideMenu(this, menuRightWidth, SlideMenu::Position::RIGHT);
    menuRight->setContentLayout(ui->rightSidebar);

    menuLeft->open();
    on_toggleLeftSidebar_clicked(true);
    menuRight->close();
    on_toggleRightSidebar_clicked(true);

    QButtonGroup* vehicleSelection = new QButtonGroup(this);
    vehicleSelection->setExclusive(true);
    vehicleSelection->addButton(ui->selectVehicleShort);
    vehicleSelection->addButton(ui->selectVehicleLong);
    vehicleSelection->addButton(ui->selectVehicleSUV);
    vehicleSelection->addButton(ui->selectVehicleVAN);

    // --- Event loop (handle UI updates, set Sensors) ---
    QTimer* eventLoop = new QTimer(this);
    connect(eventLoop, &QTimer::timeout, this, [=]() {
        // Vehicle related
        if (vehicle) {
            vehicle->update();
            vehicleItem->updateFromVehicle();

            QString s = QString("x: %1, y: %2").arg(std::round(vehicle->getX()), 0, 'f', 0).arg(std::round(vehicle->getY()), 0, 'f', 0);
            ui->vehiclePositionValue->setText(s);

            scene->update();
        }

        if (vehicleItem) {
            vehicleItem->collidesWithItem(lightbarrierBackItem) ? hwM->washPlantBackLightbarrier->setValue(1)
                                                                : hwM->washPlantBackLightbarrier->setValue(0);
            vehicleItem->collidesWithItem(lightbarrierFrontItem) ? hwM->washPlantFrontLightbarrier->setValue(1)
                                                                 : hwM->washPlantFrontLightbarrier->setValue(0);

            QRectF vehicleRect = vehicleItem->boundingRect().translated(vehicleItem->pos());
            QRectF backRect = lightbarrierBackItem->boundingRect().translated(lightbarrierBackItem->pos());
            QRectF frontRect = lightbarrierFrontItem->boundingRect().translated(lightbarrierFrontItem->pos());

            vehiclePositioned = (vehicleRect.left() > backRect.right()) && (vehicleRect.right() < frontRect.left());

            positionIndicatorItem->updateFromSensor();
        }

        waterTankLevelItem->advanceAnimation();
        soapTankLevelItem->advanceAnimation();
        insectRepellentTankLevelItem->advanceAnimation();
        waxTankLevelItem->advanceAnimation();
        polishTankLevelItem->advanceAnimation();

        if (currentPhase != WashphaseType::NONE) {
            // --- Update all hardware items ---
            for (HardwareItem* item : std::as_const(phaseHardwareItems)) item->update();
            for (HardwareItem* item : std::as_const(permaHardwareItems)) item->update();

            // Tanklevels

            // misc
            bool stateBrush =
                (currentPhase == WashphaseType::MAIN_WASH || currentPhase == WashphaseType::POLISH || currentPhase == WashphaseType::PRE_WASH) &&
                hwM->brushMotorTop->readValue() > 0;
            brushItem->setActive(stateBrush);
        }
    });
    eventLoop->start(16);

    wp = new WashPlant(this, hwM);
    hwM->setParent(wp);
    connect(wp, &WashPlant::phaseStarted, this, &MainWindow::onPhaseStarted);
    connect(wp, &WashPlant::phaseFinished, this, &MainWindow::onPhaseFinished);
    connect(wp, &WashPlant::allPhasesFinished, this, &MainWindow::onAllPhasesFinished);

    // --- Simulation connects to each start/end of a washphase ---
    simulationManager = new SimulationManager(hwM, this);
    connect(wp, &WashPlant::phaseStarted, [this](const WashphaseType& washphaseType) { simulationManager->startPhaseSimulation(washphaseType); });
    connect(wp, &WashPlant::phaseFinished, [this]() { simulationManager->stopCurrentSimulation(); });
    // connect(wp, &WashPlant::phaseStarted, this,
    //       [this](const WashphaseType& washphaseType) { simulationManager->startPhaseSimulation(washphaseType); });

    // connect(wp, &WashPlant::phaseFinished, this, [this]() { simulationManager->stopCurrentSimulation(); });
}

void MainWindow::closeEvent(QCloseEvent* event) {
    QMainWindow::closeEvent(event);
    if (tw) tw->close();
}

void MainWindow::showEvent(QShowEvent* event) {
    QMainWindow::showEvent(event);
    int topHeight = 300;

    scene = new QGraphicsScene(this);
    scene->setSceneRect(ui->view->rect());
    scene->setBackgroundBrush(QBrush(QColor::fromRgb(22, 22, 22)));
    ui->view->setScene(scene);

    QGraphicsRectItem* background = new QGraphicsRectItem(0, topHeight, ui->view->rect().width(), ui->view->rect().height() - topHeight);
    background->setBrush(QBrush(QPixmap(":/assets/background.png")));
    background->setZValue(-1);
    scene->addItem(background);

    washPlantItem = new WashPlantItem(ui->view, washPlantWidth, washPlantHeight);
    washPlantItem->glassTexture->setZValue(550);
    washPlantItem->glassOverlay->setZValue(551);
    scene->addItem(washPlantItem);
    scene->addItem(washPlantItem->glassTexture);
    scene->addItem(washPlantItem->glassOverlay);
    washPlantItem->open();

    portalItem = new PortalItem(ui->view, hwM->portalPositionSensor, portalWidth, portalHeight, portalArea);
    portalItem->setZValue(250);
    scene->addItem(portalItem);

    brushItem = new BrushItem(portalItem, hwM->portalTopUltrasonicSensor);
    brushItem->setZValue(510);
    scene->addItem(brushItem);

    // Tanks
    waterTankLevelItem = new FluidTankItem(ui->view, hwM->waterTankLevelSensor, 40, 70, "Wasser", QColor(Color::Cyan));
    soapTankLevelItem = new FluidTankItem(ui->view, hwM->soapTankLevelSensor, 240, 70, "Seife", QColor(Color::Blue));
    insectRepellentTankLevelItem = new FluidTankItem(ui->view, hwM->insectRepellentTankLevelSensor, 440, 70, "Insektl.", QColor(Color::Emerald));
    waxTankLevelItem = new FluidTankItem(ui->view, hwM->foamWaxTankLevelSensor, 640, 70, "Wachs", QColor(Color::Indigo));
    polishTankLevelItem = new FluidTankItem(ui->view, hwM->polishTankLevelSensor, 840, 70, "Politur", QColor(Color::Red));
    scene->addItem(waterTankLevelItem);
    scene->addItem(soapTankLevelItem);
    scene->addItem(insectRepellentTankLevelItem);
    scene->addItem(waxTankLevelItem);
    scene->addItem(polishTankLevelItem);

    // Positioning
    positionIndicatorItem = new PositionIndicatorItem(ui->view, hwM->washPlantBackLightbarrier, hwM->washPlantFrontLightbarrier, 1100, 70);
    scene->addItem(positionIndicatorItem);

    // Sensor visualization items
    int lightbarrierDistance = 8000;
    int viewCenter = ui->view->width() / 2;

    lightbarrierBackItem = addHardwareVisualization(hwM->washPlantBackLightbarrier, viewCenter - (lightbarrierDistance / 2) / sceneScaling,
                                                    ui->view->height(), Color::Fuchsia, false);
    lightbarrierFrontItem = addHardwareVisualization(hwM->washPlantFrontLightbarrier, viewCenter + (lightbarrierDistance / 2) / sceneScaling,
                                                     ui->view->height(), Color::Emerald, false);
    addHardwareVisualization(hwM->waterTankLevelSensor, 40, 100, Color::Cyan, false);
    addHardwareVisualization(hwM->soapTankLevelSensor, 240, 100, Color::Blue, false);
    addHardwareVisualization(hwM->insectRepellentTankLevelSensor, 440, 100, Color::Emerald, false);
    addHardwareVisualization(hwM->foamWaxTankLevelSensor, 640, 100, Color::Indigo, false);
    addHardwareVisualization(hwM->polishTankLevelSensor, 840, 100, Color::Red, false);

    QPointF scenePos = portalItem->mapToScene(portalItem->boundingRect().center());
    addHardwareVisualization(hwM->portalPositionSensor, -10, -10, Color::Red, false);
    addHardwareVisualization(hwM->portalTopUltrasonicSensor, -10, -10 + 10, Color::Red, false);
}

bool MainWindow::eventFilter(QObject* obj, QEvent* event) {
    if (event->type() == QEvent::KeyPress || event->type() == QEvent::KeyRelease) {
        auto* keyEvent = static_cast<QKeyEvent*>(event);

        switch (keyEvent->key()) {
            case Qt::Key_W:
            case Qt::Key_Up:

                // TODO: Missing boundary check
                if (vehicleItem) {
                    // QRectF vehicleRect = vehicleItem->boundingRect().translated(vehicleItem->pos());
                    // QRectF viewRect = ui->view->sceneRect();

                    // if (!viewRect.contains(vehicleRect.topRight())) break;
                }

                if (vehicle && !freezeInputs) vehicle->setAccelerating(event->type() == QEvent::KeyPress);

                break;
            case Qt::Key_S:
            case Qt::Key_Down:

                // TODO: Missing boundary check
                if (vehicleItem) {
                    // QRectF vehicleRect = vehicleItem->boundingRect().translated(vehicleItem->pos());
                    // QRectF viewRect = ui->view->sceneRect();

                    // if (!viewRect.contains(vehicleRect.topLeft())) break;
                }

                if (vehicle && !freezeInputs) vehicle->setBraking(event->type() == QEvent::KeyPress);

                break;
            default:
                break;
        }
    }
    return QMainWindow::eventFilter(obj, event);
}

void MainWindow::resizeEvent(QResizeEvent* event) {
    QMainWindow::resizeEvent(event);

    ui->view->setFixedSize(width(), height());

    if (menuLeft) menuLeft->setFixedHeight(height());
    if (menuRight) menuRight->setFixedHeight(height());

    (menuRight && menuRight->isShown) ? ui->toggleRightSidebar->move(width() - ui->toggleRightSidebar->width() - menuRightWidth, 0)
                                      : ui->toggleRightSidebar->move(width() - ui->toggleRightSidebar->width(), 0);

    if (scene) scene->setSceneRect(ui->view->rect());
}

void MainWindow::on_selectVehicleShort_clicked() { selectVehicle(":assets/a-class.png", 4419, 1796, 1440); }

void MainWindow::on_selectVehicleLong_clicked() { selectVehicle(":assets/s-class.png", 5283, 1954, 1503); }

void MainWindow::on_selectVehicleSUV_clicked() { selectVehicle(":assets/g-class.png", 4825, 1931, 1969); }

void MainWindow::on_selectVehicleVAN_clicked() { selectVehicle(":assets/sprinter.png", 6967, 2345, 2616); }

void MainWindow::on_toggleLeftSidebar_clicked(bool manual) {
    ui->toggleLeftSidebar->setText(menuLeft->isVisibleOnScreen() ? ">>" : "<<");
    ui->toggleLeftSidebar->move(menuLeft->isVisibleOnScreen() ? 0 : menuLeftWidth, 0);

    if (!manual) menuLeft->toggle();
}

void MainWindow::on_toggleRightSidebar_clicked(bool manual) {
    ui->toggleRightSidebar->setText(menuRight->isVisibleOnScreen() ? "<<" : ">>");
    ui->toggleRightSidebar->move(
        menuRight->isVisibleOnScreen() ? width() - ui->toggleRightSidebar->width() : width() - menuRightWidth - ui->toggleRightSidebar->width(), 0);

    if (!manual) menuRight->toggle();
}

void MainWindow::on_storeConfig_clicked() {
    if (ui->selectedWashPhases->count() == 0) {
        QMessageBox::warning(this, "Ungültige Waschkonfiguration", "Bitte eine Waschkonfiguration erstellen");
        return;
    }

    setFreeze(false);

    menuLeft->close();
    on_toggleLeftSidebar_clicked(true);
    menuRight->open();
    on_toggleRightSidebar_clicked(true);

    if (tw) delete tw;
    tw = new TerminalWindow(nullptr, wp, this);
    tw->show();
    tw->move(this->width(), 0);

    this->activateWindow();  // MainWindow wieder aktiv
    this->raise();
    this->ui->view->setFocus(Qt::OtherFocusReason);
}

void MainWindow::selectVehicle(const std::string asset, int l, int w, int h) {
    if (vehicleItem && freezeInputs) return;

    if (vehicleItem) {
        scene->removeItem(vehicleItem);
    }

    delete vehicle;

    l = (int)(l / sceneScaling);
    w = (int)(w / sceneScaling);
    h = (int)(h / sceneScaling);

    vehicle = new Vehicle(10, ui->view->height() - h, l, w, h);

    delete vehicleItem;
    vehicleItem = new VehicleItem(ui->view, vehicle, VehicleItem::Orientation::SIDE, asset);

    vehicleItem->setZValue(500);
    scene->addItem(vehicleItem);
}

template <typename T>
IndicatorItem* MainWindow::addHardwareVisualization(T* hw, int x, int y, const char* colorHex, bool forPhase) {
    static_assert(std::is_base_of<Hardware, T>::value, "T must derive from Hardware");

    auto* layout = qobject_cast<QVBoxLayout*>(std::is_same<T, Sensor>::value ? ui->sensorListLayout->layout() : ui->actuatorListLayout->layout());

    int& numberCounter = std::is_same<T, Sensor>::value ? sensorNumber : hardwareNumber;

    std::ostringstream oss;
    oss << std::setw(2) << std::setfill('0') << numberCounter;
    std::string number = oss.str();

    if (layout) {
        HardwareItem* hwItem = new HardwareItem(this, hw, number, colorHex);
        layout->insertWidget(layout->count() - 1, hwItem);
        (forPhase ? phaseHardwareItems : permaHardwareItems).push_back(hwItem);
    }

    IndicatorItem* indicatorItem = new IndicatorItem(ui->view, hw, number, x, y, colorHex);
    (forPhase ? phaseIndicatorItems : permaIndicatorItems).push_back(indicatorItem);
    indicatorItem->setZValue(1001);
    scene->addItem(indicatorItem);

    numberCounter++;
    return indicatorItem;
}

void MainWindow::on_toggleContour_clicked() {
    if (vehicleItem) {
        vehicleItem->toggleContour();
    }
}

MainWindow::~MainWindow() {
    delete vehicle;
    delete tw;
    delete ui;
}

void MainWindow::resetProgram() { ui->selectedWashPhases->clear(); }

void MainWindow::addWashPhaseToList(QString s) {
    auto item = new QListWidgetItem(ui->selectedWashPhases);
    auto widget = new WashPhaseListItem(s);

    connect(widget, &WashPhaseListItem::removeRequested, this, [=]() {
        int row = ui->selectedWashPhases->row(item);
        delete ui->selectedWashPhases->takeItem(row);
    });

    item->setSizeHint(widget->sizeHint());
    ui->selectedWashPhases->addItem(item);
    ui->selectedWashPhases->setItemWidget(item, widget);
}

void MainWindow::on_addWashPhase_clicked() {
    QPushButton* button = qobject_cast<QPushButton*>(sender());
    if (!button) return;

    QString labelText;
    if (ui->addInsectRepellent == button)
        labelText = EnumUtils::toString(WashphaseType::INSECT_REPELLENT);
    else if (ui->addPreWash == button)
        labelText = EnumUtils::toString(WashphaseType::PRE_WASH);
    else if (ui->addWheelWash == button)
        labelText = EnumUtils::toString(WashphaseType::WHEEL_WASH);
    else if (ui->addUnderbodyWash == button)
        labelText = EnumUtils::toString(WashphaseType::UNDERBODY_WASH);
    else if (ui->addActiveFoam == button)
        labelText = EnumUtils::toString(WashphaseType::ACTIVE_FOAM);
    else if (ui->addMainWash == button)
        labelText = EnumUtils::toString(WashphaseType::MAIN_WASH);
    else if (ui->addRinse == button)
        labelText = EnumUtils::toString(WashphaseType::RINSE);
    else if (ui->addFoamWax == button)
        labelText = EnumUtils::toString(WashphaseType::FOAM_WAX);
    else if (ui->addPolish == button)
        labelText = EnumUtils::toString(WashphaseType::POLISH);
    else if (ui->addDrying == button)
        labelText = EnumUtils::toString(WashphaseType::DRYING);

    addWashPhaseToList(labelText);
}

void MainWindow::on_programmBasic_clicked() {
    ui->selectedWashPhases->setUpdatesEnabled(false);
    resetProgram();
    // clang-format off
    QStringList phases = {
        QString::fromUtf8(EnumUtils::toString(WashphaseType::PRE_WASH)),
        QString::fromUtf8(EnumUtils::toString(WashphaseType::ACTIVE_FOAM)),
        QString::fromUtf8(EnumUtils::toString(WashphaseType::MAIN_WASH)),
        QString::fromUtf8(EnumUtils::toString(WashphaseType::WHEEL_WASH)),
        QString::fromUtf8(EnumUtils::toString(WashphaseType::RINSE)),
        QString::fromUtf8(EnumUtils::toString(WashphaseType::DRYING))
    };
    // clang-format on

    for (const QString& phase : phases) addWashPhaseToList(phase);
    ui->selectedWashPhases->setUpdatesEnabled(true);
}

void MainWindow::on_programmPremium_clicked() {
    ui->selectedWashPhases->setUpdatesEnabled(false);
    resetProgram();
    // clang-format off
    QStringList phases = {
        QString::fromUtf8(EnumUtils::toString(WashphaseType::PRE_WASH)),
        QString::fromUtf8(EnumUtils::toString(WashphaseType::ACTIVE_FOAM)),
        QString::fromUtf8(EnumUtils::toString(WashphaseType::MAIN_WASH)),
        QString::fromUtf8(EnumUtils::toString(WashphaseType::WHEEL_WASH)),
        QString::fromUtf8(EnumUtils::toString(WashphaseType::UNDERBODY_WASH)),
        QString::fromUtf8(EnumUtils::toString(WashphaseType::RINSE)),
        QString::fromUtf8(EnumUtils::toString(WashphaseType::FOAM_WAX)),
        QString::fromUtf8(EnumUtils::toString(WashphaseType::RINSE)),
        QString::fromUtf8(EnumUtils::toString(WashphaseType::DRYING))
    };
    // clang-format on

    for (const QString& phase : phases) addWashPhaseToList(phase);
    ui->selectedWashPhases->setUpdatesEnabled(true);
}

void MainWindow::on_programmFull_clicked() {
    ui->selectedWashPhases->setUpdatesEnabled(false);
    resetProgram();
    // clang-format off
    QStringList phases = {
        QString::fromUtf8(EnumUtils::toString(WashphaseType::PRE_WASH)),
        QString::fromUtf8(EnumUtils::toString(WashphaseType::INSECT_REPELLENT)),
        QString::fromUtf8(EnumUtils::toString(WashphaseType::ACTIVE_FOAM)),
        QString::fromUtf8(EnumUtils::toString(WashphaseType::MAIN_WASH)),
        QString::fromUtf8(EnumUtils::toString(WashphaseType::WHEEL_WASH)),
        QString::fromUtf8(EnumUtils::toString(WashphaseType::UNDERBODY_WASH)),
        QString::fromUtf8(EnumUtils::toString(WashphaseType::RINSE)),
        QString::fromUtf8(EnumUtils::toString(WashphaseType::FOAM_WAX)),
        QString::fromUtf8(EnumUtils::toString(WashphaseType::RINSE)),
        QString::fromUtf8(EnumUtils::toString(WashphaseType::DRYING)),
        QString::fromUtf8(EnumUtils::toString(WashphaseType::POLISH))
    };
    // clang-format on

    for (const QString& phase : phases) addWashPhaseToList(phase);
    ui->selectedWashPhases->setUpdatesEnabled(true);
}

void MainWindow::onPhaseStarted(const WashphaseType& washphaseType) {
    currentPhase = washphaseType;
    ui->currentPhaseValue->setText(EnumUtils::toString(washphaseType));
    ui->nextPhaseValue->setText(EnumUtils::toString(wp->getNextPhase()));

    switch (washphaseType) {
        case WashphaseType::PRE_WASH:
            addHardwareVisualization(hwM->leftBrushPressureSensor, -10, -10, Color::Red, true);
            addHardwareVisualization(hwM->rightBrushPressureSensor, -10, -10, Color::Red, true);
            addHardwareVisualization(hwM->topBrushPressureSensor, -10, -10, Color::Red, true);

            addHardwareVisualization(hwM->brushLeftRPMSensor, -10, -10, Color::Fuchsia, true);
            addHardwareVisualization(hwM->brushRightRPMSensor, -10, -10, Color::Fuchsia, true);
            addHardwareVisualization(hwM->brushTopRPMSensor, -10, -10, Color::Fuchsia, true);

            break;
        case WashphaseType::INSECT_REPELLENT:
            addHardwareVisualization(hwM->leftPortalNozzle1, -10, -10, Color::Red, true);
            addHardwareVisualization(hwM->leftPortalNozzle2, -10, -10, Color::Red, true);
            addHardwareVisualization(hwM->leftPortalNozzle3, -10, -10, Color::Red, true);
            addHardwareVisualization(hwM->portalSideUltrasonicSensor, -10, -10, Color::Fuchsia, true);
            break;
        case WashphaseType::ACTIVE_FOAM:
            addHardwareVisualization(hwM->leftPortalNozzle1, -10, -10, Color::Red, true);
            addHardwareVisualization(hwM->leftPortalNozzle2, -10, -10, Color::Red, true);
            addHardwareVisualization(hwM->leftPortalNozzle3, -10, -10, Color::Red, true);
            addHardwareVisualization(hwM->portalSideUltrasonicSensor, -10, -10, Color::Fuchsia, true);
            // static but phase-relevant used sensors: portal nozzles, certain valves, main pump pressure
            break;
        case WashphaseType::MAIN_WASH:
            addHardwareVisualization(hwM->leftBrushPressureSensor, -10, -10, Color::Red, true);
            addHardwareVisualization(hwM->rightBrushPressureSensor, -10, -10, Color::Red, true);
            addHardwareVisualization(hwM->topBrushPressureSensor, -10, -10, Color::Red, true);

            addHardwareVisualization(hwM->brushLeftRPMSensor, -10, -10, Color::Fuchsia, true);
            addHardwareVisualization(hwM->brushRightRPMSensor, -10, -10, Color::Fuchsia, true);
            addHardwareVisualization(hwM->brushTopRPMSensor, -10, -10, Color::Fuchsia, true);
            break;
        case WashphaseType::WHEEL_WASH:
            addHardwareVisualization(hwM->portalWheelWashTubeValveSensor, -10, -10, Color::Red, true);
            addHardwareVisualization(hwM->leftWheelBrushPressureSensor, -10, -10, Color::Emerald, true);
            addHardwareVisualization(hwM->leftWheelBrushRPMSensor, -10, -10, Color::Emerald, true);
            addHardwareVisualization(hwM->rightWheelBrushPressureSensor, -10, -10, Color::Cyan, true);
            addHardwareVisualization(hwM->rightWheelBrushRPMSensor, -10, -10, Color::Cyan, true);
            addHardwareVisualization(hwM->portalSideUltrasonicSensor, -10, -10, Color::Fuchsia, true);  // Blue, Indigo
            break;
        case WashphaseType::UNDERBODY_WASH:
            addHardwareVisualization(hwM->underbodyNozzleRod1TiltSensor, -10, -10, Color::Red, true);
            addHardwareVisualization(hwM->underbodyNozzleRod2TiltSensor, -10, -10, Color::Red, true);
            addHardwareVisualization(hwM->soapTankValve, -10, -10, Color::Red, true);
            addHardwareVisualization(hwM->waterTankValve, -10, -10, Color::Blue, true);
            addHardwareVisualization(hwM->underbodyNozzleRodMotor1, -10, -10, Color::Blue, true);
            addHardwareVisualization(hwM->underbodyNozzleRodMotor2, -10, -10, Color::Blue, true);
            addHardwareVisualization(hwM->underbodyTubeValve, -10, -10, Color::Blue, true);
            addHardwareVisualization(hwM->mainPump, -10, -10, Color::Blue, true);
            // static but phase-relevant used sensors: ub nozzles, certain valves, main pump pressure
            break;
        case WashphaseType::RINSE:
            addHardwareVisualization(hwM->rightPortalNozzle1, -10, -10, Color::Red, true);
            // static but phase-relevant used sensors: ub + portal nozzles, certain valves, main pump pressure
            break;
        case WashphaseType::FOAM_WAX:
            addHardwareVisualization(hwM->leftPortalNozzle1, -10, -10, Color::Red, true);
            addHardwareVisualization(hwM->leftPortalNozzle2, -10, -10, Color::Red, true);
            addHardwareVisualization(hwM->leftPortalNozzle3, -10, -10, Color::Red, true);
            addHardwareVisualization(hwM->portalSideUltrasonicSensor, -10, -10, Color::Fuchsia, true);
            break;
        case WashphaseType::DRYING:
            addHardwareVisualization(hwM->dryerFanTiltSensor, -10, -10, Color::Red, true);
            addHardwareVisualization(hwM->dryerFrontTopUltrasonicSensor, -10, -10, Color::Emerald, true);
            addHardwareVisualization(hwM->dryerBackTopUltrasonicSensor, -10, -10, Color::Emerald, true);
            addHardwareVisualization(hwM->dryerFanAirflowSensor, -10, -10, Color::Cyan, true); // Fuchsia, Blue, Indigo
            break;
        case WashphaseType::POLISH:
            addHardwareVisualization(hwM->leftBrushPressureSensor, -10, -10, Color::Red, true);
            addHardwareVisualization(hwM->rightBrushPressureSensor, -10, -10, Color::Red, true);
            addHardwareVisualization(hwM->topBrushPressureSensor, -10, -10, Color::Red, true);

            addHardwareVisualization(hwM->brushLeftRPMSensor, -10, -10, Color::Fuchsia, true);
            addHardwareVisualization(hwM->brushRightRPMSensor, -10, -10, Color::Fuchsia, true);
            addHardwareVisualization(hwM->brushTopRPMSensor, -10, -10, Color::Fuchsia, true);
            break;
        default:
            // TO-DO: IDK what do we do if the phase could not be found?
            break;
    }
}

void MainWindow::onPhaseFinished() {
    int sensorsRemoved = 0;
    int actuatorsRemoved = 0;

    for (HardwareItem* hwItem : std::as_const(phaseHardwareItems)) {
        if (dynamic_cast<Sensor*>(hwItem->getHardware())) {
            sensorsRemoved++;
            ui->sensorListLayout->layout()->removeWidget(hwItem);
        } else {
            actuatorsRemoved++;
            ui->actuatorListLayout->layout()->removeWidget(hwItem);
        }
        hwItem->deleteLater();
    }
    phaseHardwareItems.clear();

    sensorNumber -= sensorsRemoved;
    hardwareNumber -= actuatorsRemoved;
    for (IndicatorItem* item : std::as_const(phaseIndicatorItems)) {
        scene->removeItem(item);
        delete item;
    }
    phaseIndicatorItems.clear();
}

void MainWindow::onAllPhasesFinished() {
    qDebug() << "All phases finished!";
    setFreeze(false);
    emit resetPortalPosToInit();
    washPlantItem->open();
}

SimulationManager* MainWindow::getSimManager() { return simulationManager; }

void MainWindow::startWashing() {
    if (!vehicle) return;

    washPlantItem->close();

    std::vector<std::string> phases;
    for (int i = 0; i < ui->selectedWashPhases->count(); ++i) {
        QListWidgetItem* item = ui->selectedWashPhases->item(i);
        QWidget* widget = ui->selectedWashPhases->itemWidget(item);
        auto washItem = qobject_cast<WashPhaseListItem*>(widget);
        if (washItem) {
            phases.push_back(washItem->getLabelText());
        }
    }
    wp->setPhases(phases);

    wp->start();
}

VehicleItem* MainWindow::getVehicleItem() { return vehicleItem; }

WashPlantItem* MainWindow::getWashPlantItem() { return washPlantItem; }

QPointF MainWindow::mapToNormalized(QPointF pos) {
    QPointF ptLocal = QPointF(pos);
    QPointF ptScene = vehicleItem->mapToScene(ptLocal);

    double xNorm = (ptScene.x() - ui->view->width() / 2.0) / portalArea + 0.5;
    double yNorm = 1.0 - ((ptScene.y() - portalItem->pos().y()) / (3500.0 / sceneScaling));

    return QPointF(xNorm, yNorm);
}
