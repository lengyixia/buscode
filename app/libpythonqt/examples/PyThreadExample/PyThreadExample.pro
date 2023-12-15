
TARGET   = PyThreadExample
TEMPLATE = app

DESTDIR           = ../../lib

include ( ../../build/common.prf )  
include ( ../../build/PythonQt.prf )  
include (qapplogging/qapplogging.pri)

contains(QT_MAJOR_VERSION, 5) {
  QT += widgets
}
QT += concurrent

HEADERS += \
  CustomObjects.h \
  mainwindow.h \
  pycontainer.h

SOURCES += \
  main.cpp \
  CustomObjects.cpp \
  mainwindow.cpp \
  pycontainer.cpp

#RESOURCES += PyThreadExample.qrc

FORMS += \
    mainwindow.ui
