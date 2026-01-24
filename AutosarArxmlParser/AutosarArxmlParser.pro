QT       += core gui
TEMPLATE = lib
DEFINES += AUTOSAR_ARXML_LIBRARY

CONFIG += c++17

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
    Utility.cpp \
    autosararxmlhandle.cpp \
    autosararxmllib.cpp \
    public_functions.cpp

HEADERS += \
    Utility.h \
    autosararxmlLib_global.h \
    autosararxmlhandle.h \
    autosararxmllib.h \
    data_enums.h \
    data_structures.h \
    public_functions.h \
    return_value_defs.h

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

include(../common.pri)

INCLUDEPATH += $$PWD/../DeBusComLib/publicheader
win32{

INCLUDEPATH += $$(XML2_INCLUDE)
INCLUDEPATH += $$(TMP_INCLUDE)

LIBS += -L$$(XML2_LIB)\\$${cpubit} \
        -llibxml2-16 \

LIBS += -L$$(GZLIB)\\$${cpubit} \
        -lzlib1

LIBS += -L$$(ICONVLIB)\\$${cpubit} \
        -llibiconv-2
}

unix{
LIBXM2INLCUDEPATH = /opt/desktop/libxml2/include/libxml2
LIBXML2LIBDIR= /opt/libxml2/lib
contains(QT_ARCH,arm|arm64){
LIBXML2LIBDIR= /opt/aarch64/libxml2/lib
LIBXM2INLCUDEPATH = /opt/aarch64/libxml2/include/libxml2
}

INCLUDEPATH += $${LIBXM2INLCUDEPATH} \

LIBS += -L$${LIBXML2LIBDIR} -lxml2

}


