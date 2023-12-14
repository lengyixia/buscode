INCLUDEPATH += $$PWD
DEPENDPATH += $$PWD

HEADERS += \
    $$PWD/src/ArxmlParser.h \
    $$PWD/src/Attribute.h \
    $$PWD/src/AttributeDefinition.h \
    $$PWD/src/AttributeValueType.h \
    $$PWD/src/BitTiming.h \
    $$PWD/src/ByteOrder.h \
    $$PWD/src/DBC.h \
    $$PWD/src/DBCHelper.h \
    $$PWD/src/DbcHandle.h \
    $$PWD/src/EnvironmentVariable.h \
    $$PWD/src/ExtendedMultiplexor.h \
    $$PWD/src/File.h \
    $$PWD/src/Message.h \
    $$PWD/src/Network.h \
    $$PWD/src/Node.h \
    $$PWD/src/SignalDbc.h \
    $$PWD/src/SignalGroup.h \
    $$PWD/src/Status.h \
    $$PWD/src/Utility.h \
    $$PWD/src/ValueDescriptions.h \
    $$PWD/src/ValueTable.h \
    $$PWD/src/ValueType.h \
    $$PWD/src/libqtdbc_global.h \
    $$PWD/src/pdu.h \
    $$PWD/src/platform.h \
    $$PWD/src/vector_dbc_export.h

SOURCES += \
    $$PWD/src/ArxmlParser.cpp \
    $$PWD/src/Attribute.cpp \
    $$PWD/src/AttributeDefinition.cpp \
    $$PWD/src/DBCHelper.cpp \
    $$PWD/src/DbcHandle.cpp \
    $$PWD/src/File.cpp \
    $$PWD/src/Message.cpp \
    $$PWD/src/Network.cpp \
    $$PWD/src/Node.cpp \
    $$PWD/src/Signal.cpp \
    $$PWD/src/SignalGroup.cpp \
    $$PWD/src/Utility.cpp \
    $$PWD/src/pdu.cpp

