QT -= gui
QT += xml

TEMPLATE = lib
DEFINES += WIZBUS_DATABASE_MANAGER_LIBRARY
TARGET = wizbus_database_manager

CONFIG += c++17
include($$PWD/../common.pri)
# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0


INCLUDEPATH += $$PWD   \
               $$PWD/publichead \
               $$PWD/include \
               $$PWD/private \

SOURCES += \
    private/CalcChecksum.cpp \
    private/dbcframes.cpp \
    private/fbframes.cpp \
    private/ldfframes.cpp \
    private/utils.cpp \
    wizbusDbMng.cpp

HEADERS += \
    private/CalcChecksum.h \
    private/dbcframes.h \
    private/fbframes.h \
    private/ldfframes.h \
    private/utils.h \
    publichead/wizbusDbMng.h

INCLUDEPATH += $$PWD/../libqtfibex/inc \
               $$PWD/../wizbuslib/publicheader \
               $$PWD/../libqtdbc/inc \
               $$PWD/../libqtldf/inc \
               $$PWD/../ArxmlLib \


LIBS += -L$$lib_out_dir \
        -llibqtfibex   \
        -llibqtdbc \
        -llibQtLdf \
        -lArxmlLib





