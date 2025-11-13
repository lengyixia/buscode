QT -= gui
QT -= core

TEMPLATE = lib
DEFINES += DYDOIP_LIBRARY

CONFIG += c++11

# The following define makes your compiler emit warnings if you use
# any Qt feature that has been marked deprecated (the exact warnings
# depend on your compiler). Please consult the documentation of the
# deprecated API in order to know how to port your code away from it.
DEFINES += QT_DEPRECATED_WARNINGS

# You can also make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
# You can also select to disable deprecated APIs only up to a certain version of Qt.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    doip/doipadu.cpp \
    doip/doipmanager.cpp \
    doip/prot_iso13400.cpp \
    dydoip.cpp

HEADERS += \
    DyDoip_global.h \
    doip/doipadu.h \
    doip/doipmanager.h \
    doip/prot_iso13400.h \
    dydoip.h \
    log.h

INCLUDEPATH += $$PWD/spdlog

# Default rules for deployment.
unix {
    target.path = /usr/lib
}
!isEmpty(target.path): INSTALLS += target

include($$PWD/../common.pri)

LIBS += -lws2_32 -lshell32

#使用DEPLOY编译后拷贝文件
contains(CONFIG,build_for_deploy){
# 调用父项目的命令模板，用 eval 解析函数调用，传入子项目的参数（执行拷贝）
COPY_SRC=$$DESTDIR_TARGET
COPY_DST=$$DEST_COPY_DIR
eval(COPY_CMD = $$COPY_TEMPLATE($$COPY_SRC, $$COPY_DST))
# 编译后执行拷贝（或编译前，根据需求调整 QMAKE_PRE_LINK/QMAKE_POST_LINK）
QMAKE_POST_LINK += $$COPY_CMD
}
