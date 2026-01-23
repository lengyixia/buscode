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

struct DIAGNOSE_PARAMETER
{
    bool useCanFd = false;
    bool enableBrs = false;
    uint8_t maxCanFdDlc = 8;
    uint8_t requestId = 0;
    uint8_t responseId = 0;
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

    QString calcKeyDllPath;
    QString calcKeyVariant;
};


struct UserDefineService{
    QString serviceName;
    char serviceId; //服务Id
    QByteArray reqdata;//服务数据
    QByteArray checkedRespData; //需要检验的回复
};

struct VBFFileInfoToDownLoad{
    QString fileName;
    VBF vbfInfo;
    QList<UserDefineService> ServiceBeforeDownload;
    QList<UserDefineService> ServiceAfterDownload;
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
