TEMPLATE = lib

# QT += xml

CONFIG += libqtdbc-buildlib
CONFIG += c++17

include(source.pri)

DEFINES += F_NO_DEBUG

include($$PWD/../common.pri)
