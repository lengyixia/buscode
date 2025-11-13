QT -= gui core

TEMPLATE = lib
DEFINES += SOMEIPFORDY_LIBRARY

CONFIG += c++17

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    private/CommunicationEndPoint.cpp \
    private/comwithiengine/ienginecomm.cpp \
    private/comwithiengine/ienginecommprotocol.cpp \
    private/datastream.cpp \
    private/dysomeip.cpp \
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
    public/SomeIpDefine.h \
    private/someipsd.h \
    public/SomeipForDy_global.h \
    public/arxmldefine.h \
    public/dysomeip.h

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
               $$PWD/../wizbuslib/publicheader

#使用DEPLOY编译后拷贝文件
contains(CONFIG,build_for_deploy){
# 调用父项目的命令模板，用 eval 解析函数调用，传入子项目的参数（执行拷贝）
COPY_SRC=$$DESTDIR_TARGET
COPY_DST=$$DEST_COPY_DIR
eval(COPY_CMD = $$COPY_TEMPLATE($$COPY_SRC, $$COPY_DST))
# 编译后执行拷贝（或编译前，根据需求调整 QMAKE_PRE_LINK/QMAKE_POST_LINK）
QMAKE_POST_LINK += $$COPY_CMD
}
