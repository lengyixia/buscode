QT       += core gui

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    FrMsgEditor.cpp \
    FrTableHorizontalHeader.cpp \
    MsgEditorItem.cpp \
    Project.cpp \
    SettingDialog.cpp \
    TableHorizontalHeader.cpp \
    main.cpp \
    widget.cpp

HEADERS += \
    AppSingleton.h \
    FrMsgEditor.h \
    FrTableHorizontalHeader.h \
    MsgEditorItem.h \
    MyType.h \
    Project.h \
    SettingDialog.h \
    TableHorizontalHeader.h \
    widget.h

FORMS += \
    FrMsgEditor.ui \
    FrTableHorizontalHeader.ui \
    MsgEditorItem.ui \
    SettingDialog.ui \
    TableHorizontalHeader.ui \
    widget.ui

## Default rules for deployment.
#qnx: target.path = /tmp/$${TARGET}/bin
#else: unix:!android: target.path = /opt/$${TARGET}/bin
#!isEmpty(target.path): INSTALLS += target


#win32:CONFIG(release, debug|release): LIBS += -L$$PWD/lib/release/ -lwizbus_lib
#else:win32:CONFIG(debug, debug|release): LIBS += -L$$PWD/lib/debug/ -lwizbus_lib

#INCLUDEPATH += $$PWD/lib/include
#DEPENDPATH += $$PWD/lib/include

win32: LIBS += -L$$PWD/../../make-out/x64/release/bin/ -lwizbus_lib

INCLUDEPATH += $$PWD/../wizbuslib/publicheader
DEPENDPATH += $$PWD/../wizbuslib/publicheader

include($$PWD/../common.pri)
