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
