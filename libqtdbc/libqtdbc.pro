TEMPLATE = lib

# QT += xml

CONFIG += libqtdbc-buildlib
CONFIG += c++17

include(source.pri)

DEFINES += F_NO_DEBUG

include($$PWD/../common.pri)

HEADERS += \
    inc/canArxmlParser/autosararxmlparser.h

SOURCES += \
    inc/canArxmlParser/autosararxmlparser.cpp

INCLUDEPATH += $$(XML2_INCLUDE)

LIBS += -L$$(XML2_LIB) \
        -llibxml2-2 \

LIBS +=   -lws2_32 \

LIBS += -L$$(GZLIB) \
        -lzlib1

LIBS += -L$$(ICONVLIB) \
        -llibiconv-2
