#include "iodeviceinfo.h"
#include "signalemiter.h"
#include "Debus_Types.h"

QString IODeviceInfo::getCurrentDeviceName() const
{
    return m_deviceName;
}

void IODeviceInfo::setCurrentDeviceName(const QString &deviceName)
{
    m_deviceName = deviceName;
    ::openIO(m_deviceName.toUtf8().data());
}

int IODeviceInfo::setDIOMode(const QList<tagDIOMode> &dioModes)
{
    return ::setDIOMode(this->m_deviceName.toUtf8().data(), dioModes.toVector().data(), dioModes.size());
}

int IODeviceInfo::setEnableDIAutoAcquisition(bool enable)
{
    return ::setEnableDIAutoAcquisition(this->m_deviceName.toUtf8().data(), enable, frequency);
}

int IODeviceInfo::setAIVoltageRange(const QList<tagSAIVolRange> &saiVolRanges)
{
    return ::setAIVoltageRange(this->m_deviceName.toUtf8().data(), saiVolRanges.toVector().data(), saiVolRanges.size());
}

int IODeviceInfo::setAIEnable(const QList<tagAIEnable> &tagAIEnables)
{
    return ::setAIEnable(this->m_deviceName.toUtf8().data(), tagAIEnables.toVector().data(), tagAIEnables.size());
}

int IODeviceInfo::setAIAutoAcquisitionPara(c_uint32_t segNumber, c_uint32_t segLen)
{
    return ::setAIAutoAcquisitionPara(this->m_deviceName.toUtf8().data(), segNumber, segLen);
}

int IODeviceInfo::setAIAcquisitionFrq(c_uint32_t frequency)
{
    return ::setAIAcquisitionFrq(this->m_deviceName.toUtf8().data(), frequency);
}

int IODeviceInfo::setEnableAIAutoAcquisition(const QList<tagAIEnable> &enable)
{
    return ::setEnableAIAutoAcquisition(this->m_deviceName.toUtf8().data(), enable.toVector().data(), enable.size());
}

int IODeviceInfo::getAoOutPutPara(QList<AOOutputPara> &para)
{

}

int IODeviceInfo::getDIOPortNum()
{
    c_uint16_t dioNum = 0, aiNum = 0, aoNum = 0;
    ::getIOPortNumber(m_deviceName.toUtf8().data(), &dioNum, &aiNum, &aoNum);
    return dioNum;
}

int IODeviceInfo::getAIPortNum()
{
    c_uint16_t dioNum = 0, aiNum = 0, aoNum = 0;
    ::getIOPortNumber(m_deviceName.toUtf8().data(), &dioNum, &aiNum, &aoNum);
    return aiNum;
}

int IODeviceInfo::getAOPortNum()
{
    c_uint16_t dioNum = 0, aiNum = 0, aoNum = 0;
    ::getIOPortNumber(m_deviceName.toUtf8().data(), &dioNum, &aiNum, &aoNum);
    return aoNum;
}

int IODeviceInfo::getDIOMode(QList<c_uint8_t> &modeList)
{
    c_uint16_t portNum = getDIOPortNum();
    modeList.reserve(portNum);
    return ::getDIOMode(m_deviceName.toUtf8().data(), modeList.toVector().data(), &portNum);
}

int IODeviceInfo::setMsgToMsgTable(const QList<IOMsgConfig> &config)
{
    return ::setMsgToMsgTable(m_deviceName.toUtf8().data(), config.toVector().data(), config.size());
}

int IODeviceInfo::setSignalToSigTable(const QList<IOSigConfig> &config)
{
    return ::setSignalToSigTable(m_deviceName.toUtf8().data(), config.toVector().data(), config.size());
}

int IODeviceInfo::setIOPortSignalMapping(const QList<IOSignalConnector> conns)
{
    return ::setIOPortSignalMapping(m_deviceName.toUtf8().data(), conns.toVector().data(), conns.size());
}

int IODeviceInfo::getMsgInMsgTable(QList<IOMsgConfig> &configs)
{
    IOMsgConfig msgConfig[255];
    c_uint8_t num = 255;
    int ret = ::getMsgInMsgTable(m_deviceName.toUtf8().data(), msgConfig, &num);
    if (ret)
        return ret;
    for (int i = 0; i < num; i++)
    {
        configs.push_back(msgConfig[i]);
    }
    return ret;
}

int IODeviceInfo::getSignalInSigTable(QList<IOSigConfig> &configs)
{
    IOSigConfig sigConfigs[255];
    c_uint8_t sigNum = 255;
    int ret = ::getSignalInSigTable(m_deviceName.toUtf8().data(), sigConfigs, &sigNum);
    if (ret)
        return ret;
    for (int i = 0; i < sigNum; i++)
    {
        configs.append(sigConfigs[i]);
    }
    return ret;
}

int IODeviceInfo::getMsgSignalMapping(QList<IOSignalInMsg> &configs)
{
    IOSignalInMsg signalMappings[255];
    c_uint8_t mapNum = 255;
    int ret = ::getMsgSignalMapping(m_deviceName.toUtf8().data(), signalMappings, &mapNum);
    if (ret)
        return ret;
    for (int i = 0; i <mapNum; i++)
    {
        configs.append(signalMappings[i]);
    }
    return ret;
}

