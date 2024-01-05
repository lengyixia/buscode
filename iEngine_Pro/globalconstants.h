#ifndef GLOBALCONSTANTS_H
#define GLOBALCONSTANTS_H

namespace Constants {

const char CONFIG_FILENAME[]            = "config_ie";
const int CONFIG_SERVERPORT             = 8000;
const int CONFIG_CLIENTPORT             = 8093;
const char CONFIG_FILESUBDIR[]          = "log";
const bool CONFIG_ALLETHDEV             = false;
const int CONFIG_LOGFILE_SIZE           = (128*1024*1024);
const int CONFIG_LOGFILE_COUNT          = 16;
}

#endif // GLOBALCONSTANTS_H
