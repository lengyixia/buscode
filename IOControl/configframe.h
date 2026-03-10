#ifndef CONFIGFRAME_H
#define CONFIGFRAME_H

#include <QString>
#include <QList>
class ConfigSignal;

class ConfigFrame
{
public:
    ConfigFrame();

    void setFrameId(int frameId);
    int getFrameId();

    void setFrameName(const QString &frameName);
    QString getFrameName();

    void setFrameLength(int frameLength);
    int getFrameLength();

    void setMaxDlc(int maxDlc);
    int getMaxDlc();

    void setIsUseCanFD(bool useCanFD);
    bool getIsUseCanFD();

    void setIsUseBrs(bool useBrs);
    bool getIsUseBrs();

    QList<ConfigSignal*>& getContainedSignals();
    void appendConfigSignal(ConfigSignal* consigSignal);
private:
    int m_frameId;
    QString m_frameName;
    int m_length;
    int m_maxDlc;
    bool m_useCanFd;
    bool m_useBrs;
    QList<ConfigSignal*> m_containedSignals;
};

#endif // CONFIGFRAME_H
