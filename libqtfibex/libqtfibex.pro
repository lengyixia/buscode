

TEMPLATE = lib
CONFIG += libqtdbc-buildlib

QT -= gui
include(libqtfibex.pri)
include(sorcefile.pri)
include($$PWD/../common.pri)


#CONFIG += debug_and_release build_all
CONFIG += skip_target_version_ext


DEFINES += F_NO_DEBUG

HEADERS +=

SOURCES +=
