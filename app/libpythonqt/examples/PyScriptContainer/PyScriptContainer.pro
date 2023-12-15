
TARGET   = PyScriptContainer
TEMPLATE = app

DESTDIR           = ../../lib

include ( ../../build/common.prf )  
include ( ../../build/PythonQt.prf )  
include (qapplogging/qapplogging.pri)

CONFIG += qxnetlib-buildlib
DEFINES += QXNETLIB_STATIC
include(qxnetlib/qxnetlib.pri)

contains(QT_MAJOR_VERSION, 5) {
  QT += widgets
}
QT += concurrent

HEADERS += \
  CustomObjects.h \
  bscore.h \
  mainwindow.h \
  pycontainer.h \
  scriptinterfacewindow.h

SOURCES += \
  bscore.cpp \
  main.cpp \
  CustomObjects.cpp \
  mainwindow.cpp \
  pycontainer.cpp \
  scriptinterfacewindow.cpp

#RESOURCES += PyThreadExample.qrc

FORMS += \
    mainwindow.ui \
    scriptinterfacewindow.ui
