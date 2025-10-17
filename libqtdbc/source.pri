SOURCES += \
    ./src/DbcHandle.cpp \
    ./src/DbcFile.cpp \
    ./src/Network.cpp \
    ./src/Node.cpp \
    ./src/Message.cpp \
    ./src/SignalDbc.cpp \
    ./src/AttributeDefinition.cpp \
    ./src/Attribute.cpp \
    ./src/SignalGroup.cpp \
    ./src/Utility.cpp \
    ./src/DBCHelper.cpp \
    # ./src/ArxmlParser.cpp \
    ./src/pdu.cpp

HEADERS += \
    #./libqtdbc_global.h\
    #./Attribute.h \
    #./AttributeDefinition.h \
    #./AttributeValueType.h \
    ./inc/BitTiming.h \
    ./inc/ByteOrder.h \
    ./inc/DbcHandle.h \
    ./inc/EnvironmentVariable.h \
    ./inc/ExtendedMultiplexor.h \
    ./inc/DbcFile.h \
    ./inc/Message.h \
    ./inc/Network.h \
    ./inc/Node.h \
    ./inc/platform.h \
    ./inc/SignalDbc.h \
    ./inc/SignalGroup.h \
    ./inc/Status.h \
    ./inc/Utility.h \
    ./inc/ValueDescriptions.h \
    ./inc/ValueTable.h \
    ./inc/ValueType.h \
    ./inc/vector_dbc_export.h \
    ./inc/DBCHelper.h \
    # ./inc/ArxmlParser.h \
    ./inc/pdu.h


INCLUDEPATH += $$PWD/inc
