#ifndef PUBLIC_FUNCTIONS_H
#define PUBLIC_FUNCTIONS_H
#include <string>
#include <vector>
#include "data_enums.h"
#include "arxmlLib_global.h"

namespace Autosar
{
LIBARXML_EXPORT EnodingType encodeingTypeFromStringToEnum(std::string type);
LIBARXML_EXPORT std::string encodeingTypeFromEnumToString(EnodingType type);
LIBARXML_EXPORT CompuMethodCategory compuMethodCategoryFromStringToEnum(std::string type);
LIBARXML_EXPORT std::string compuMethodCategoryFromEnumToString(CompuMethodCategory type);
LIBARXML_EXPORT DataType dataTypeFromStringToEnum(std::string type);
LIBARXML_EXPORT std::string dataTypeFromEnumToString(DataType type);
LIBARXML_EXPORT ByteOrder byteOrderFromStringToEnum(std::string type);
LIBARXML_EXPORT std::string byteOrderFromEnumToString(ByteOrder type);
std::vector<std::string> Stringsplit(const std::string& str, const std::string& split);

}


#endif // PUBLIC_FUNCTIONS_H
