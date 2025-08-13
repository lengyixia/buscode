#include "globalconstants.h"
#include "wizbus_basic.h"

/// @date: 2023.08.30 change by name
/// @brief:
namespace Constants {

QString CONFIG_FILENAME               = "BusInsight_Pro.ini";
const char CONFIG_LICENSEFILENAME[]   = "license.lic";
const char CONFIG_FILESUBDIR[]        = "log";
const char STR_CANFORMAT_STD[]        = "CAN STD";
const char STR_CANFORMAT_FD[]         = "CAN FD";
const char STR_LINFORMAT_STD[]        = "LIN STD";
const char STR_FRFORMAT_STATIC[]      = "STATIC";
const char STR_FRFORMAT_DYNAMIC[]     = "DYNAMIC";

#if 0
enum Baudrate {
    eGC_BAUDRATE_NONE,
    eGC_BAUDRATE_33_33K,
    eGC_BAUDRATE_40K,
    eGC_BAUDRATE_50K,
    eGC_BAUDRATE_62_50K,
    eGC_BAUDRATE_80K,
    eGC_BAUDRATE_83_30K,
    eGC_BAUDRATE_100K,
    eGC_BAUDRATE_125K,
    eGC_BAUDRATE_160K,
    eGC_BAUDRATE_200K,
    eGC_BAUDRATE_250K,
    eGC_BAUDRATE_400K,
    eGC_BAUDRATE_500K,
    eGC_BAUDRATE_800K,
    eGC_BAUDRATE_1M,
    eGC_BAUDRATE_1_25M,
    eGC_BAUDRATE_1_60M,
    eGC_BAUDRATE_2M,
    eGC_BAUDRATE_2_50M,
    eGC_BAUDRATE_4M,
    eGC_BAUDRATE_5M,
    eGC_BAUDRATE_AUTO
};

const char *GC_BAUDRATES[]            = {
    "None",
    "33.33 kBaud",  // eGC_BAUDRATE_33_33K
    "40 kBaud",
    "50 kBaud",
    "62.5 kBaud",
    "80 kBaud",
    "83.3 kBaud",
    "100 kBaud",
    "125 kBaud",
    "160 kBaud",
    "200 kBaud",
    "250 kBaud",
    "400 kBaud",
    "500 kBaud",
    "800 kBaud",
    "1 MBaud",
    "1.25 MBaud",
    "1.6 MBaud",
    "2 MBaud",
    "2.5 MBaud",
    "4 MBaud",
    "5 MBaud",
    "Auto"
};
#endif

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
