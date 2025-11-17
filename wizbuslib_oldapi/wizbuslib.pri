INCLUDEPATH += $$PWD
INCLUDEPATH += $$PWD/third-party/concurrentqueue
INCLUDEPATH += $$PWD/third-party/include/binlog
DEPENDPATH  += $$PWD


SOURCES += \
    $$PWD/private/WbDocan_Ext.cpp \
    $$PWD/private/CommiEngine/ienginecomm.cpp \
    $$PWD/private/CommiEngine/ienginecommprotocol.cpp \
    $$PWD/private/PortToUserManager/DecodeDataToMyPdu.cpp \
    $$PWD/private/PortToUserManager/canport.cpp \
    $$PWD/private/PortToUserManager/ethernetport.cpp \
    $$PWD/private/PortToUserManager/flexrayport.cpp \
    $$PWD/private/PortToUserManager/linport.cpp \
    $$PWD/private/PortToUserManager/listensendport.cpp \
    $$PWD/private/PortToUserManager/multilistenport.cpp \
    $$PWD/private/PortToUserManager/portbasic.cpp \
    $$PWD/private/PortToUserManager/usermanager.cpp \
    $$PWD/private/encrypt/md5/md5.c \
    $$PWD/private/global/factoryglobal.cpp \
    $$PWD/private/processmanager.cpp \
    $$PWD/private/CommiEngine/icommunication.cpp \
    $$PWD/private/utils.cpp \
    $$PWD/private/wizbus_J1939.cpp \
    $$PWD/private/wizbus_basic.cpp \
    $$PWD/private/wizbus_basic_c++.cpp \
    $$PWD/private/wizbus_can.cpp \
    $$PWD/private/wizbus_devsetting.cpp \
    $$PWD/private/wizbus_dolin.cpp \
    $$PWD/private/wizbus_ethernet.cpp \
    $$PWD/private/wizbus_flexray.cpp \
    $$PWD/private/wizbus_lin.cpp \

HEADERS += \
    $$PWD/private/CommiEngine/ienginecomm.h \
    $$PWD/private/CommiEngine/ienginecommprotocol.h \
    $$PWD/private/PortToUserManager/DecodeDataToMyPdu.h \
    $$PWD/private/PortToUserManager/canport.h \
    $$PWD/private/PortToUserManager/ethernetport.h \
    $$PWD/private/PortToUserManager/flexrayport.h \
    $$PWD/private/PortToUserManager/linport.h \
    $$PWD/private/PortToUserManager/listensendport.h \
    $$PWD/private/PortToUserManager/multilistenport.h \
    $$PWD/private/PortToUserManager/portbasic.h \
    $$PWD/private/PortToUserManager/std_dllapi.h \
    $$PWD/private/PortToUserManager/usermanager.h \
    $$PWD/private/TimerCpp/timerCallback.h \
    $$PWD/private/TimerCpp/timercpp.h \
    $$PWD/private/encrypt/md5/md5.h \
    $$PWD/private/global/GlobalDefine.h \
    $$PWD/private/global/factoryglobal.h \
    $$PWD/private/processmanager.h \
    $$PWD/private/singleton.h \
    $$PWD/private/utils.h \
    $$PWD/private/app_version.h \
    $$PWD/private/CommiEngine/icommunication.h \
    $$PWD/publicheader/wizbus_FixbexType.h \
    $$PWD/publicheader/wizbus_J1939.h \
    $$PWD/publicheader/wizbus_basic.h \
    $$PWD/publicheader/wizbus_basic_c++.h \
    $$PWD/publicheader/wizbus_can.h \
    $$PWD/publicheader/wizbus_devsetting.h \
    $$PWD/publicheader/wizbus_docan.h \
    $$PWD/publicheader/wizbus_dolin.h \
    $$PWD/publicheader/wizbus_error.h \
    $$PWD/publicheader/wizbus_eth_data.h \
    $$PWD/publicheader/wizbus_ethernet.h \
    $$PWD/publicheader/wizbus_flexray.h \
    $$PWD/publicheader/wizbus_lin.h \
    $$PWD/publicheader/wizbus_message.h \
    $$PWD/publicheader/wizbus_types.h \
    $$PWD/publicheader/WbDocan_Ext.h \

win32{
    LIBS += -lws2_32 -lshell32
}

unix{
    LIBS += -lrt -ldl
}

contains(QT_ARCH, i386){
        message("32-bit")
        PLAT= x86
    } else {
        message("64-bit")
        PLAT= x64
    }

INCLUDEPATH += $$PWD/private
INCLUDEPATH += $$PWD/private/CommiEngine
INCLUDEPATH += $$PWD/private/CommVersionManager
INCLUDEPATH += $$PWD/publicheader
INCLUDEPATH += $$PWD/private/PortToUserManager
INCLUDEPATH += $$PWD/private/global
INCLUDEPATH += $$PWD/third-party/include/binlog

INCLUDEPATH += $$PWD/../wizbusFrFibex/publichead

