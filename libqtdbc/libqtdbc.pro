TEMPLATE = lib

QT += xml

CONFIG += libqtdbc-buildlib

include(source.pri)

DEFINES += F_NO_DEBUG

include($$PWD/../common.pri)
