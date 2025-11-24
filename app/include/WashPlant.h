#pragma once

#include <QObject>
#include <QPoint>
#include <stack>

#include "HardwareManager.h"
#include "IEnumUtilsWrapper.h"
#include "WashphaseType.h"
#include "IMessageBox.h"

class Washphase;

struct PortalValues {
    double frontWheelStartPositionX = 1.0;
    double frontWheelStartPositionY = 1.0;
    double frontWheelEndPositionX = 1.0;
    double frontWheelEndPositionY = 1.0;
    double frontWheelCentrePositionX = 1.0;
    double frontWheelCentrePositionY = 1.0;
    double rearWheelStartPositionX = 1.0;
    double rearWheelStartPositionY = 1.0;
    double rearWheelCentrePositionX = 1.0;
    double rearWheelCentrePositionY = 1.0;
    double rearWheelEndPositionX = 1.0;
    double rearWheelEndPositionY = 1.0;
    double startOfVehicleX = 1.0;
    double startOfVehicleY = 1.0;
    double endOfVehicleX = 1.0;
    double endOfVehicleY = 1.0;
};

class WashPlant : public QObject {
    Q_OBJECT
private:
    HardwareManager* hwM;
    std::stack<WashphaseType> washphases_;
    bool isFirstPhase_ = true;
    Washphase *currWashphase_ = nullptr;
    bool emergencyStop_ = false;
    QString log_;
    std::vector<const Sensor *> ignoreList_;

    void generalEmergencyStopProcedure();
    void handleCurrentWashphaseStop();
    void handlePlannedPhasesClear();
    void showEmergencyStopDialog(const QString& logText);

    // test additives
    std::function<Washphase*(WashphaseType, HardwareManager*, WashPlant*)> washphaseFactory_;
    std::unique_ptr<IEnumUtilsWrapper> enumUtils_;
    std::unique_ptr<IMessageBox> messageBox_;

public:
    explicit WashPlant(QObject *parent = nullptr,
                       HardwareManager *hwm = nullptr,
                       std::function<Washphase*(WashphaseType, HardwareManager*, WashPlant*)> factory = nullptr,
                       std::unique_ptr<IEnumUtilsWrapper> enumUtils = nullptr,
                       std::unique_ptr<IMessageBox> msgBox = nullptr
                       );
    ~WashPlant() = default;

    void start();

    HardwareManager* getHardwareManager();
    size_t getWashphasesSize() const { return washphases_.size(); }

    void setPhases(std::vector<std::string> phases);
    PortalValues getPortalValues() { return portalValues; }
    PortalValues portalValues;

    bool getIsFirstPhase() { return isFirstPhase_; }
    void setIsFirstPhase(bool b) { isFirstPhase_ = b; }
    WashphaseType getNextPhase();

    // for tests
    void setWashphaseFactory(std::function<Washphase*(WashphaseType, HardwareManager*, WashPlant*)> factory) { washphaseFactory_ = std::move(factory); }
    void setEnumUtils(std::unique_ptr<IEnumUtilsWrapper> enumUtils) { enumUtils_ = std::move(enumUtils); }
    void setMessageBox(std::unique_ptr<IMessageBox> msgBox) { messageBox_ = std::move(msgBox); }

signals:
    void phaseStarted(const WashphaseType& washphaseType);
    void phaseFinished();
    void allPhasesFinished();

public slots:
    void tryTriggeringNextPhase();
    virtual void emergencyStopViaSensor(const Sensor *sensor, double value);
    void emergencyStopViaStopButton();
};
