QT       += core gui

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++11

# The following define makes your compiler emit warnings if you use
# any Qt feature that has been marked deprecated (the exact warnings
# depend on your compiler). Please consult the documentation of the
# deprecated API in order to know how to port your code away from it.
DEFINES += QT_DEPRECATED_WARNINGS

INCLUDEPATH += $$PWD/panelWidget

# You can also make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
# You can also select to disable deprecated APIs only up to a certain version of Qt.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    DragableTreeWidget.cpp \
    DropableGraphicsView.cpp \
    PanelPropertyEditorDialog.cpp \
    PanelScene.cpp \
    PanelWindow.cpp \
    lasaLog.cpp \
    main.cpp \
    panelWidget/AnalogGauge.cpp \
    panelWidget/ComboBox.cpp \
    panelWidget/Gauge.cpp \
    panelWidget/PanelWidgetBase.cpp \
    panelWidget/Picture.cpp \
    panelWidget/ProgressBar.cpp \
    panelWidget/checkbox.cpp \
    panelWidget/clock.cpp \
    panelWidget/edge.cpp \
    panelWidget/imageitem.cpp \
    panelWidget/lcd.cpp \
    panelWidget/ledbutton.cpp \
    panelWidget/pixtiem.cpp \
    panelWidget/radiobutton.cpp \
    panelWidget/thermometer.cpp


HEADERS += \
    DragableTreeWidget.h \
    DropableGraphicsView.h \
    GlobalDefine.h \
    PanelPropertyEditorDialog.h \
    PanelScene.h \
    PanelWindow.h \
    lasaLog.h \
    panelWidget/AnalogGauge.h \
    panelWidget/ComboBox.h \
    panelWidget/Gauge.h \
    panelWidget/PanelWidgetBase.h \
    panelWidget/Picture.h \
    panelWidget/ProgressBar.h \
    panelWidget/checkbox.h \
    panelWidget/clock.h \
    panelWidget/edge.h \
    panelWidget/imageitem.h \
    panelWidget/lcd.h \
    panelWidget/ledbutton.h \
    panelWidget/pixtiem.h \
    panelWidget/radiobutton.h \
    panelWidget/thermometer.h


FORMS += \
    PanelPropertyEditorDialog.ui \
    PanelWindow.ui \
    panelWidget/AnalogGauge.ui \
    panelWidget/ComboBox.ui \
    panelWidget/Picture.ui \
    panelWidget/ProgressBar.ui \
    panelWidget/checkbox.ui \
    panelWidget/clock.ui \
    panelWidget/imageitem.ui \
    panelWidget/lcd.ui \
    panelWidget/ledbutton.ui \
    panelWidget/radiobutton.ui \
    panelWidget/thermometer.ui

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

RESOURCES += \
    ICON.qrc
