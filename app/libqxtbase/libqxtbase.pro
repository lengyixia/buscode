include(../../../appskeleton.pri)

TEMPLATE = lib
CONFIG += libqxtbase-buildlib

include(libqxtbase.pri)

TARGET = $$LIB_NAME

    SOURCES += \
        $$LIB_SRCPATH/krecursivefilterproxymodel.cpp \
        $$LIB_SRCPATH/qtcassert.cpp \
        $$LIB_SRCPATH/utils.cpp

    HEADERS += \
        $$LIB_SRCPATH/krecursivefilterproxymodel.h \
        $$LIB_SRCPATH/krecursivefilterproxymodel_p.h \
        $$LIB_SRCPATH/qtcassert.h \
        $$LIB_SRCPATH/utils.h

#CONFIG += debug_and_release build_all
CONFIG += skip_target_version_ext
