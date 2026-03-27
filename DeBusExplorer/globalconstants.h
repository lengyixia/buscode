#ifndef GLOBALCONSTANTS_H
#define GLOBALCONSTANTS_H
#include <QString>
/// @date: 2023.08.30 change by name
/// @brief:
namespace Constants {

extern const QString CONFIG_FILENAME;
extern const QString APP_CONFIG_PATH;
extern const QString execPyDir;
extern const char CONFIG_LICENSEFILENAME[];
extern const char CONFIG_FILESUBDIR[];
extern const char STR_CANFORMAT_STD[];
extern const char STR_CANFORMAT_FD[];
extern const char STR_LINFORMAT_STD[];
extern const char STR_FRFORMAT_STATIC[];
extern const char STR_FRFORMAT_DYNAMIC[];

}

enum ChannelType{
    CAN,LIN,FLEXRAY,ETHERNET, A2B, IO_CONTROL
};

//Graphic Window Mode
extern const QString SINGLE_AXIS_MODE;
extern const QString ALL_AXIS_MODE;
extern const QString SEPARATE_AXIS_MODE;

QString getReturnCodeStr(const int &code);

#endif // GLOBALCONSTANTS_H
