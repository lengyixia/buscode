CONFIG *= qt
QT *= core

#DEFINES += QTCSV_STATIC_LIB
DEFINES += NOTIFY_SUPPORT
#!contains(DEFINES, QTCSV_LIBRARY): DEFINES += QTCSV_MAKE_LIB

INCLUDEPATH += $$PWD/include \
               $$PWD
SOURCES += \
    $$PWD/sources/writer.cpp \
    $$PWD/sources/variantdata.cpp \
    $$PWD/sources/stringdata.cpp \
    $$PWD/sources/reader.cpp \
    $$PWD/sources/contentiterator.cpp \
    $$PWD/sources/notifier.cpp

HEADERS += \
    $$PWD/include/qtcsv/qtcsv_global.h \
    $$PWD/include/qtcsv/writer.h \
    $$PWD/include/qtcsv/variantdata.h \
    $$PWD/include/qtcsv/stringdata.h \
    $$PWD/include/qtcsv/reader.h \
    $$PWD/include/qtcsv/abstractdata.h \
    $$PWD/sources/filechecker.h \
    $$PWD/sources/contentiterator.h \
    $$PWD/sources/symbols.h \
    $$PWD/include/qtcsv/notifier.h
