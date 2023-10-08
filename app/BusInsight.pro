QT       += core gui xml

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

# The following define makes your compiler emit warnings if you use
# any Qt feature that has been marked deprecated (the exact warnings
# depend on your compiler). Please consult the documentation of the
# deprecated API in order to know how to port your code away from it.
DEFINES += QT_DEPRECATED_WARNINGS

# You can also make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
# You can also select to disable deprecated APIs only up to a certain version of Qt.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0
INCLUDEPATH += $$PWD/mainpage
INCLUDEPATH += $$PWD/core
INCLUDEPATH += $$PWD/subpage
INCLUDEPATH += $$PWD/simplecontrols
INCLUDEPATH += $$PWD/simulation
INCLUDEPATH += $$PWD/simulation/can
INCLUDEPATH += $$PWD/nodeconfiguration
INCLUDEPATH += $$PWD/nodeconfiguration/can

include($$PWD/libspx/libspx.pri)
include($$PWD/libqxtbase/libqxtbase.pri)

SOURCES += \
    core/periodicmessage.cpp \
    main.cpp \
    mainwindow.cpp \
    mainpage/configurepage.cpp \
    mainpage/diagnosispage.cpp \
    mainpage/monitorpage.cpp \
    mainpage/simulationpage.cpp \
    nodeconfiguration/can/canconfigurationwidget.cpp \
    nodeconfiguration/can/canmsgdelegate.cpp \
    nodeconfiguration/can/canmsgmodel.cpp \
    nodeconfiguration/hierarchicalheaderview.cpp \
    nodeconfiguration/nodeconfigurationwindow.cpp \
    projectobject.cpp \
    simplecontrols/databaseloadrow.cpp \
    simplecontrols/netwrokdisplaytree.cpp \
    simulation/addnode.cpp \
    simulation/busnode.cpp \
    simulation/can/cancustomnode.cpp \
    simulation/nodedisplaywidget.cpp \
    simulation/simulationarea.cpp \
    subpage/databasepage.cpp \
    subpage/interfacepage.cpp

HEADERS += \
    appsingleton.h \
    core/channel.h \
    core/periodicmessage.h \
    mainwindow.h \
    mainpage/configurepage.h \
    mainpage/diagnosispage.h \
    mainpage/monitorpage.h \
    mainpage/simulationpage.h \
    nodeconfiguration/can/canconfigurationwidget.h \
    nodeconfiguration/can/canmsgdelegate.h \
    nodeconfiguration/can/canmsgmodel.h \
    nodeconfiguration/hierarchicalheaderview.h \
    nodeconfiguration/nodeconfigurationwindow.h \
    projectobject.h \
    simplecontrols/databaseloadrow.h \
    simplecontrols/netwrokdisplaytree.h \
    simulation/addnode.h \
    simulation/busnode.h \
    simulation/can/cancustomnode.h \
    simulation/nodedisplaywidget.h \
    simulation/simulationarea.h \
    subpage/databasepage.h \
    subpage/interfacepage.h

FORMS += \
    mainwindow.ui \
    mainpage/configurepage.ui \
    mainpage/diagnosispage.ui \
    mainpage/monitorpage.ui \
    mainpage/simulationpage.ui \
    nodeconfiguration/can/canconfigurationwidget.ui \
    subpage/databasepage.ui \
    subpage/interfacepage.ui

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

RESOURCES += \
    resource.qrc
