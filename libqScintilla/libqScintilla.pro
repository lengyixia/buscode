

TEMPLATE = lib
CONFIG += libqScintilla-buildlib

include($$PWD/libqScintilla.pri)
include($$PWD/../common.pri)

CONFIG += debug_and_release build_all
CONFIG += skip_target_version_ext
