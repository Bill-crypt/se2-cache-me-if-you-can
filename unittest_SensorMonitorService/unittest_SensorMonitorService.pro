QT += testlib
QT -= gui
greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += qt console warn_on depend_includepath testcase
CONFIG -= app_bundle

TEMPLATE = app

# Using C++17 standard
CONFIG += c++17

DEFINES += TESTING_MODE

# Directories that are searched when including header files
INCLUDEPATH += \
    $$PWD/../app/include \
    $$PWD/../app/core \
    $$PWD/../app/core/phases \
    $$PWD/../app/include/enum \
    $$PWD/../app/include/phases \
    #$$PWD/../app/include/ui \
    #$$PWD/../app/include/ui/widgets

# The source files (e.g. *.cpp)
SOURCES += \
    ../app/core/Actuator.cpp \
    ../app/core/Hardware.cpp \
    ../app/core/HardwareManager.cpp \
    ../app/core/Sensor.cpp \
    ../app/core/SensorMonitorService.cpp \
    ../app/core/Washphase.cpp \
    ../app/core/WashPlant.cpp \
    ../app/core/phases/ActiveFoam.cpp \
    ../app/core/phases/Drying.cpp \
    ../app/core/phases/FoamWax.cpp \
    ../app/core/phases/InsectRepellent.cpp \
    ../app/core/phases/MainWash.cpp \
    ../app/core/phases/Polish.cpp \
    ../app/core/phases/PortalBasedWashPhase.cpp \
    ../app/core/phases/PreWash.cpp \
    ../app/core/phases/Rinse.cpp \
    ../app/core/phases/UnderbodyWash.cpp \
    ../app/core/phases/WheelWash.cpp \
    tst_sensormonitorservice.cpp

# The header files (e.g. *.h)
HEADERS += \
    ../app/include/Actuator.h \
    ../app/include/EnumUtils.h \
    ../app/include/Hardware.h \
    ../app/include/HardwareManager.h \
    ../app/include/Sensor.h \
    ../app/include/SensorMonitorService.h \
    ../app/include/Washphase.h \
    ../app/include/WashPlant.h \
    ../app/include/phases/ActiveFoam.h \
    ../app/include/phases/Drying.h \
    ../app/include/phases/FoamWax.h \
    ../app/include/phases/InsectRepellent.h \
    ../app/include/phases/MainWash.h \
    ../app/include/phases/Polish.h \
    ../app/include/phases/PortalBasedWashPhase.h \
    ../app/include/phases/PreWash.h \
    ../app/include/phases/Rinse.h \
    ../app/include/phases/UnderbodyWash.h \
    ../app/include/phases/WheelWash.h \
    ../app/include/enum/ActuatorType.h \
    ../app/include/enum/ErrorSeverity.h \
    ../app/include/enum/MovementType.h \
    ../app/include/enum/SensorType.h \
    ../app/include/enum/WashphaseType.h \
    tst_sensormonitorservice.h
