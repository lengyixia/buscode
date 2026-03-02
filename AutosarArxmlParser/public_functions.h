#ifndef PUBLIC_FUNCTIONS_H
#define PUBLIC_FUNCTIONS_H
#include <string>
#include <vector>
#include "data_enums.h"
#include "autosararxmlLib_global.h"

namespace Autosar
{
AUTOSAR_ARXML_EXPORT EnodingType encodeingTypeFromStringToEnum(std::string type);
AUTOSAR_ARXML_EXPORT std::string encodeingTypeFromEnumToString(EnodingType type);
AUTOSAR_ARXML_EXPORT CompuMethodCategory compuMethodCategoryFromStringToEnum(std::string type);
AUTOSAR_ARXML_EXPORT std::string compuMethodCategoryFromEnumToString(CompuMethodCategory type);
AUTOSAR_ARXML_EXPORT DataType dataTypeFromStringToEnum(std::string type);
AUTOSAR_ARXML_EXPORT std::string dataTypeFromEnumToString(DataType type);
AUTOSAR_ARXML_EXPORT ByteOrder byteOrderFromStringToEnum(std::string type);
AUTOSAR_ARXML_EXPORT std::string byteOrderFromEnumToString(ByteOrder type);
E2EProfile e2eProfileFromStringToEnum(std::string profile);
std::vector<std::string> Stringsplit(const std::string& str, const std::string& split);

}


#endif // PUBLIC_FUNCTIONS_H
