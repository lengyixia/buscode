#ifndef GLOBALDEFINE_H
#define GLOBALDEFINE_H
#include <stdint.h>
#include <QString>
#include "debusvbfparser.h"

#include <QList>

struct CHANNEL_PARAMETER
{
    bool enable;
    bool useCanFd = false;
    uint32_t aBaudrate = 0;
    float aSamplePoint;
    uint32_t bBaudrate = 0;
    float bSamplePoint;
};

struct UnlockParameter
{
    bool calkKeyFromDll;
    QString calcKeyDllPath;
    QString calcKeyVariant;

    QString userKey;
    char unlockLevel;
};

struct RoutingIds{
    uint16_t eraeseId; //擦除的ID
    uint16_t checkCrcId; //刷完block 校验的Id
    //后续待添加

};

struct DIAGNOSE_PARAMETER
{
    bool useCanFd = false;
    bool enableBrs = false;
    uint8_t maxCanFdDlc = 8;
    uint16_t requestId = 0;
    uint16_t responseId = 0;
    bool useReqExtDd = false;
    uint8_t reqExtId = 0;
    bool useRespExtId = false;
    uint8_t respExtId = 0;
    bool useFlowControlPadding = false;
    uint8_t flowControlPadding = 0;
    bool useTransmitPadding = false;
    uint8_t transmitFramePadding = 0;
    uint8_t stmin = 0;
    uint16_t blockSize = 0;
    QString logDir;
    bool enableLogging = false;
    QString loggingPath;
    bool enableTesterPresent = false;
    UnlockParameter unlockParamiter;

    RoutingIds  routingIdDef;
};

struct VBFFileInfoToDownLoad{
    QString fileName;
    VBF vbfInfo;
    QList<UserDefineService> ServiceBeforeDownload;
    QList<UserDefineService> ServiceAfterDownload;
};

struct ProgrammeSettings{
    QString logDir; //日志目录
};

template<typename T>
QByteArray Type2ByteArray(const T& t,bool changEndian)
{
    QByteArray ret((char*)&t,sizeof(T));
    if(changEndian)
        std::reverse(ret.begin(),ret.end());
    return ret;
}

#endif // GLOBALDEFINE_H
