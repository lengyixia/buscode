TEMPLATE = lib

QT += xml

CONFIG += libqtdbc-buildlib

include(source.pri)

DEFINES += SUPPORT_NETWORK_SIGNAL

include($$PWD/../common.pri)
