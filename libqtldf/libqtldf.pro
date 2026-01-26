TEMPLATE = lib
CONFIG += libqtldf-buildlib


QT -= gui

include(libqtldf.pri)

TARGET = $$LIB_NAME


SOURCES += \
        $$LIB_SRCPATH/inc/LdfHandle.cpp \
        $$LIB_SRCPATH/inc/LdfFile.cpp \
        $$LIB_SRCPATH/inc/LdfFrame.cpp \
        $$LIB_SRCPATH/inc/LdfNetwork.cpp \
        $$LIB_SRCPATH/inc/LdfNode.cpp \
        $$LIB_SRCPATH/inc/LdfSigEncodingRule.cpp \
        $$LIB_SRCPATH/inc/LdfSignal.cpp \
        $$LIB_SRCPATH/inc/LdfConstants.cpp \
        $$LIB_SRCPATH/inc/MyUtility.cpp \
        $$LIB_SRCPATH/inc/LdfScheduleTable.cpp

HEADERS += \
        $$LIB_SRCPATH/inc/libqtldf_global.h \
        $$LIB_SRCPATH/inc/vector_ldf_export.h \
        $$LIB_SRCPATH/inc/LdfHandle.h \
        $$LIB_SRCPATH/inc/LdfFile.h \
        $$LIB_SRCPATH/inc/LdfFrame.h \
        $$LIB_SRCPATH/inc/LdfNetwork.h \
        $$LIB_SRCPATH/inc/LdfNode.h \
        $$LIB_SRCPATH/inc/LdfSigEncodingRule.h \
        $$LIB_SRCPATH/inc/LdfSignal.h \
        $$LIB_SRCPATH/inc/LdfTypes.h \
        $$LIB_SRCPATH/inc/platform.h \
        $$LIB_SRCPATH/inc/LdfConstants.h \
        $$LIB_SRCPATH/inc/MyUtility.h \
        $$LIB_SRCPATH/inc/LdfScheduleTable.h



include($$PWD/../common.pri)

#CONFIG += debug_and_release build_all
CONFIG += skip_target_version_ext

#使用DEPLOY编译后拷贝文件
contains(CONFIG,build_for_deploy){
# 调用父项目的命令模板，用 eval 解析函数调用，传入子项目的参数（执行拷贝）
COPY_SRC=$$DESTDIR_TARGET
COPY_DST=$$DEST_COPY_DIR
eval(COPY_CMD = $$COPY_TEMPLATE($$COPY_SRC, $$COPY_DST))
# 编译后执行拷贝（或编译前，根据需求调整 QMAKE_PRE_LINK/QMAKE_POST_LINK）
QMAKE_POST_LINK += $$COPY_CMD
}
