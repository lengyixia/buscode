INCLUDEPATH += $$PWD
INCLUDEPATH += $$PWD/third-party/include
INCLUDEPATH += $$PWD/third-party/include/fibexinclude
INCLUDEPATH += $$PWD/third-party/concurrentqueue
DEPENDPATH  += $$PWD


SOURCES += \
    $$PWD/private/CommiEngine/ienginecomm.cpp \
    $$PWD/private/CommiEngine/ienginecommprotocol.cpp \
    $$PWD/private/PortToUserManager/canport.cpp \
    $$PWD/private/PortToUserManager/ethernetport.cpp \
    $$PWD/private/PortToUserManager/flexrayport.cpp \
    $$PWD/private/PortToUserManager/linport.cpp \
    $$PWD/private/PortToUserManager/listensendport.cpp \
    $$PWD/private/PortToUserManager/multilistenport.cpp \
    $$PWD/private/PortToUserManager/portbasic.cpp \
    $$PWD/private/PortToUserManager/usermanager.cpp \
    $$PWD/private/global/factoryglobal.cpp \
    $$PWD/private/processmanager.cpp \
    $$PWD/private/CommiEngine/icommunication.cpp \
    $$PWD/private/utils.cpp \
    $$PWD/private/wizbus_basic.cpp \
    $$PWD/private/wizbus_basic_c++.cpp \
    $$PWD/private/wizbus_can.cpp \
    $$PWD/private/wizbus_devsetting.cpp \
    $$PWD/private/wizbus_flexray.cpp \
    $$PWD/private/wizbus_lin.cpp \
    $$PWD/third-party/e2ecrc/Crc.c \
    $$PWD/third-party/e2ecrc/Crc_8.c \
    $$PWD/third-party/e2ecrc/Crc_16.c \
    $$PWD/third-party/e2ecrc/Crc_32.c \
    $$PWD/third-party/e2ecrc/E2E.c \
    $$PWD/third-party/e2ecrc/E2E_P01.c \
    $$PWD/third-party/e2ecrc/E2E_P02.c

HEADERS += \
    $$PWD/private/CommiEngine/ienginecomm.h \
    $$PWD/private/CommiEngine/ienginecommprotocol.h \
    $$PWD/private/PortToUserManager/canport.h \
    $$PWD/private/PortToUserManager/ethernetport.h \
    $$PWD/private/PortToUserManager/flexrayport.h \
    $$PWD/private/PortToUserManager/linport.h \
    $$PWD/private/PortToUserManager/listensendport.h \
    $$PWD/private/PortToUserManager/multilistenport.h \
    $$PWD/private/PortToUserManager/portbasic.h \
    $$PWD/private/PortToUserManager/usermanager.h \
    $$PWD/private/global/GlobalDefine.h \
    $$PWD/private/global/factoryglobal.h \
    $$PWD/private/processmanager.h \
    $$PWD/private/singleton.h \
    $$PWD/private/utils.h \
    $$PWD/private/app_version.h \
    $$PWD/private/CommiEngine/icommunication.h \
    $$PWD/publicheader/wizbus_basic.h \
    $$PWD/publicheader/wizbus_basic_c++.h \
    $$PWD/publicheader/wizbus_can.h \
    $$PWD/publicheader/wizbus_devsetting.h \
    $$PWD/publicheader/wizbus_docan.h \
    $$PWD/publicheader/wizbus_dolin.h \
    $$PWD/publicheader/wizbus_error.h \
    $$PWD/publicheader/wizbus_flexray.h \
    $$PWD/publicheader/wizbus_lin.h \
    $$PWD/publicheader/wizbus_message.h \
    $$PWD/publicheader/wizbus_types.h \
    $$PWD/third-party/e2ecrc/Crc.h \
    $$PWD/third-party/e2ecrc/Crc_Cfg.h \
    $$PWD/third-party/e2ecrc/E2E.h \
    $$PWD/third-party/e2ecrc/E2E_P01.h \
    $$PWD/third-party/e2ecrc/E2E_P02.h \
    $$PWD/third-party/e2ecrc/MemMap.h \
    $$PWD/third-party/e2ecrc/Modules.h \
    $$PWD/third-party/e2ecrc/Platform_Types.h \
    $$PWD/third-party/e2ecrc/Std_Types.h


LIBS += -lws2_32 -lshell32

contains(QT_ARCH, i386) {
    LIBS += -L$$PWD/third-party/lib/x86/ -lbinlog
    message("x86");
} else {
    LIBS += -L$$PWD/third-party/lib/x64/ -lbinlog
    message("x64");
}
INCLUDEPATH += $$PWD/private
INCLUDEPATH += $$PWD/private/CommiEngine
INCLUDEPATH += $$PWD/private/CommVersionManager
INCLUDEPATH += $$PWD/publicheader
INCLUDEPATH += $$PWD/private/PortToUserManager
INCLUDEPATH += $$PWD/private/global