int IODeviceInfo::getIOPortSignalMapping(QList<IOSignalConnector> &conn)
{
    IOSignalConnector ioConnectors[255];
    c_uint8_t connectorNum = 255;
    int ret = ::getIOPortSignalMapping(m_deviceName.toUtf8().data(), ioConnectors, &connectorNum);
    if (ret)
        return ret;
    for (int i = 0; i <connectorNum; i++)
    {
        conn.append(ioConnectors[i]);
    }
    return ret;
}

int IODeviceInfo::setDODrvPara(const QList<tagSDoDrivePara> &para)
{
    return ::setDODrvPara(m_deviceName.toUtf8().data(), para.toVector().data(), para.size());
}

int IODeviceInfo::setAoOutPutPara(const QList<tagSAOOutputPara> &para)
{
    return ::setAoOutPutPara(m_deviceName.toUtf8().data(), para.toVector().data(), para.size());
}

int IODeviceInfo::setAoCalcPara(c_uint8_t index, c_uint8_t range, c_uint32_t fullRangeOffset, c_uint32_t zeroOffset)
{
    return ::setAoCalcPara(m_deviceName.toUtf8().data(), index, range, fullRangeOffset, zeroOffset);
}

int IODeviceInfo::writeAoOutputValue(c_uint8_t index, c_uint16_t value)
{
    return ::writeAoOutputValue(m_deviceName.toUtf8().data(), index, value);
}

int IODeviceInfo::DoOutput(const QList<tagDIOValue> &output)
{

}

int IODeviceInfo::AoOutput(const QList<tagAOValue> &output)
{

}

int IODeviceInfo::WriteSigValue(const QList<SigValue> &value)
{

}

int IODeviceInfo::SendMsgByIndex(const QList<c_uint8_t> &index)
{

}

int IODeviceInfo::UpLoadValue(Type iotype, const QList<c_uint8_t> &indexa)
{

}

int IODeviceInfo::getIOChns(QStringList &ioDevices)
{
    c_int8_t buffer[1024];
    c_uint16_t bufferLen = 1024;
    int ret = ::getIOChns(buffer, bufferLen);
    if (!ret)
    {
        ioDevices = QString(buffer).split(";");
    }
    return ret;
}

int IODeviceInfo::getAICalcCoeff(c_uint8_t index, AIVolRange range, float *K, float *B)
{

}

int IODeviceInfo::getAoCalcPara(c_uint8_t index, c_uint8_t range, c_uint32_t *fullRangeOffset, c_uint32_t *zeroOffset)
{

}

int IODeviceInfo::readAoOutputValue(c_uint8_t index, c_uint16_t *value)
{

}

int IODeviceInfo::setAICalcCoeff(c_uint8_t index, AIVolRange range, float K, float B)
{
    return ::setAICalcCoeff(m_deviceName.toUtf8().data(), index, range, K, B);
}

SignalEmiter *IODeviceInfo::getSignalEmiter()
{
    return p_signalEmiter;
}

void IODeviceInfo::IOValueCallbaker(const char* ioname, const IOValue *value, int number)
{
    if (QString::fromStdString(ioname) != m_deviceName)
        return;

    static QList<tagDIOValue> dioStateList;
    static QList<tagAIValue> aiStateList;
    static QList<tagAOValue> aoStateList;
    static QList<SigValue> signalList;

    dioStateList.clear();
    aiStateList.clear();
    aoStateList.clear();
    signalList.clear();

    for(int i = 0; i < number; i++)
    {
        auto ioValue = value[i];
        if (ioValue.DIOValue.number != 0)
        {
            dioStateList.append({ioValue.DIOValue.value, ioValue.DIOValue.value + ioValue.DIOValue.number});
            emit p_signalEmiter->dioStateChanged(ioValue.timeStmp, dioStateList);
        }
        if (ioValue.AOValue.number != 0)
        {
            aoStateList.append({ioValue.AOValue.value, ioValue.AOValue.value + ioValue.AOValue.number});
            emit p_signalEmiter->aoStateChanged(ioValue.timeStmp, aoStateList);
        }
        if (ioValue.AIValue.number != 0)
        {
            aiStateList.append({ioValue.AIValue.value, ioValue.AIValue.value + ioValue.AIValue.number});
            emit p_signalEmiter->aiStateChanged(ioValue.timeStmp, aiStateList);
        }
        if (ioValue.SignalValue.number != 0)
        {
            signalList.append({ioValue.SignalValue.value, ioValue.SignalValue.value + ioValue.SignalValue.number});
            emit p_signalEmiter->signalStateChanged(ioValue.timeStmp, signalList);
        }
    }
}

int IODeviceInfo::setMsgSignalMapping(const QList<IOSignalInMsg> &configs)
{
    return ::setMsgSignalMapping(m_deviceName.toUtf8().data(), configs.toVector().data(), configs.size());
}

