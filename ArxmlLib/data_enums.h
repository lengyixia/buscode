#ifndef DATA_ENUMS_H
#define DATA_ENUMS_H

#include <string>
#include <unordered_map>

namespace Autosar
{
enum EnodingType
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
    UNKNOW
};

EnodingType encodeingTypeFromStringToEnum(std::string type);

enum CompuMethodCategory
{
    NONE,
    LINEAR,
    TEXTTABLE,
    SCALE_LINEAR,
    SCALE_LINEAR_AND_TEXTABLE
};

CompuMethodCategory compuMethodCategoryFromStringToEnum(std::string type);

}

#endif // DATA_ENUMS_H
