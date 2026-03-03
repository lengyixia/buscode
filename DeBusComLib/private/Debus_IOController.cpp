#include "Debus_IOController.h"

int openIO(const char *ioname)
{
    return 0;
}

int getIOPortNumber(const char *ioname, c_uint16_t *DIONumber, c_uint16_t *AINumber, c_uint16_t *AONumber)
{
    return 0;
}




int setDIOMode(const char *ioname, const tagDIOMode *mode, c_uint16_t number)
{
    return 0;
}

int getDIOMode(const char *ioname, bool *mode, c_uint16_t *number)
{
    return 0;
}

int getDIOModeByIndex(const char *ioname, bool *mode, c_uint16_t index)
{
    return 0;
}


int setEnableDIAutoAcquisition(const char *ioname, bool enable, c_uint16_t frequency)
{
    return 0;
}

int getEnableDIAutoAcquisition(const char *ioname, bool *enable, c_uint16_t *frequency)
{
    return 0;
}

int setDODrvPara(const char *ioname, const tagSDoDrivePara *para, c_uint16_t number)
{
    return 0;
}

int getDODrvPara(const char *ioname, DoDrivePara *para, c_uint16_t *number)
{
    return 0;
}

int setAIVoltageRange(const char *ioname, const tagSAIVolRange *range, c_uint16_t number)
{
    return 0;
}

int getAIVoltageRange(const char *ioname, AIVolRange *range, c_uint16_t *number)
{
    return 0;
}

int setAIEnable(const char *ioname, const tagAIEnable *enable, c_uint16_t number)
{
    return 0;
}

int getAIEnable(const char *ioname, bool *enable, c_uint16_t *number)
{
    return 0;
}

int setAIAcquisitionFrq(const char *ioname, c_uint32_t frequency)
{
    return 0;
}

int getAIAcquisitionFrq(const char *ioname, c_uint32_t *frequency)
{
    return 0;
}

int setAIAutoAcquisitionPara(const char *ioname, c_uint32_t segNumber, c_uint32_t segLen)
{
    return 0;
}

int getAIAutoAcquisitionPara(const char *ioname, c_uint32_t *segNumber, c_uint32_t *segLen)
{
    return 0;
}

int setEnableAIAutoAcquisition(const char *ioname, const tagAIEnable *enable, c_uint16_t number)
{
    return 0;
}

int getEnableAIAutoAcquisition(const char *ioname, bool *enable, c_uint16_t *paraLen)
{
    return 0;
}

int setAICalcCoeff(const char *ioname, c_uint8_t index, AIVolRange range, float K, float B)
{
    return 0;
}

int getAICalcCoeff(const char *ioname, c_uint8_t index, AIVolRange range, float *K, float *B)
{
    return 0;
}

int setAoOutPutPara(const char *ioname, const tagSAOOutputPara *para, c_uint16_t number)
{
    return 0;
}

int getAoOutPutPara(const char *ioname, AOOutputPara *para, c_uint16_t *number)
{
    return 0;
}

int setAoOutPutState(const char *ioname, const tagAOEnable *enable, c_uint16_t number)
{
    return 0;
}

int getAoOutPutState(const char *ioname, bool *enable, c_uint16_t *number)
{
    return 0;
}

int setAoCalcPara(const char *ioname, c_uint8_t index, c_uint8_t range, c_uint32_t fullRangeOffset, c_uint32_t zeroOffset)
{
    return 0;
}

int getAoCalcPara(const char *ioname, c_uint8_t index, c_uint8_t range, c_uint32_t *fullRangeOffset, c_uint32_t *zeroOffset)
{
    return 0;
}

int writeAoOutputValue(const char *ioname, c_uint8_t index, c_uint32_t value)
{
    return 0;
}

int readAoOutputValue(const char *ioname, c_uint8_t index, c_uint32_t *value)
{
    return 0;
}

int setSignalToSigTable(const char *ioname, const IOSigConfig *config, c_uint8_t number)
{
    return 0;
}

int getSignalInSigTable(const char *ioname, IOSigConfig *config, c_uint8_t *number)
{
    return 0;
}

int delSignalFromSigTable(const char *ioname, c_uint8_t index)
{
    return 0;
}

int setIOPortSignalMapping(const char *ioname, const IOSignalConnector *conn, c_uint8_t number)
{
    return 0;
}

int getIOPortSignalMapping(const char *ioname, IOSignalConnector *conn, c_uint8_t *number)
{
    return 0;
}

int delIOPortSignalMapping(const char *ioname, c_uint8_t sigIndex)
{
    return 0;
}

int setMsgToMsgTable(const char *ioname, const IOMsgConfig *config, c_uint8_t number)
{
    return 0;
}

int getMsgInMsgTable(const char *ioname, IOMsgConfig *config, c_uint8_t *number)
{
    return 0;
}

int delMsgFromMsgTable(const char *ioname, c_uint8_t msgIndex)
{
    return 0;
}

int setMsgAutoSendCycle(const char *ioname, c_uint8_t msgIndex, c_uint32_t delay, c_uint32_t cycle)
{
    return 0;
}

int setMsgAutoSendEnable(const char *ioname, c_uint8_t msgIndex, bool enable)
{
    return 0;
}

int setMsgSignalMapping(const char *ioname, c_uint8_t msgIndex, const IOSignalInMsg *messageSignals, c_uint8_t sigNum)
{
    return 0;
}

int getMsgSignalMapping(const char *ioname, c_uint8_t msgIndex, IOSignalInMsg *messageSignals, c_uint8_t *sigNum)
{
    return 0;
}

int delMsgSignalMapping(const char *ioname, c_uint8_t msgIndex)
{
    return 0;
}
