#pragma once

#include <QGraphicsScene>
#include <QMainWindow>
#include <QPushButton>

#include "HardwareManager.h"
#include "SimulationManager.h"
#include "Vehicle.h"
#include "WashPlant.h"
#include "graphics/BrushItem.h"
#include "graphics/FluidTankItem.h"
#include "graphics/IndicatorItem.h"
#include "graphics/PortalItem.h"
#include "graphics/PositionIndicatorItem.h"
#include "graphics/SectionalDoorItem.h"
#include "graphics/VehicleItem.h"
#include "graphics/WashPlantItem.h"
#include "terminalwindow.h"
#include "widgets/HardwareItem.h"
#include "widgets/SlideMenu.h"
#include "widgets/WashPhaseListItem.h"

// forward declaration
class TerminalWindow;

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    MainWindow(QWidget* parent = nullptr);
    ~MainWindow();

    SimulationManager *getSimManager();
    VehicleItem* getVehicleItem();
    WashPlantItem* getWashPlantItem();
    QPointF mapToNormalized(QPointF pos);

    void debugSensors(std::vector<Sensor*> debugSensors);
    bool isVehiclePositioned() { return vehiclePositioned; }
    void setFreeze(bool v) { freezeInputs = v; }
    void startWashing();

private:
    // --- Member ---
    Ui::MainWindow* ui = nullptr;
    TerminalWindow* tw = nullptr;
    HardwareManager* hwM = new HardwareManager(50);
    WashphaseType currentPhase;

    SlideMenu *menuLeft, *menuRight;
    int menuLeftWidth = 300;
    int menuRightWidth = 300;

    Vehicle* vehicle = nullptr;
    WashPlant* wp;

    SimulationManager* simulationManager;

    // Graphics
    int sceneScaling = 13;
    QGraphicsScene* scene = nullptr;

    VehicleItem* vehicleItem = nullptr;
    bool vehiclePositioned = false;
    bool freezeInputs = true;

    WashPlantItem* washPlantItem = nullptr;
    int washPlantWidth = 12000 / sceneScaling;
    int washPlantHeight = 4100 / sceneScaling;
    BrushItem* brushItem = nullptr;
    SectionalDoorItem* doorLeft = nullptr;
    SectionalDoorItem* doorRight = nullptr;
    IndicatorItem* lightbarrierBackItem = nullptr;
    IndicatorItem* lightbarrierFrontItem = nullptr;
    PositionIndicatorItem* positionIndicatorItem = nullptr;
    PortalItem* portalItem = nullptr;
    int portalHeight = 3500 / sceneScaling;
    int portalWidth = 300 / sceneScaling;
    int portalArea = 10000 / sceneScaling;
    FluidTankItem* waterTankLevelItem = nullptr;
    FluidTankItem* soapTankLevelItem = nullptr;
    FluidTankItem* insectRepellentTankLevelItem = nullptr;
    FluidTankItem* waxTankLevelItem = nullptr;
    FluidTankItem* polishTankLevelItem = nullptr;

    // --- Methods ---
    void selectVehicle(std::string asset, int l, int w, int h);
    int sensorNumber = 1;
    int hardwareNumber = 1;
    template <typename T>
    IndicatorItem* addHardwareVisualization(T* hw, int x, int y, const char* colorHex, bool forPhase);
    QList<IndicatorItem*> permaIndicatorItems;
    QList<IndicatorItem*> phaseIndicatorItems;
    QList<HardwareItem*> permaHardwareItems;
    QList<HardwareItem*> phaseHardwareItems;

    void addWashPhaseToList(QString s);
    void resetProgram();
    void on_addWashPhase_clicked();
    void deletePhaseBasedUIHardwareItems(bool alsoPermaOnes = false);

protected:
    void closeEvent(QCloseEvent* event) override;
    void showEvent(QShowEvent* event) override;
    bool eventFilter(QObject* obj, QEvent* event) override;
    void resizeEvent(QResizeEvent* event) override;

private slots:
    void on_selectVehicleShort_clicked();
    void on_selectVehicleLong_clicked();
    void on_selectVehicleSUV_clicked();
    void on_selectVehicleVAN_clicked();
    void on_toggleLeftSidebar_clicked(bool manual = false);
    void on_toggleRightSidebar_clicked(bool manual = false);
    void on_storeConfig_clicked();
    void on_toggleContour_clicked();

    void on_programmBasic_clicked();
    void on_programmPremium_clicked();
    void on_programmFull_clicked();

    void onPhaseStarted(const WashphaseType& washphaseType);
    void onPhaseFinished();
    void onAllPhasesFinished();

signals:
    void removeRequested(WashPhaseListItem* self);
    void resetPortalPosToInit();
};
