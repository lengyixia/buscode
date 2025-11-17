QT -= gui core

TEMPLATE = lib
DEFINES += SOMEIPFORDY_LIBRARY

CONFIG += c++17

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    private/CommunicationEndPoint.cpp \
    private/SDeviceSomeip.cpp \
    private/comwithiengine/ienginecomm.cpp \
    private/comwithiengine/ienginecommprotocol.cpp \
    private/datastream.cpp \
    private/someipmanager.cpp \
    private/someipmessagehead.cpp \
    private/someipsd.cpp

HEADERS += \
    ../wizbuslib/publicheader/wizbus_eth_data.h \
    SomeipForDy_global.h \
    private/CommunicationEndPoint.h \
    private/SomeipRawDataParsed.h \
    private/comwithiengine/ienginecomm.h \
    private/comwithiengine/ienginecommprotocol.h \
    private/datastream.h \
    private/someipmanager.h \
    private/someipmessagehead.h \
    public/ErrorDefine.h \
    public/SDevSomeip_global.h \
    public/SDeviceSomeip.h \
    public/SomeIpDefine.h \
    private/someipsd.h \
    public/etharxmldefine.h

# Default rules for deployment.
unix {
    target.path = /usr/lib
}
!isEmpty(target.path): INSTALLS += target

INCLUDEPATH += $$PWD/public \
               $$PWD/private \

/#windows系统网络通信相关库
LIBS += -lws2_32 \
        -liphlpapi

include(../common.pri)
LIBS += -L$$lib_out_dir \
        -lEthernetArxmlParser      \

INCLUDEPATH += $$PWD/../EthernetArxmlParser \
               $$PWD/../SDeviceLib/publicheader

INCLUDEPATH += $$(XML2_INCLUDE)
