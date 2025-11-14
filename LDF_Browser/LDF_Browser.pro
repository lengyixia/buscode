#-------------------------------------------------
#
# Project created by QtCreator 2021-06-02T16:08:46
#
#-------------------------------------------------

QT       += core gui

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

TARGET = LDF_Browser
TEMPLATE = app

# The following define makes your compiler emit warnings if you use
# any feature of Qt which has been marked as deprecated (the exact warnings
# depend on your compiler). Please consult the documentation of the
# deprecated API in order to know how to port your code away from it.
DEFINES += QT_DEPRECATED_WARNINGS

# You can also make your code fail to compile if you use deprecated APIs.
# In order to do so, uncomment the following line.
# You can also select to disable deprecated APIs only up to a certain version of Qt.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0


SOURCES += \
        src/main.cpp \
         src/mainwindow.cpp \
     src/File.cpp \
    DialogScheduleTable.cpp

HEADERS += \
        inc/mainwindow.h \
    inc/Nodes.h \
    inc/signalLDF.h \
    inc/SignalsLDF.h \
    inc/message.h \
    inc/Messages.h \
    inc/eventtriggeredframe.h \
    inc/EventTriggeredFrames.h \
    inc/File.h \
    inc/LinVersion.h \
    inc/NodeAttributes.h \
    inc/nodeattribute.h \
    inc/ScheduleTables.h \
    inc/ConfigSched.h \
    inc/AssignIDRange.h \
    inc/ConditionalChangeNAD.h \
    inc/DataDump.h \
    inc/SaveConfig.h \
    inc/AssignID.h \
    inc/FreeFormat.h \
    inc/OtherSched.h \
    inc/AssignNAD.h \
    inc/SignalGroups.h \
    inc/signalGroup.h \
    inc/signalEncodingType.h \
    inc/SignalEncodingTypes.h \
    inc/physicalValue.h \
    inc/SignalRepresentation.h \
    inc/LDF.h \
    inc/Nodes.h \
    DialogScheduleTable.h

FORMS += \
        ui/mainwindow.ui \
    DialogScheduleTable.ui

RESOURCES += \
    resources/resources.qrc

include(../common.pri)

#使用DEPLOY编译后拷贝文件
contains(CONFIG,build_for_deploy){
# 调用父项目的命令模板，用 eval 解析函数调用，传入子项目的参数（执行拷贝）
COPY_SRC=$$DESTDIR_TARGET
COPY_DST=$$DEST_COPY_DIR
eval(COPY_CMD = $$COPY_TEMPLATE($$COPY_SRC, $$COPY_DST))
# 编译后执行拷贝（或编译前，根据需求调整 QMAKE_PRE_LINK/QMAKE_POST_LINK）
QMAKE_POST_LINK += $$COPY_CMD
}
