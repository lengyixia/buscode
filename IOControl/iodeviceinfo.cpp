#include "iodeviceinfo.h"

QString IODeviceInfo::getCurrentDeviceName() const
{
    return m_deviceName;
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

