#-------------------------------------------------
#
# Project created by QtCreator 2019-06-30T14:38:56
#
#-------------------------------------------------

QT       -= gui

CONFIG += c++17
CONFIG -= qt

TARGET = wizbus_lib
TEMPLATE = lib

CONFIG += dynamic

DEFINES += WIZBUS_LIBRARY

DEFINES += QT_DEPRECATED_WARNINGS
gcc {
QMAKE_CXXFLAGS_WARN_ON += -Wno-unused-parameter -Wno-unused-variable
QMAKE_CXXFLAGS_WARN_ON += -Wno-unused-function
}
msvc {
DEFINES += _WINSOCK_DEPRECATED_NO_WARNINGS

#stdcall
QMAKE_CXXFLAGS += /Zi
QMAKE_LFLAGS += /DEBUG /OPT:REF
}

unix {
    target.path = /usr/lib
    INSTALLS += target

}

#DISTFILES += \
#    app_version.h.in
#QMAKE_SUBSTITUTES += $$PWD/app_version.h.in

TOPSRCDIR   = $$PWD
TOPBUILDDIR = $$shadowed($$PWD)

INCLUDEPATH += $$TOPBUILDDIR

include(wizbuslib.pri)

win32-msvc*: {
    QMAKE_CFLAGS *= /utf-8
    QMAKE_CXXFLAGS *= /utf-8
    DEFINES+= _WINSOCKAPI_
    message(msvc)
}
include($$PWD/../common.pri)

HEADERS += \
    third-party/log.h

INCLUDEPATH += $$PWD/third-party/

#使用DEPLOY编译后拷贝文件
contains(CONFIG,build_for_deploy){
# 调用父项目的命令模板，用 eval 解析函数调用，传入子项目的参数（执行拷贝）
COPY_SRC=$$DESTDIR_TARGET
COPY_DST=$$DEST_COPY_DIR
eval(COPY_CMD = $$COPY_TEMPLATE($$COPY_SRC, $$COPY_DST))
# 编译后执行拷贝（或编译前，根据需求调整 QMAKE_PRE_LINK/QMAKE_POST_LINK）
QMAKE_POST_LINK += $$COPY_CMD
}
