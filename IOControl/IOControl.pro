QT       += core gui printsupport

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
    analoginput.cpp \
    analoginputgraphic.cpp \
    analoginputgraphicinstant.cpp \
    analogoutparmo.cpp \
    bufferedanalogoutputgraphic.cpp \
    configframe.cpp \
    configframemodel.cpp \
    configsignal.cpp \
    configsignalmodel.cpp \
    customyticker.cpp \
    digitaliosettings.cpp \
    editframedialog.cpp \
    editsignaldialog.cpp \
    ioconfigpage.cpp \
    iodeviceinfo.cpp \
    iomapping.cpp \
    main.cpp \
    mainwindow.cpp \
    messagesettings.cpp \
    signalframelayout.cpp \
    signalsettings.cpp

HEADERS += \
    analoginput.h \
    analoginputgraphic.h \
    analoginputgraphicinstant.h \
    analogoutparmo.h \
    bufferedanalogoutputgraphic.h \
    configframe.h \
    configframemodel.h \
    configsignal.h \
    configsignalmodel.h \
    customyticker.h \
    digitaliosettings.h \
    editframedialog.h \
    editsignaldialog.h \
    ioconfigpage.h \
    iodeviceinfo.h \
    iomapping.h \
    mainwindow.h \
    messagesettings.h \
    signalframelayout.h \
    signalsettings.h

FORMS += \
    analoginput.ui \
    analoginputgraphic.ui \
    analoginputgraphicinstant.ui \
    analogoutparmo.ui \
    bufferedanalogoutputgraphic.ui \
    digitaliosettings.ui \
    editframedialog.ui \
    editsignaldialog.ui \
    ioconfigpage.ui \
    iomapping.ui \
    mainwindow.ui \
    messagesettings.ui \
    signalframelayout.ui \
    signalsettings.ui

INCLUDEPATH += $$PWD/libqcustomplot
include($$PWD/libqcustomplot/libqcustomplot.pri)
include($$PWD/../common.pri)

INCLUDEPATH += $$PWD/../DeBusComLib/publicheader
LIBS += -L$$lib_out_dir \
        -lDeBusComLib    \

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

DISTFILES +=

RESOURCES += \
    Icon.qrc
