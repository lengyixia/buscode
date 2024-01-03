QT -= gui
QT += xml

TEMPLATE = lib
DEFINES += WIZBUS_LIBRARY
TARGET = wizbu_frfibex_lib

CONFIG += c++17

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0


INCLUDEPATH += $$PWD   \
               $$PWD/publichead \
               $$PWD/include \
               $$PWD/private \

SOURCES += \
    private/fbframes.cpp \
    private/totalmessages.cpp \
    private/utils.cpp \
    wizbusfrfibex.cpp

HEADERS += \
    private/fbframes.h \
    private/froperator.h \
    private/totalmessages.h \
    private/utils.h \
    publichead/FrFixbexType.h \
    publichead/wizbusfrfibex.h

INCLUDEPATH += $$PWD/../libqtfibex/inc \
               $$PWD/../wizbuslib/publicheader \
               $$PWD/../wizbuslib/private/PortToUserManager \
               $$PWD/../wizbuslib/private/global \
               $$PWD/../wizbuslib/third-party/concurrentqueue \



# Default rules for deployment.
unix {
    target.path = /usr/lib
}
!isEmpty(target.path): INSTALLS += target

include($$PWD/../common.pri)

LIBS += -L$$lib_out_dir \
        -lwizbus_lib    \
        -llibqtfibex   \





