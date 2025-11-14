TEMPLATE = lib

# QT += xml

QT -= gui

CONFIG += libqtdbc-buildlib
CONFIG += c++17

include(source.pri)

DEFINES += F_NO_DEBUG

include($$PWD/../common.pri)


# @date: 2025.09.28 change by mahg
# @brief:Arm版本先不使用arxml

contains(QT_ARCH,arm|arm64){
DEFINES += BUILD_FOR_ARM
}
else{
#@date: 2025.11.03 change by name
#@brief:ARXML功能解析功能单独做了一个库，这里不用了
# HEADERS += \
#     inc/canArxmlParser/autosararxmlparser.h

# SOURCES += \
#     inc/canArxmlParser/autosararxmlparser.cpp

# INCLUDEPATH += $$(XML2_INCLUDE)

# LIBS += -L$$(XML2_LIB) \
#         -llibxml2-2 \

# LIBS +=   -lws2_32 \

# LIBS += -L$$(GZLIB) \
#         -lzlib1

# LIBS += -L$$(ICONVLIB) \
#         -llibiconv-2

}

#使用DEPLOY编译后拷贝文件
contains(CONFIG,build_for_deploy){
# 调用父项目的命令模板，用 eval 解析函数调用，传入子项目的参数（执行拷贝）
COPY_SRC=$$DESTDIR_TARGET
COPY_DST=$$DEST_COPY_DIR
eval(COPY_CMD = $$COPY_TEMPLATE($$COPY_SRC, $$COPY_DST))
# 编译后执行拷贝（或编译前，根据需求调整 QMAKE_PRE_LINK/QMAKE_POST_LINK）
QMAKE_POST_LINK += $$COPY_CMD
}
