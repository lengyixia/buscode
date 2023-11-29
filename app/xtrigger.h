#ifndef XCANTRIGGER_H
#define XCANTRIGGER_H

#include <QMetaType>
#include <QList>

#include "xbusframe.h"
#include "xdbelements.h"

/// @date: 2023.08.30 change by name
/// @brief:

//Stores a single trigger
class Trigger
{
public:
    bool readyCount;	// ready to do millisecond ticks?
    int id;			 // which ID to match against
    int milliseconds; // interval for triggering
    qint64 msCounter;	// how many MS have ticked since last trigger
    int maxCount;	 // max # of these frames to trigger for
    int currCount;	// how many we have triggered for so far.
    int bus;			// which bus to monitor (-1 if we aren't picky)

    Trigger(int ms):readyCount(true), id(-1), milliseconds(ms), msCounter(0),currCount(0), bus(-1) {
        if(!milliseconds)
            maxCount=1;
        else
            maxCount=0;
    }
};

class Modifier
{
public:
    ~Modifier();
    bool isDbAttached() const
    {
        return m_xDbSignal.isDbAttached();
    }

    XDbSignal m_xDbSignal;
    double m_rawValue;
    double m_phyValue = 0;
    double m_step = 0;
    int m_wfType;
    bool m_enable;
    bool operator <(const Modifier &m) {
        return m_xDbSignal.name() < m.m_xDbSignal.name();
    }
};

class XFrameData : public XBusFrame
{
public:
    XFrameData();
    XFrameData(XBusFrame &f);
    XFrameData(const int bus, const QByteArray &data);
    XFrameData(const quint32 msgId, Vector::DBC::Network *pNetwork = nullptr, const int bus = BUS_CAN1);
    XFrameData(const quint32 msgId, ASAM::LDF::LdfNetwork *pNetwork = nullptr, const int bus = BUS_LIN1);
    XFrameData(int bus, int dataSize, quint32 msgId, const QByteArray &data, int cycletime, int delay, bool enable, Vector::DBC::Network *pNetwork);
    XFrameData(int bus, int dataSize, quint8 id, const QByteArray &data, bool enable, ASAM::LDF::LdfNetwork *pNetwork);
    XFrameData(const FibexFrameKey &frameKey, ASAM::FIBEX::Fibex *pNetwork = nullptr, const int bus = BUS_FLEXRAY1);
    explicit XFrameData(quint16 flags,
                        quint32 id,
                        quint8 baseCycle,
                        quint8 repetition,
                        quint8 channel,
                        quint8 txMode,
                        QByteArray data,
                        bool enable,
                        ASAM::FIBEX::Fibex *pNetwork,
                        const int bus);
    XFrameData(const XFrameData &fd) = default;

    void checkAndCorrectFrStaticPayloadLength(const ASAM::FIBEX::FBFrame *pMessage,int &payLoadLength);
    bool isBrs() const {return m_brs;}
    void setBrs(bool f) {m_brs = f;}
    bool isEnable() const {return m_enabled;}
    void setEnable(bool f);
    bool isDbAttached() const {return m_xDbMessage.isDbAttached();}
    int cycleTime() const {return m_triggers.at(0).milliseconds;}
    void setCycleTime(int i);

    int delayTime() const {return m_delay;}
    void setDelayTime(int d) {m_delay = d;}
    int maxCount() const {return m_triggers.at(0).maxCount;}
    void setMaxCount(int i) {m_triggers[0].maxCount = i;}
    QString name() const;
    QString getname(quint32 id) const;
    QString channel() const;
    void setChannel(QString s);
    QString chnName() const;
    void setChnName(const QString &n);
    void setProtocol(int protocol) {m_protocolId = protocol;}
    QString frameType() const;
    void setFrameType(QString s);
    QString comment() const {return m_comment;}
    void setComment(const QString &comment) {m_comment = comment;}
    static QStringList getChannelStrings(int bus = -1);
    static QStringList getCanChannelStrings();
    static QStringList getFrameTypeStrings();
    quint16 frMsgIndex() const {return m_frMsgIndex;}
    void setFrMsgIndex(quint16 v) {m_frMsgIndex = v;}
    void clearFrMsgIndex() {m_frMsgIndex = FRMSG_INVALID_INDEX;}
    const Vector::DBC::Message *getDbcMessagePtr() const {return m_xDbMessage.getDbcMessagePtr();}
    const ASAM::FIBEX::FBFrame *getFibexFramePtr() const {return m_xDbMessage.getFibexMessagePtr();}
    const ASAM::LDF::LdfFrame *getLdfFramePtr() const {return m_xDbMessage.getLdfMessagePtr();}
    void sortSignalsByName();
    void setPayload(const QByteArray &data);
    bool m_brs = false;
    bool m_enabled;
    int m_count;
    int m_frameType;
    XDbMessage m_xDbMessage;
    QList<Trigger> m_triggers;
    QList<Modifier> m_modifiers;
    QMap<QString, Modifier> m_modifiersMap;
    int m_delay = 0;
    bool m_firstCycle = true;
    QString m_comment;
    static const quint16 FRMSG_INVALID_INDEX = 0xFFFF;
    quint16 m_frMsgIndex = FRMSG_INVALID_INDEX;
    /// @date: 2023.03.10 change by mahg
    /// @brief:指示是否为 PDU，CANOE在存日志时，PDU也会存一帧
    quint32 FramFlag=0;
    QString m_chnName;  //wizbus4的channel名

    bool operator < (const XFrameData &frame) {
        return this->name() < frame.name();
    }
    // TODO delete if not used
    bool operator == (const XFrameData frame) {
        if(IS_BUS_CAN(this->bus()) && IS_BUS_CAN(frame.bus()) && this->id() == frame.id()) {
            return true;
        }
        return false;
    }
};

Q_DECLARE_METATYPE(XFrameData);


#endif
