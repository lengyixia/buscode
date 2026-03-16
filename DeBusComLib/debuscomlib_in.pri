INCLUDEPATH += $$PWD
INCLUDEPATH += $$PWD/third-party/concurrentqueue
INCLUDEPATH += $$PWD/third-party/include/binlog
DEPENDPATH  += $$PWD


SOURCES += \
    $$PWD/private/CommiEngine/ienginecomm.cpp \
    $$PWD/private/CommiEngine/ienginecommprotocol.cpp \
    $$PWD/private/Debus_CAN.cpp \
    $$PWD/private/Debus_Common.cpp \
    $$PWD/private/Debus_Common_CPP.cpp \
    $$PWD/private/Debus_DeviceSetting.cpp \
    $$PWD/private/Debus_ETHERNET.cpp \
    $$PWD/private/Debus_FLEXRAY.cpp \
    $$PWD/private/Debus_IOController.cpp \
    $$PWD/private/Debus_LIN.cpp \
    $$PWD/private/Debus_A2B.cpp \
    $$PWD/private/PortToUserManager/DecodeDataToMyPdu.cpp \
    $$PWD/private/PortToUserManager/a2bport.cpp \
    $$PWD/private/PortToUserManager/canport.cpp \
    $$PWD/private/PortToUserManager/ethernetport.cpp \
    $$PWD/private/PortToUserManager/flexrayport.cpp \
    $$PWD/private/PortToUserManager/ioport.cpp \
    $$PWD/private/PortToUserManager/linport.cpp \
    $$PWD/private/PortToUserManager/listensendport.cpp \
    $$PWD/private/PortToUserManager/multilistenport.cpp \
    $$PWD/private/PortToUserManager/portbasic.cpp \
    $$PWD/private/PortToUserManager/usermanager.cpp \
    $$PWD/private/encrypt/md5/md5.c \
    $$PWD/private/global/factoryglobal.cpp \
    $$PWD/private/oldapi/wizbus_basic.cpp \
    $$PWD/private/oldapi/wizbus_can.cpp \
    $$PWD/private/oldapi/wizbus_devsetting.cpp \
    $$PWD/private/oldapi/wizbus_docan.cpp \
    $$PWD/private/oldapi/wizbus_dolin.cpp \
    $$PWD/private/oldapi/wizbus_ethernet.cpp \
    $$PWD/private/oldapi/wizbus_flexray.cpp \
    $$PWD/private/oldapi/wizbus_lin.cpp \
    $$PWD/private/processmanager.cpp \
    $$PWD/private/CommiEngine/icommunication.cpp \
    $$PWD/private/utils.cpp \


HEADERS += \
    $$PWD/private/CommiEngine/ienginecomm.h \
    $$PWD/private/CommiEngine/ienginecommprotocol.h \
    $$PWD/private/PortToUserManager/DecodeDataToMyPdu.h \
    $$PWD/private/PortToUserManager/a2bport.h \
    $$PWD/private/PortToUserManager/canport.h \
    $$PWD/private/PortToUserManager/ethernetport.h \
    $$PWD/private/PortToUserManager/flexrayport.h \
    $$PWD/private/PortToUserManager/ioport.h \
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
    $$PWD/publicheader/Debus_A2B.h \
    $$PWD/publicheader/Debus_CAN.h \
    $$PWD/publicheader/Debus_Common.h \
    $$PWD/publicheader/Debus_Common_CPP.h \
    $$PWD/publicheader/Debus_DeviceSetting.h \
    $$PWD/publicheader/Debus_ETHERNET.h \
    $$PWD/publicheader/Debus_FLEXRAY.h \
    $$PWD/publicheader/Debus_IOController.h \
    $$PWD/publicheader/Debus_LIN.h \
    $$PWD/publicheader/Debus_Types.h \
    $$PWD/publicheader/oldapi/wizbus_basic.h \
    $$PWD/publicheader/oldapi/wizbus_can.h \
    $$PWD/publicheader/oldapi/wizbus_devsetting.h \
    $$PWD/publicheader/oldapi/wizbus_docan.h \
    $$PWD/publicheader/oldapi/wizbus_dolin.h \
    $$PWD/publicheader/oldapi/wizbus_ethernet.h \
    $$PWD/publicheader/oldapi/wizbus_flexray.h \
    $$PWD/publicheader/oldapi/wizbus_lin.h \
    $$PWD/publicheader/oldapi/wizbus_types.h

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
INCLUDEPATH += $$PWD/publicheader/oldapi
INCLUDEPATH += $$PWD/private/PortToUserManager
INCLUDEPATH += $$PWD/private/global
INCLUDEPATH += $$PWD/third-party/include/binlog


