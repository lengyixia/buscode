

TEMPLATE = lib
CONFIG += libqtdbc-buildlib

include(../../../appskeleton.pri)
include(libqtfibex.pri)
include(sorcefile.pri)

#CONFIG -= qt

TARGET = $$LIB_NAME

#CONFIG += debug_and_release build_all
CONFIG += skip_target_version_ext


DEFINES += F_NO_DEBUG
