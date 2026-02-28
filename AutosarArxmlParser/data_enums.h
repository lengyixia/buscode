#ifndef DATA_ENUMS_H
#define DATA_ENUMS_H

#include <string>
#include <unordered_map>

namespace Autosar
{
enum class EnodingType
{
    SINT,
    UINT,
    FLOAT,
    UINT8_N_ISO_8859_1,
    UINT8_N_ISO_8859_2,
    UINT8_N_WINDOWS_1252,
    UINT8_N_UTF_8,
    UINT8_N_UCS_2,
    BOOLEAN,
    NONE
};

enum class CompuMethodCategory
{
    NONE,
    LINEAR,
    TEXTTABLE,
    SCALE_LINEAR,
    SCALE_LINEAR_AND_TEXTABLE,
    INDENTICAL,
    BITFIELD_TEXTTABLE
};

enum class DataType
{
    Legacy,
    NetworkRepresentationFromComSpec,
    Override,
    TransformingISignal,
    None
};

#undef OPAQUE

enum class ByteOrder
{
    MOST_SIGNIFICANT_BYTE_LAST,
    MOST_SIGNIFICANT_BYTE_FIRST,
    OPAQUE,
    NONE
};

enum class TransferProperty
{
    None,
    Pending,
    Triggered,
    TriggeredOnChange,
    TriggeredWithoutRepetition,
    TriggeredOnChangeWithoutRepetition
};

enum class PackingByteOrder
{

};

enum class SignalType
{
    Normal,
    CHECK_SUM,
    ALIVE_COUNTER
};

enum E2EProfile
{
    PROFILE_01, PROFILE_02, PROFILE_04, PROFILE_05, PROFILE_08, PROFILE_11, PROFILE_22, PROFILE_44
};

}

#endif // DATA_ENUMS_H

