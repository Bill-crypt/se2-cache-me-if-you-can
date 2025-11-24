#include "WashPlant.h"

#include "ActiveFoam.h"
#include "Drying.h"
#include "FoamWax.h"
#include "InsectRepellent.h"
#include "MainWash.h"
#include "Polish.h"
#include "PreWash.h"
#include "Rinse.h"
#include "UnderbodyWash.h"
#include "WheelWash.h"

#ifndef TESTING_MODE
#include "mainwindow.h"
#endif

WashPlant::WashPlant(QObject *parent, HardwareManager *hwM, std::function<Washphase*(WashphaseType, HardwareManager*, WashPlant*)> factory, std::unique_ptr<IEnumUtilsWrapper> enumUtils, std::unique_ptr<IMessageBox> msgBox)
    : QObject(parent), hwM(hwM), washphaseFactory_(std::move(factory)), enumUtils_(std::move(enumUtils)), messageBox_(std::move(msgBox)) {

    // fallback to standard implementation
    if (!enumUtils_) {
        enumUtils_ = std::make_unique<EnumUtilsWrapper>();
    }
    if (!messageBox_) {
        messageBox_ = std::make_unique<QtMessageBox>();
    }
}

void WashPlant::setPhases(std::vector<std::string> phases) {
    while (!washphases_.empty()) {
        washphases_.pop();
    }
    if (!phases.empty()) {
        for (int i = phases.size() - 1; i >= 0; --i) {
            WashphaseType type = enumUtils_->toWashphaseType(QString::fromStdString(phases[i]));

            if (type != WashphaseType::NONE) {
                washphases_.push(type);
            }
        }
    }
}

void WashPlant::start() {
    isFirstPhase_ = true;
    tryTriggeringNextPhase();
}

void WashPlant::tryTriggeringNextPhase() {
    if (washphases_.empty()) {
        currWashphase_ = nullptr;
        emit allPhasesFinished();
        qDebug() << "Washing process completed.";
        return;
    }

    WashphaseType nextType = washphases_.top();
    washphases_.pop();

    emit phaseStarted(nextType);

    // (testing) use factory if set, otherwise normal creation
    if (washphaseFactory_) {
        currWashphase_ = washphaseFactory_(nextType, hwM, this);
    } else {
        switch (nextType) {
        case WashphaseType::ACTIVE_FOAM:
            currWashphase_ = new ActiveFoam(hwM, this);
            break;
        case WashphaseType::PRE_WASH:
            currWashphase_ = new PreWash(hwM, this);
            break;
        case WashphaseType::INSECT_REPELLENT:
            currWashphase_ = new InsectRepellent(hwM, this);
            break;
        case WashphaseType::MAIN_WASH:
            currWashphase_ = new MainWash(hwM, this);
            break;
        case WashphaseType::UNDERBODY_WASH:
            currWashphase_ = new UnderbodyWash(hwM, this);
            break;
        case WashphaseType::POLISH:
            currWashphase_ = new Polish(hwM, this);
            break;
        case WashphaseType::DRYING:
            currWashphase_ = new Drying(hwM, this);
            break;
        case WashphaseType::WHEEL_WASH:
            currWashphase_ = new WheelWash(hwM, this);
            break;
        case WashphaseType::RINSE:
            currWashphase_ = new Rinse(hwM, this);
            break;
        case WashphaseType::FOAM_WAX:
            currWashphase_ = new FoamWax(hwM, this);
            break;
        default:
            qWarning() << "Unknown wash phase!";
            tryTriggeringNextPhase();  // skip
            return;
        }
    }

    connect(currWashphase_, &Washphase::phaseFinished, this, [this] {
        if (currWashphase_ != nullptr) {
            delete currWashphase_;
            currWashphase_ = nullptr;
        }

        if (!emergencyStop_) {
            emit phaseFinished();
            tryTriggeringNextPhase();
        }
    });

    currWashphase_->start();
}

void WashPlant::emergencyStopViaSensor(const Sensor *sensor, double value) {
    if (!emergencyStop_ && std::find(ignoreList_.begin(), ignoreList_.end(), sensor) == ignoreList_.end()) {
        emergencyStop_ = true;
        QString sensorName = QString::fromStdString(sensor->getName());
        qWarning() << QString("Emergency stop was initiated because sensor %1 was out of range with value %2.").arg(sensorName).arg(value);
        log_ += QString("Emergency stop was initiated because sensor %1 was out of range with value %2.").arg(sensorName).arg(value) + '\n';

        generalEmergencyStopProcedure();

        // at the moment, I cannot tell what else to do other than ignore a faulty sensor value after an emergency if it has already been triggered
        // and acknowledged.
        ignoreList_.push_back(sensor);
    }
}

void WashPlant::emergencyStopViaStopButton() {
    // if condition is spam protection
    if (!emergencyStop_) {
        emergencyStop_ = true;
        qWarning() << "Emergency stop was initiated by the emergency stop button press.";
        log_ += "Emergency stop was initiated by the emergency stop button press.\n";

        generalEmergencyStopProcedure();
    }
}

void WashPlant::generalEmergencyStopProcedure() {
    handleCurrentWashphaseStop();
    handlePlannedPhasesClear();

#ifndef TESTING_MODE
    ((MainWindow *)parent())->getSimManager()->stopCurrentSimulation();
#endif

    showEmergencyStopDialog(log_);
    log_.clear();
    emergencyStop_ = false;
}

void WashPlant::handleCurrentWashphaseStop() {
    if (currWashphase_ != nullptr) {
        QString msg = QString("Currently running phase \"%1\" was stopped.").arg(currWashphase_->getName());
        log_ += msg + '\n';
        qWarning() << msg;
        currWashphase_->stop();
    } else if (washphases_.empty()) {
        QString msg = "Emergency stop occurred while the plant was idle.";
        log_ += msg + '\n';
        qWarning() << msg;
    }
}

void WashPlant::handlePlannedPhasesClear() {
    if (washphases_.empty()) return;

    int count = washphases_.size();
    if (count == 1 && currWashphase_ == nullptr) {
        WashphaseType wpT = washphases_.top();
        washphases_.pop();
        QString msg = QString("Last planned phase \"%1\" removed.").arg(EnumUtils::toString(wpT));
        log_ += msg + '\n';
        qWarning() << msg;
        return;
    }

    QString msg = "Removing planned phases:";
    log_ += msg + '\n';
    qWarning() << msg;

    while (!washphases_.empty()) {
        WashphaseType wpT = washphases_.top();
        washphases_.pop();
        QString item = QString("  ● %1").arg(EnumUtils::toString(wpT));
        log_ += item + '\n';
        qWarning() << item;
    }
}

void WashPlant::showEmergencyStopDialog(const QString &logText) {
    messageBox_->showEmergencyDialog(logText);
}

WashphaseType WashPlant::getNextPhase() { return (washphases_.size() > 0) ? washphases_.top() : WashphaseType::NONE; }
