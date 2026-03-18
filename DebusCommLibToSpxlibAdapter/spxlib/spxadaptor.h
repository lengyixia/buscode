#ifndef SPXADAPTOR_H
#define SPXADAPTOR_H
#include <QString>
#include <QList>
#include "Debus_Common.h"
#include "Debus_Common_CPP.h"
#include <windows.h>

using namespace std;
class Spxadaptor
{
public:
    Spxadaptor(const QString& devName);
    QString getPortName(char protocol, char index);
    int openPort();
    int closePort();
    int receiveMsg(PRxMsgVec &prxMsgVec, c_uint32_t *realNum, c_uint32_t maxWaitTime);
    int getNetInstance(int protocol, const QString &portName);
    int recvMessageByChannel(const QString &channelName, PRxMsgVec &prxMsgVec, c_uint32_t *realNum, c_uint32_t maxWaitTime);
    int getChannelMessageCount(const QString &channelName, c_uint32_t *count);
    int getDeviceMessageCount(c_uint32_t *count);
    int clearChannelMessage(const QString &channelName);
    int getPeriodicMessages(const QString &channelName, QList<c_uint8_t> &enableList, QList<c_uint16_t> &cycleList, QList<c_uint16_t> &delayList, QList<RxDataMessage> &periodicMessages);
    int setPeriodicMessage(const QString &channelName, int index, c_uint16_t cycle, c_uint16_t delay, TxDataMessage &txMessage);
    int setPeriodicMessageEnable(const QString &channelName, int index, bool enable);
    int deletePeriodicMessage(const QString &channelName, int index);
    int deleteAllPeriodicMessage(const QString &channelName);
    int setEnableDoCan(const QString &portName);
    int setEnableDoCanFd(const QString &portName, uint8_t enable, uint8_t maxDlc);
    int setDoCanId(const QString &portName, c_uint8_t txId, c_uint8_t rxId);
    int setFlowControlPadding(const QString &portName, c_uint8_t padding, bool enable);
    int setFramePadding(const QString &portName, c_uint8_t padding, bool enable);
    int sendDoCanRequest(const QString &portName, c_uint8_t *request, c_uint32_t reqlen, c_uint8_t *response, c_uint32_t *resplen, c_uint32_t timeout);
    int setChannelEnable(const QString &portName);
    int setChannelDisable(const QString &portName);
    int OpenBlfLogFile(const QString &filePath, HANDLE &file);
    int sendCanFrame(const QString &portName, c_uint32_t id, c_uint8_t* data, c_uint8_t dataLen, c_uint8_t option);
    int setLinChannelEnable(const QString &portName, bool enable);
    int setLinVersion(const QString &portName, int version);
    int linMasterSendHead(const QString &portName, c_uint8_t id);
    int linMasterSendData(const QString &portName, c_uint8_t id, c_uint8_t *data, c_uint8_t length);
    int setLinSlaveData(const QString &portName, c_uint8_t id, c_uint8_t *data, c_uint8_t length);
    int removeLinSlaveData(const QString &portName, c_uint8_t id);

private:
    QList<QString> canPorts;
    QList<QString> linPorts;
    QList<QString> frPorts;
    QString m_devName;
    C_HANDLE recvHandle;
};

#endif // SPXADAPTOR_H
