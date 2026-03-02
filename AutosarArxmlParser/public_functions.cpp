#include "public_functions.h"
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
    return EnodingType::NONE;
}

Autosar::CompuMethodCategory Autosar::compuMethodCategoryFromStringToEnum(std::string type)
{
    const std::unordered_map<std::string, CompuMethodCategory> stringToDataType=
    {
        {"LINEAR", CompuMethodCategory::LINEAR},
        {"TEXTTABLE", CompuMethodCategory::TEXTTABLE},
        {"SCALE_LINEAR", CompuMethodCategory::SCALE_LINEAR},
        {"SCALE_LINEAR_AND_TEXTTABLE", CompuMethodCategory::SCALE_LINEAR_AND_TEXTABLE},
        {"IDENTICAL", CompuMethodCategory::INDENTICAL},
        {"BITFIELD_TEXTTABLE", CompuMethodCategory::BITFIELD_TEXTTABLE}
    };
    if(stringToDataType.find(type)!=stringToDataType.end())
        return stringToDataType.at(type);
    return CompuMethodCategory::NONE;
}

std::string Autosar::encodeingTypeFromEnumToString(EnodingType type)
{
    const std::unordered_map<EnodingType, std::string> stringToDataType=
    {
        {EnodingType::SINT, "SINT"},
        {EnodingType::UINT, "UINT"},
        {EnodingType::UINT8_N_ISO_8859_1, "UINT8_N_ISO_8859_1"},
        {EnodingType::UINT8_N_ISO_8859_2, "UINT8_N_ISO_8859_2"},
        {EnodingType::UINT8_N_WINDOWS_1252, "UINT8_N_WINDOWS_1252"},
        {EnodingType::UINT8_N_UTF_8, "UINT8_N_UTF_8"},
        {EnodingType::UINT8_N_UCS_2, "UINT8_N_UCS_2"},
        {EnodingType::BOOLEAN, "BOOLEAN"},
        {EnodingType::NONE,"NONE"}
    };
    if(stringToDataType.find(type)!=stringToDataType.end())
        return stringToDataType.at(type);
    return "ERROR";
}

std::string Autosar::compuMethodCategoryFromEnumToString(Autosar::CompuMethodCategory type)
{
    const std::unordered_map<CompuMethodCategory, std::string> stringToDataType=
    {
        {CompuMethodCategory::LINEAR, "LINEAR"},
        {CompuMethodCategory::TEXTTABLE, "TEXTTABLE"},
        {CompuMethodCategory::SCALE_LINEAR, "SCALE_LINEAR"},
        {CompuMethodCategory::SCALE_LINEAR_AND_TEXTABLE, "SCALE_LINEAR_AND_TEXTTABLE"},
        {CompuMethodCategory::INDENTICAL, "INDENTICAL"},
        {CompuMethodCategory::BITFIELD_TEXTTABLE,"BITFIELD_TEXTTABLE"}

    };
    if(stringToDataType.find(type)!=stringToDataType.end())
        return stringToDataType.at(type);
    return "NONE";
}

Autosar::DataType Autosar::dataTypeFromStringToEnum(std::string type)
{

    const std::unordered_map<std::string, DataType> stringToDataType=
    {
        {"Legacy", DataType::Legacy},
        {"NetworkRepresentationFromComSpec", DataType::NetworkRepresentationFromComSpec},
        {"Override", DataType::Override},
        {"TransformingISignal", DataType::TransformingISignal}
    };
    if(stringToDataType.find(type)!=stringToDataType.end())
        return stringToDataType.at(type);
    return DataType::None;
}

std::string Autosar::dataTypeFromEnumToString(Autosar::DataType type)
{
    const std::unordered_map<DataType, std::string> stringToDataType=
    {
        {DataType::Legacy, "Legacy"},
        {DataType::NetworkRepresentationFromComSpec, "NetworkRepresentationFromComSpec"},
        {DataType::Override, "Override"},
        {DataType::TransformingISignal, "TransformingISignal"}
    };
    if(stringToDataType.find(type)!=stringToDataType.end())
        return stringToDataType.at(type);
    return "NONE";
}

Autosar::ByteOrder Autosar::byteOrderFromStringToEnum(std::string type)
{
    const std::unordered_map<std::string, ByteOrder> stringToDataType=
    {
        {"MOST-SIGNIFICANT-BYTE-LAST", ByteOrder::MOST_SIGNIFICANT_BYTE_LAST},
        {"MOST-SIGNIFICANT-BYTE-FIRST", ByteOrder::MOST_SIGNIFICANT_BYTE_FIRST},
        {"OPAQUE", ByteOrder::OPAQUE}
    };
    if(stringToDataType.find(type)!=stringToDataType.end())
        return stringToDataType.at(type);
    return ByteOrder::NONE;
}

std::string Autosar::byteOrderFromEnumToString(Autosar::ByteOrder type)
{
    const std::unordered_map<ByteOrder, std::string> stringToDataType=
    {
        {ByteOrder::MOST_SIGNIFICANT_BYTE_LAST, "MOST-SIGNIFICANT-BYTE-LAST"},
        {ByteOrder::MOST_SIGNIFICANT_BYTE_FIRST, "MOST-SIGNIFICANT-BYTE-FIRST"},
        {ByteOrder::OPAQUE, "OPAQUE"}
    };
    if(stringToDataType.find(type)!=stringToDataType.end())
        return stringToDataType.at(type);
    return "NONE";
}

std::vector<std::string> Autosar::Stringsplit(const std::string& str, const std::string& split)
{
    std::vector<std::string> res;
    size_t curpos=0;
    size_t pos=str.find(split,curpos);
    int step = split.size();
    while(pos!=str.npos)
    {
        auto mid=str.substr(curpos,pos-curpos);
        curpos=(pos+step);
        pos=str.find(split,curpos);
        if(mid.empty())
            continue;
        res.emplace_back(mid);
    }
    if(curpos==str.size()) //以分隔符结尾
        return res;

    std::string last=str.substr(curpos,str.size()-curpos);
    if(!last.empty())
        res.emplace_back(last);
    return res;
}

Autosar::E2EProfile Autosar::e2eProfileFromStringToEnum(std::string profile)
{
    std::unordered_map<std::string, Autosar::E2EProfile> profileMap = {
        {"PROFILE_01", PROFILE_01},
        {"PROFILE_02", PROFILE_02},
        {"PROFILE_04", PROFILE_04},
        {"PROFILE_05", PROFILE_05},
        {"PROFILE_08", PROFILE_08},
        {"PROFILE_11", PROFILE_11},
        {"PROFILE_22", PROFILE_22},
        {"PROFILE_44", PROFILE_44}
    };
    if (profileMap.find(profile) != profileMap.end())
    {
        return profileMap[profile];
    }
    return PROFILE_01;
}
