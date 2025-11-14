QT -= gui
QT += xml

TEMPLATE = lib
DEFINES += WIZBUS_DATABASE_MANAGER_LIBRARY
TARGET = wizbus_database_manager

CONFIG += c++17
include($$PWD/../common.pri)
# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0


INCLUDEPATH += $$PWD   \
               $$PWD/publichead \
               $$PWD/include \
               $$PWD/private \

SOURCES += \
    private/CalcChecksum.cpp \
    private/dbcframes.cpp \
    private/fbframes.cpp \
    private/ldfframes.cpp \
    private/utils.cpp \
    wizbusDbMng.cpp

HEADERS += \
    private/CalcChecksum.h \
    private/dbcframes.h \
    private/fbframes.h \
    private/ldfframes.h \
    private/utils.h \
    publichead/wizbusDbMng.h

INCLUDEPATH += $$PWD/../libqtfibex/inc \
               $$PWD/../wizbuslib/publicheader \
               $$PWD/../libqtdbc/inc \
               $$PWD/../libqtldf/inc \
               $$PWD/../AutosarArxmlParser \


LIBS += -L$$lib_out_dir \
        -llibqtfibex   \
        -llibqtdbc \
        -llibQtLdf \
        -lAutosarArxmlParser

#使用DEPLOY编译后拷贝文件
contains(CONFIG,build_for_deploy){
# 调用父项目的命令模板，用 eval 解析函数调用，传入子项目的参数（执行拷贝）
COPY_SRC=$$DESTDIR_TARGET
COPY_DST=$$DEST_COPY_DIR
eval(COPY_CMD = $$COPY_TEMPLATE($$COPY_SRC, $$COPY_DST))
# 编译后执行拷贝（或编译前，根据需求调整 QMAKE_PRE_LINK/QMAKE_POST_LINK）
QMAKE_POST_LINK += $$COPY_CMD
}



