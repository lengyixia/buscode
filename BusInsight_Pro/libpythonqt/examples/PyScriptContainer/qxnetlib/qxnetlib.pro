include(../../../appskeleton.pri)

QT       -= gui

TARGET = $$qtLibraryTargetName(qxnetlib)
TEMPLATE = lib
CONFIG += qxnetlib-buildlib
CONFIG += skip_target_version_ext

# The following define makes your compiler emit warnings if you use
# any feature of Qt which has been marked as deprecated (the exact warnings
# depend on your compiler). Please consult the documentation of the
# deprecated API in order to know how to port your code away from it.
#DEFINES += QT_DEPRECATED_WARNINGS

# You can also make your code fail to compile if you use deprecated APIs.
# In order to do so, uncomment the following line.
# You can also select to disable deprecated APIs only up to a certain version of Qt.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0
QMAKE_CXXFLAGS_WARN_ON += -Wno-unused-parameter -Wno-unused-variable

include(qxnetlib.pri)

#LIBS += -L$$DESTDIR
#QAPPLOGGING_DIR = $$SKELETON_SOURCE_TREE/src/libs/qapplogging
#INCLUDEPATH += $$QAPPLOGGING_DIR
#LIBS += -l$$qtLibraryTargetName(qapplogging)

#SPDLOG_DIR = $$SKELETON_SOURCE_TREE/src/libs/thirdparty/spdlog/include
#INCLUDEPATH += $$SPDLOG_DIR

#LOG4QT_DIR = $$SKELETON_SOURCE_TREE/src/libs/log4qt
#include($$LOG4QT_DIR/log4qt.pri)


