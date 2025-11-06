#include "globalconstants.h"
#include "wizbus_basic.h"
#include <QDir>

/// @date: 2023.08.30 change by name
/// @brief:
namespace Constants {

const QString CONFIG_FILENAME         = "BusInsight_Pro.ini";
const QString APP_CONFIG_PATH         = "/AppData/Local/DyProject/";
const char CONFIG_LICENSEFILENAME[]   = "license.lic";
const char CONFIG_FILESUBDIR[]        = "log";
const char STR_CANFORMAT_STD[]        = "CAN STD";
const char STR_CANFORMAT_FD[]         = "CAN FD";
const char STR_LINFORMAT_STD[]        = "LIN STD";
const char STR_FRFORMAT_STATIC[]      = "STATIC";
const char STR_FRFORMAT_DYNAMIC[]     = "DYNAMIC";
const QString execPyDir = QDir::homePath() + APP_CONFIG_PATH+"python";
}



const QString SINGLE_AXIS_MODE        = "Single Axis Mode";
const QString ALL_AXIS_MODE           = "All Axis Mode";
const QString SEPARATE_AXIS_MODE      = "Separate Axis Mode";

QString getReturnCodeStr(const int &code)
{
    CodeString str{0};
    parseReturnCodeToString(code,str);
    return QString{str};
}
