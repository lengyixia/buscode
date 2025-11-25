INCLUDEPATH += $$PWD
DEPENDPATH  += $$PWD


SOURCES += \
    $$PWD/private/WbDocan_Ext.cpp \
    $$PWD/private/wizbus_basic.cpp \
    $$PWD/private/wizbus_basic_c++.cpp \
    $$PWD/private/wizbus_can.cpp \
    $$PWD/private/wizbus_devsetting.cpp \
    $$PWD/private/wizbus_dolin.cpp \
    $$PWD/private/wizbus_ethernet.cpp \
    $$PWD/private/wizbus_flexray.cpp \
    $$PWD/private/wizbus_lin.cpp \

HEADERS += \
    $$PWD/private/app_version.h \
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

contains(QT_ARCH, i386){
        message("32-bit")
        PLAT= x86
    } else {
        message("64-bit")
        PLAT= x64
    }

INCLUDEPATH += $$PWD/publicheader

