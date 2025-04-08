QT       += core gui

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++11

# The following define makes your compiler emit warnings if you use
# any Qt feature that has been marked deprecated (the exact warnings
# depend on your compiler). Please consult the documentation of the
# deprecated API in order to know how to port your code away from it.
DEFINES += QT_DEPRECATED_WARNINGS

# You can also make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
# You can also select to disable deprecated APIs only up to a certain version of Qt.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    main.cpp \
    mainwindow.cpp \
    show.cpp

HEADERS += \
    mainwindow.h \
    show.h

FORMS += \
    mainwindow.ui

include(../common.pri)

INCLUDEPATH += $(XML2_INCLUDE)
LIBS += -L$(XML2_LIB) \
        -llibxml2 \


LIBS +=   -lws2_32 \


LIBS += -L$(GZLIB) \
        -llibz

LIBS += -L$(ICONVLIB) \
        -llibiconv

LIBS += -L$${lib_out_dir} \
        -lSomeipForDy \
        -llibArxml \


INCLUDEPATH += $$PWD/../SomeipForDy/public \

win32:CONFIG(release, debug|release): LIBS += -L$$PWD/../make-out/x64/debug/bin/ -lSomeipForDy
else:win32:CONFIG(debug, debug|release): LIBS += -L$$PWD/../make-out/x64/debug/bin/ -lSomeipForDy
else:unix: LIBS += -L$$PWD/../make-out/x64/debug/bin/ -lSomeipForDy

INCLUDEPATH += $$PWD/../make-out/x64/debug/bin
DEPENDPATH += $$PWD/../make-out/x64/debug/bin

