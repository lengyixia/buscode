INCLUDEPATH += $$PWD
DEPENDPATH += $$PWD

LIBS += -L$$PWD -lwizbus_lib

HEADERS += \
    $$PWD/icommdefine.h \
    $$PWD/wizbus_basic.h \
    $$PWD/wizbus_basic_c++.h \
    $$PWD/wizbus_can.h \
    $$PWD/wizbus_device.h \
    $$PWD/wizbus_devsetting.h \
    $$PWD/wizbus_docan.h \
    $$PWD/wizbus_error.h \
    $$PWD/wizbus_flexray.h \
    $$PWD/wizbus_lin.h \
    $$PWD/wizbus_message.h \
    $$PWD/wizbus_types.h


