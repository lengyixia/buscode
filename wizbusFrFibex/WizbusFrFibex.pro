QT -= gui
QT += xml

TEMPLATE = lib
DEFINES += WIZBUS_LIBRARY
TARGET = wizbu_frfibex_lib

CONFIG += c++17

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    private/fibex/fbframes.cpp \
    private/fibex/totalmessages.cpp \
    private/utils.cpp \
    wizbusfrfibex.cpp

HEADERS += \
    private/fibex/fbframes.h \
    private/fibex/froperator.h \
    private/fibex/totalmessages.h \
    private/singleton.h \
    private/utils.h \
    wizbusfrfibex.h

# Default rules for deployment.
unix {
    target.path = /usr/lib
}
!isEmpty(target.path): INSTALLS += target

win32:CONFIG(release, debug|release): LIBS += -L$$PWD/lib/x86/release/ -llibQtFibex
else:win32:CONFIG(debug, debug|release): LIBS += -L$$PWD/lib/x86/debug/ -llibQtFibex

INCLUDEPATH += $$PWD/include/fibexinclude
DEPENDPATH += $$PWD/include/fibexinclude

INCLUDEPATH += $$PWD/private/fibex
INCLUDEPATH += $$PWD/private


win32:CONFIG(release, debug|release): LIBS += -L$$PWD/../build-wizbuslib-Desktop_Qt_5_14_2_MinGW_32_bit-Debug/release/ -lwizbus_lib
else:win32:CONFIG(debug, debug|release): LIBS += -L$$PWD/../build-wizbuslib-Desktop_Qt_5_14_2_MinGW_32_bit-Debug/debug/ -lwizbus_lib

INCLUDEPATH += $$PWD/../wizbuslib/publicheader
DEPENDPATH += $$PWD/../wizbuslib/publicheader

include($$PWD/../common.pri)

