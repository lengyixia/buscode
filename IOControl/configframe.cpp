#include "configframe.h"

ConfigFrame::ConfigFrame(): m_frameId(0xff), m_frameName("newFrame"), m_length(8), m_maxDlc(8), m_useCanFd(false), m_useBrs(false)
{

}

void ConfigFrame::setFrameId(int frameId)
{
    m_frameId = frameId;
}

int ConfigFrame::getFrameId()
{
    return m_frameId;
}

void ConfigFrame::setFrameName(const QString &frameName)
{
    m_frameName = frameName;
}

QString ConfigFrame::getFrameName()
{
    return m_frameName;
}

void ConfigFrame::setFrameLength(int frameLength)
{
    m_length = frameLength;
}

int ConfigFrame::getFrameLength()
{
    return m_length;
}

void ConfigFrame::setMaxDlc(int maxDlc)
{
    m_maxDlc = maxDlc;
}

int ConfigFrame::getMaxDlc()
{
    return m_maxDlc;
}

void ConfigFrame::setIsUseCanFD(bool useCanFD)
{
    m_useCanFd = useCanFD;
}

bool ConfigFrame::getIsUseCanFD()
{
    return m_useCanFd;
}

void ConfigFrame::setIsUseBrs(bool useBrs)
{
    m_useBrs = useBrs;
}

bool ConfigFrame::getIsUseBrs()
{
    return m_useBrs;
}

QList<ConfigSignal *> &ConfigFrame::getContainedSignals()
{
    return m_containedSignals;
}

void ConfigFrame::appendConfigSignal(ConfigSignal *consigSignal)
{
    m_containedSignals.append(consigSignal);
}
