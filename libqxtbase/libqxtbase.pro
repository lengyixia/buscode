
TEMPLATE = lib
CONFIG += libqxtbase-buildlib

include(libqxtbase.pri)
include($$PWD/../common.pri)

#CONFIG += debug_and_release build_all
CONFIG += skip_target_version_ext
