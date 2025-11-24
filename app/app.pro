QT += core gui
QT += concurrent

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

# Source and header paths
INCLUDEPATH += \
    include \
    include/enum \
    include/phases \
    include/ui \
    include/ui/widgets \
    include/ui/graphics
DEPENDPATH += \
    include \
    include/enum \
    include/phases \
    include/ui \
    include/ui/widgets \
    include/ui/graphics
SOURCES += \
    main.cpp \
    # core/ui/*
    core/ui/mainwindow.cpp \
    core/ui/SimulationManager.cpp \
    core/ui/terminalwindow.cpp \
    core/ui/Vehicle.cpp \
    core/ui/graphics/BrushItem.cpp \
    core/ui/graphics/FluidTankItem.cpp \
    core/ui/graphics/IndicatorItem.cpp \
    core/ui/graphics/PortalItem.cpp \
    core/ui/graphics/PositionIndicatorItem.cpp \
    core/ui/graphics/SectionalDoorItem.cpp \
    core/ui/graphics/VehicleItem.cpp \
    core/ui/graphics/WashPlantItem.cpp \
    core/ui/widgets/HardwareItem.cpp \
    core/ui/widgets/SlideMenu.cpp \
    core/ui/widgets/WashPhaseListItem.cpp \
    # core/phases/*
    core/phases/ActiveFoam.cpp \
    core/phases/Drying.cpp \
    core/phases/PreWash.cpp \
    core/phases/FoamWax.cpp \
    core/phases/InsectRepellent.cpp \
    core/phases/MainWash.cpp \
    core/phases/Polish.cpp \
    core/phases/PortalBasedWashPhase.cpp \
    core/phases/Rinse.cpp \
    core/phases/UnderbodyWash.cpp \
    core/phases/WheelWash.cpp \
    # core/*
    core/Actuator.cpp \
    core/Hardware.cpp \
    core/HardwareManager.cpp \
    core/Sensor.cpp \
    core/SensorErrorHandler.cpp \
    core/SensorMonitorService.cpp \
    core/Washphase.cpp \
    core/WashPlant.cpp


HEADERS += \
    # core/ui/*
    include/IEnumUtilsWrapper.h \
    include/IMessageBox.h \
    include/ui/BaseHardwareItem.h \
    include/ui/Colors.h \
    include/ui/mainwindow.h \
    include/ui/SimulationManager.h \
    include/ui/terminalwindow.h \
    include/ui/Vehicle.h \
    include/ui/graphics/BrushItem.h \
    include/ui/graphics/FluidTankItem.h \
    include/ui/graphics/IndicatorItem.h \
    include/ui/graphics/PortalItem.h \
    include/ui/graphics/PositionIndicatorItem.h \
    include/ui/graphics/SectionalDoorItem.h \
    include/ui/graphics/VehicleItem.h \
    include/ui/graphics/WashPlantItem.h \
    include/ui/widgets/HardwareItem.h \
    include/ui/widgets/SlideMenu.h \
    include/ui/widgets/WashPhaseListItem.h \
    # core/enum/*
    include/enum/ActuatorType.h \
    include/enum/ErrorSeverity.h \
    include/enum/MovementType.h \
    include/enum/SensorType.h \
    include/enum/WashphaseType.h \
    # core/phases/*
    include/phases/ActiveFoam.h \
    include/phases/Drying.h \
    include/phases/PreWash.h \
    include/phases/FoamWax.h \
    include/phases/InsectRepellent.h \
    include/phases/MainWash.h \
    include/phases/Polish.h \
    include/phases/PortalBasedWashPhase.h \
    include/phases/Rinse.h \
    include/phases/UnderbodyWash.h \
    include/phases/WheelWash.h \
    # core/*
    include/Actuator.h \
    include/EnumUtils.h \
    include/Hardware.h \
    include/HardwareManager.h \
    include/Sensor.h \
    include/SensorErrorHandler.h \
    include/SensorMonitorService.h \
    include/Washphase.h \
    include/WashPlant.h

FORMS += \
    mainwindow.ui \
    terminalwindow.ui

RESOURCES += \
    ../resources.qrc \
    resources.qrc

#TEMPLATE = app
#TARGET = Waschanlage

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target
