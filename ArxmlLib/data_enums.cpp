#include "data_enums.h"

Autosar::EnodingType Autosar::encodeingTypeFromStringToEnum(std::string type)
{
    const std::unordered_map<std::string, EnodingType> stringToDataType=
    {
        {"SINT", EnodingType::SINT},
        {"UINT", EnodingType::UINT},
        {"FLOAT", EnodingType::FLOAT},
        {"UINT8_N_ISO_8859_1", EnodingType::UINT8_N_ISO_8859_1},
        {"UINT8_N_ISO_8859_2", EnodingType::UINT8_N_ISO_8859_2},
        {"UINT8_N_WINDOWS_1252", EnodingType::UINT8_N_WINDOWS_1252},
        {"UINT8_N_UTF_8", EnodingType::UINT8_N_UTF_8},
        {"UINT8_N_UCS_2", EnodingType::UINT8_N_UCS_2},
        {"BOOLEAN", EnodingType::BOOLEAN}
    };
    if(stringToDataType.find(type)!=stringToDataType.end())
        return stringToDataType.at(type);
    return EnodingType::UNKNOW;
}

Autosar::CompuMethodCategory Autosar::compuMethodCategoryFromStringToEnum(std::string type)
{
    const std::unordered_map<std::string, CompuMethodCategory> stringToDataType=
    {
        {"LINEAR", CompuMethodCategory::LINEAR},
        {"TEXTTABLE", CompuMethodCategory::TEXTTABLE},
        {"SCALE_LINEAR", CompuMethodCategory::SCALE_LINEAR},
        {"SCALE_LINEAR_AND_TEXTABLE", CompuMethodCategory::SCALE_LINEAR_AND_TEXTABLE}
    };
    if(stringToDataType.find(type)!=stringToDataType.end())
        return stringToDataType.at(type);
    return CompuMethodCategory::NONE;
}
