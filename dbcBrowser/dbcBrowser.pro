
TARGET = dbc_browser
TEMPLATE = app

include(src/dbcBrowser.pri)
include(../common.pri)

LIBS += -L$$lib_out_dir \
        -llibqtdbc      \
        -llibqxtbase    \

INCLUDEPATH += $$PWD/../libqtdbc/inc
INCLUDEPATH += $$PWD/../libqxtbase
