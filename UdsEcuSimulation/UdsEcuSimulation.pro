QT       += core gui network

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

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
    CellEditorDialog.cpp \
    DaqEvent.cpp \
    DaqTreeModel.cpp \
    RequestMappingDialog.cpp \
    RequestMappingModel.cpp \
    RequestWidget.cpp \
    ResponseMappingDialog.cpp \
    ResponseWidget.cpp \
    aboutdialog.cpp \
    lasaLog.cpp \
    main.cpp \
    EcuWidget.cpp \
    reponsemodel.cpp\
    ResponseMappingModel.cpp


HEADERS += \
    CellEditorDialog.h \
    DaqEvent.h \
    DaqTreeModel.h \
    EcuWidget.h \
    RequestMappingDialog.h \
    RequestMappingModel.h \
    RequestWidget.h \
    ResponseMappingDialog.h \
    ResponseWidget.h \
    aboutdialog.h \
    app_version.h \
    lasaLog.h \
    reponsemodel.h\
    ResponseMappingModel.h

FORMS += \
    CellEditorDialog.ui \
    EcuWidget.ui \
    RequestMappingDialog.ui \
    RequestWidget.ui \
    ResponseMappingDialog.ui \
    ResponseWidget.ui

## Default rules for deployment.
#qnx: target.path = /tmp/$${TARGET}/bin
#else: unix:!android: target.path = /opt/$${TARGET}/bin
#!isEmpty(target.path): INSTALLS += target

include($$PWD/../common.pri)

win32: LIBS += -L$$APP_LIB_PATH/ -lwizbus_lib

INCLUDEPATH += $$PWD/../wizbuslib/publicheader
DEPENDPATH += $$PWD/../wizbuslib/publicheader



RESOURCES += \
    icons.qrc

win32: LIBS += -L$$PWD/'DyXcpSDK _Dll_V1.1.0/dll_x64/' -lDyXcplib

INCLUDEPATH += $$PWD/'DyXcpSDK _Dll_V1.1.0'
DEPENDPATH += $$PWD/'DyXcpSDK _Dll_V1.1.0'


#使用DEPLOY编译后拷贝文件
contains(CONFIG,build_for_deploy){
# 调用父项目的命令模板，用 eval 解析函数调用，传入子项目的参数（执行拷贝）
COPY_SRC=$$DESTDIR_TARGET
COPY_DST=$$DEST_COPY_DIR
eval(COPY_CMD = $$COPY_TEMPLATE($$COPY_SRC, $$COPY_DST))
# 编译后执行拷贝（或编译前，根据需求调整 QMAKE_PRE_LINK/QMAKE_POST_LINK）
QMAKE_POST_LINK += $$COPY_CMD
}
