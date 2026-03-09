#ifndef IODEVICEINFO_H
#define IODEVICEINFO_H

#include <QString>
#include <QList>
#include "Debus_IOController.h"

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

private:
    IODeviceInfo() = default;
    ~IODeviceInfo() = default;
    QString m_deviceName;
    int frequency = 1000;
};

#endif // IODEVICEINFO_H
