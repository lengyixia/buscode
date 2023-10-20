include(../../../appskeleton.pri)


TEMPLATE = lib
CONFIG += pythonqt-buildlib

include(libpythonqt.pri)

TARGET = $$LIB_NAME

message(TARGET==:$$TARGET)

#CONFIG += debug_and_release build_all
CONFIG += skip_target_version_ext

