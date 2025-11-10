#include "wizbus_dolin.h"
#include "usermanager.h"
#include "icommunication.h"
#include "linport.h"

int wbAddDiagnosticReqToSchedule(const char *chnName, const char *scheduleTableName, const char *diagName, const wizbus::LinDiagScheduleTableMsg *diagMsg)
{
    std::string port(chnName);
    OpenedPort openPort=Usermanager->getOpendPort(port);
    if(openPort.first==WizbusUNKNOWN)
        return PORT_NOT_OPEN;
    if(openPort.first!=WizbusLIN)
        return ERR_OPERATE_NOT_MATCH_PROTOCOL;
    PScheduleData shdata(new DiagScheduleData(diagName,diagMsg));
    std::static_pointer_cast<LinPort>(openPort.second)->addScheduleData(std::string(scheduleTableName),shdata);
    return SUCCESS;
}

int wbRemoveDiagnosticReqFromSchedule(const char *chnName, const char *scheduleTableName, const char *diagName)
{
    std::string port(chnName);
    OpenedPort openPort=Usermanager->getOpendPort(port);
    if(openPort.first==WizbusUNKNOWN)
        return PORT_NOT_OPEN;
    if(openPort.first!=WizbusLIN)
        return ERR_OPERATE_NOT_MATCH_PROTOCOL;
    std::static_pointer_cast<LinPort>(openPort.second)->removeScheduleData(std::string(scheduleTableName),std::string(diagName));
    return SUCCESS;
}

int wbChangeDiagnosticReqDataInSchedule(const char *chnName, const char *scheduleTableName, const char *diagName, const wb_uint8_t *data, wb_uint16_t dataLen)
{
    std::string port(chnName);
    OpenedPort openPort=Usermanager->getOpendPort(port);
    if(openPort.first==WizbusUNKNOWN)
        return PORT_NOT_OPEN;
    if(openPort.first!=WizbusLIN)
        return ERR_OPERATE_NOT_MATCH_PROTOCOL;
    wbByteArray newData(data,data+dataLen);
    std::static_pointer_cast<LinPort>(openPort.second)->changeScheduleData(std::string(scheduleTableName),std::string(diagName),newData);
    return SUCCESS;
}
