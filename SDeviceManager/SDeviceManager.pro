#-------------------------------------------------
#
# Project created by QtCreator 2018-06-20T16:26:52
#
#-------------------------------------------------
include(appenv.pri)

QT       += core gui network serialport

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

TARGET = SDeviceManager
TEMPLATE = app

CONFIG += c++17

APPLICATION_VERSION = 1.1.1

# The following define makes your compiler emit warnings if you use
# any feature of Qt which has been marked as deprecated (the exact warnings
# depend on your compiler). Please consult the documentation of the
# deprecated API in order to know how to port your code away from it.
DEFINES += QT_DEPRECATED_WARNINGS

# You can also make your code fail to compile if you use deprecated APIs.
# In order to do so, uncomment the following line.
# You can also select to disable deprecated APIs only up to a certain version of Qt.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

DEFINES += QT_MESSAGELOGCONTEXT
DEFINES += SERIAL_SUPPORT
DEFINES += CLIENT_INF_FILTER
DEFINES += VPIPE_SUPPORT

#DEFINES += TEST_USB_PERFERMENCE

#DEFINES += F_NO_DEBUG
CONFIG(release, debug|release): {
    #DEFINES += F_NO_DEBUG
    #DEFINES += F_ENABLE_TRACEFILE
    # We add debug info in release f/w so that we can get dig crash issues
    # the release bin should be stripped after "objdump -S"
#    QMAKE_CXXFLAGS_RELEASE += -g
    # prevent from linker strip(no '-s')
    # QMAKE_LFLAGS_RELEASE =
}


SOURCES += \
    WbChnMessage.cpp \
    busnessdatapacket.cpp \
    connectinfodialog.cpp \
    devclient.cpp \
    deviceipaddrinfomodel.cpp \
    iEngineCommprotocol.cpp \
    main.cpp \
    mainwindow.cpp \
    canconnmanager.cpp \
    canconnection.cpp \
    ftusbbackend.cpp \
    canconnfactory.cpp \
    showdeviceipinfodialog.cpp \
    staserver.cpp \
    staclient.cpp \
    updatedevdialog.cpp \
    userclientmanager.cpp \
    utils.cpp \
    aboutdialog.cpp \
    serialbackend.cpp \
    settingsmanager.cpp \
    settingsdialog.cpp \
    udpbackend.cpp \
    aliasdialog.cpp \
    xilinxusbbackend.cpp

HEADERS += \
    GlobalDefine.h \
    WbChnMessage.h \
    app_version.h \
    busnessdatapacket.h \
    connectinfodialog.h \
    devclient.h \
    deviceipaddrinfomodel.h \
    iEngineCommprotocol.h \
    mainwindow.h \
    canconnmanager.h \
    canconnection.h \
    ftusbbackend.h \
    ftusbbackend_p.h \
    canconnfactory.h \
    showdeviceipinfodialog.h \
    staserver.h \
    staclient.h \
    updatedevdialog.h \
    userclientmanager.h \
    utils.h \
    staclient_p.h \
    aboutdialog.h \
    serialbackend.h \
    serialbackend_p.h \
    globalconstants.h \
    settingsmanager.h \
    settingsdialog.h \
    udpbackend.h \
    aliasdialog.h \
    xcommdefine.h \
    xilinxusbbackend.h

FORMS += \
    connectinfodialog.ui \
    mainwindow.ui \
    settingsdialog.ui \
    aliasdialog.ui \
    showdeviceipinfodialog.ui \
    updatedevdialog.ui


LIBQTSIGNLEAPP = $${TOPSRCDIR}/libs/qtsingleapplication/src
LIBCONCURRENTQ = $${TOPSRCDIR}/libs/concurrentqueue
INCLUDEPATH += $$LIBQTSIGNLEAPP $$LIBCONCURRENTQ

RESOURCES += \
    app.qrc

RC_FILE = app.rc

DISTFILES += \
    app_version.h.in

QMAKE_SUBSTITUTES += app_version.h.in

include(libs/qtsingleapplication/src/qtsingleapplication.pri)
include(libs/QsLog/QsLog.pri)

win32: LIBS += -lws2_32

INCLUDEPATH += $$PWD/libs/libusb
DEPENDPATH += $$PWD/libs/libusb
INCLUDEPATH += $$(BOOST)

USBLIBOPTION= static  ##or dynamic
PLAT= x86
contains(QT_ARCH, i386){
        PLAT= x86
    } else {
        PLAT= x64
    }
contains(QT_ARCH,arm|arm64){
    PLAT = arm_$${PLAT}
}

message(PLAT:$${PLAT})

LIBFTDI = $${TOPSRCDIR}/libs/ftdi

INCLUDEPATH += $$LIBFTDI/include
message(FTD::$${LIBFTDI})
win32:{
LIBS += $${LIBFTDI}/$${PLAT}/ftd2xx.lib
msvc*: {
    QMAKE_CFLAGS *= /utf-8
    QMAKE_CXXFLAGS *= /utf-8
    DEFINES+= _WINSOCKAPI_
    LIBS += -L$$PWD/libs/libusb/$${PLAT}/$${USBLIBOPTION}/libusb_msvc -llibusb-1.0
    message(msvc)
}
else{
    LIBS += -L$$PWD/libs/libusb/$${PLAT}/$${USBLIBOPTION}/libusb_gnu -llibusb-1.0
    message(mingw)
}
}
unix:{
    LIBS += -L$${LIBFTDI}/linux/$${PLAT} -lftd2xx
    LIBS += -ludev -lrt
}

include($$PWD/../common.pri)

win32:LIBS += -L$$PWD/libs/miniDump/x64/ -lMiniDrMingw

# QMAKE_CXXFLAGS_RELEASE = $$QMAKE_CFLAGS_RELEASE_WITH_DEBUGINFO
# QMAKE_LFLAGS_RELEASE =   $$QMAKE_LFLAGS_RELEASE_WITH_DEBUGINFO

QMAKE_LFLAGS += -Wl,-Map=$${fin_out_dir}'/'$$TARGET'.map'

#使用DEPLOY编译后拷贝文件
contains(CONFIG,build_for_deploy){
# 调用父项目的命令模板，用 eval 解析函数调用，传入子项目的参数（执行拷贝）
COPY_SRC=$$DESTDIR_TARGET
COPY_DST=$$DEST_COPY_DIR
eval(COPY_CMD = $$COPY_TEMPLATE($$COPY_SRC, $$COPY_DST))
# 编译后执行拷贝（或编译前，根据需求调整 QMAKE_PRE_LINK/QMAKE_POST_LINK）
QMAKE_POST_LINK += $$COPY_CMD
}
