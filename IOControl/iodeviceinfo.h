#ifndef IODEVICEINFO_H
#define IODEVICEINFO_H

#include <QObject>
#include <QString>
#include <QList>
#include "Debus_IOController.h"
class SignalEmiter;

class IODeviceInfo
{
public:
    static IODeviceInfo& getInstance()
    {
        static IODeviceInfo instance;
        return instance;
    }
    IODeviceInfo(const IODeviceInfo&) = delete;
    IODeviceInfo& operator=(const IODeviceInfo&) = delete;

    QString getCurrentDeviceName() const;
    void setCurrentDeviceName(const QString &deviceName);
    // 设置IO接口工作模式，输出 or 输入
    int setDIOMode(const QList<tagDIOMode> &dioModes);
    int setEnableDIAutoAcquisition(bool enable);
    int setAIVoltageRange(const QList<tagSAIVolRange> &saiVolRanges);
    int setAIEnable(const QList<tagAIEnable> &tagAIEnables);
    int setAIAutoAcquisitionPara(c_uint32_t segNumber, c_uint32_t segLen);
    int setAIAcquisitionFrq(c_uint32_t frequency);
    int setEnableAIAutoAcquisition(const QList<tagAIEnable> &enable);
    int getAoOutPutPara(QList<AOOutputPara> &para);
    int getDIOPortNum();
    int getAIPortNum();
    int getAOPortNum();
    int getDIOMode(QList<c_uint8_t> &modeList);
    int setMsgToMsgTable(const QList<IOMsgConfig> &config);
    int setMsgSignalMapping(const QList<IOSignalInMsg> &configs);
    int setSignalToSigTable(const QList<IOSigConfig> &config);
    int setIOPortSignalMapping(const QList<IOSignalConnector> conns);
    int getMsgInMsgTable(QList<IOMsgConfig> &configs);
    int getSignalInSigTable(QList<IOSigConfig> &configs);
    int getMsgSignalMapping(QList<IOSignalInMsg> &configs);
    int getIOPortSignalMapping(QList<IOSignalConnector> &conn);
    int setDODrvPara(const QList<tagSDoDrivePara> &para);
    int setAoOutPutPara(const QList<tagSAOOutputPara> &para);
    int setAoCalcPara(c_uint8_t index,c_uint8_t range,c_uint32_t fullRangeOffset,c_uint32_t zeroOffset);
    int writeAoOutputValue(c_uint8_t index,c_uint16_t value);
    int DoOutput(const QList<tagDIOValue> &output);
    int AoOutput(const QList<tagAOValue> &output);
    int WriteSigValue(const QList<SigValue> &value);
    int SendMsgByIndex(const QList<c_uint8_t> &index);
    int UpLoadValue(Type iotype,const  QList<c_uint8_t> &indexa);
    int getIOChns(QStringList &ioDevices);
    int getAICalcCoeff(c_uint8_t index,AIVolRange range,float* K,float* B);
    int getAoCalcPara(c_uint8_t index,c_uint8_t range,c_uint32_t* fullRangeOffset,c_uint32_t* zeroOffset);
    int readAoOutputValue(c_uint8_t index,c_uint16_t* value);
    int setAICalcCoeff(c_uint8_t index,AIVolRange range,float K,float B);
    SignalEmiter *getSignalEmiter();

signals:


private:
    IODeviceInfo() = default;
    ~IODeviceInfo() = default;
    QString m_deviceName;
    int frequency = 1000;
    void IOValueCallbaker(const char* ioname, const IOValue* value,int number);
    SignalEmiter *p_signalEmiter = nullptr;
};

#endif // IODEVICEINFO_H
