#ifndef FXRPERIODICMESSAGE_H
#define FXRPERIODICMESSAGE_H

#include <QString>
#include <QSharedPointer>
class FibexFrameKey;
namespace DeBusDevice
{
struct FrUserDefinedRollCounter;
}

enum class FxrMsgColumn
{
    Name,Id,Offset,Repetition,Channel,FlexrayChannel,Sync,NF,PP,DataLen,Enable,TxFlag,
    Bit0,Bit1,Bit2,Bit3,Bit4,Bit5,Bit6,Bit7,
    Add,
    Comment,
};

enum class FxrSigColumn
{
    Name,RawValue,PhyValue,PhyDescription,Unit,Comment,
};

class FxrPeriodicMessage
{
public:
    FxrPeriodicMessage();
    FxrPeriodicMessage(const QString &chnName,const FibexFrameKey &key);
    FxrPeriodicMessage(const FxrPeriodicMessage &fpm);
    ~FxrPeriodicMessage();

    void setId(quint16 id);
    void setOffset(quint8 offset);
    void setRepetition(quint8 repetition);
    void setChnName(const QString &chnName);
    // 0: Channel A 1: Channel B 2: Channel A And B
    void setFlexrayChannel(int type);
    void setSync(quint8 sync);
    void setNF(bool nf);
    void setPP(bool pp);
    void setMessage(const QByteArray &message);
    void setMessageLen(int len);
    void setBitData(int column,quint8 data);
    void setEnable(bool enable);
    void setTxFlag(quint8 txFlag);
    void setComment(const QString &comment) { m_comment = comment; }
    void setActive(bool active);
    void setGlobalCtrl(quint8 globalCtrl);
    void setSignalCtrl(quint8 signalCtrl);
    void setMode(quint8 mode);
    void setBitSize(quint8 bitSize);
    void setStartBit(quint16 startBit);
    void setMinValue(quint16 minValue);
    void setMaxValue(quint16 maxValue);
    bool setUsrRollingCounter();
    bool clearUserRollingCounter();
    bool saveUserRollingCounter();
    bool saveMsg();

    quint16 getId() { return m_id; }
    quint8 getOffset() { return m_offset; }
    quint8 getRepetition() { return m_repetition; }
    QString getChnName() { return m_chnName; }
    quint8 getSync() { return m_sync; }
    bool isNF() { return m_nf; }
    bool isPP() { return m_pp; }
    QByteArray getMessage() { return m_message; }
    QByteArray& getMessageRef() { return m_message; }
    int getMessageLen() { return m_message.size(); }
    quint8 getBitData(int column) const { return m_message[column]; }
    bool isEnable() { return m_enable; }
    quint8 getTxFlag() { return m_txFlag; }
    QString getComment() { return m_comment; }
    bool isActive() { return m_active; }
    int getChannelFlexrayChannel();
    quint8 getGlobalCtrl();
    quint8 getSignalCtrl();
    quint8 getMode();
    quint8 getBitSize();
    quint8 getStartBit();
    quint8 getMinValue();
    quint8 getMaxValue();

    void setDataFromDb(const QString &chnName,const FibexFrameKey &key);
    QString toString() const;
    void setFromString(const QString &dataStr);

    //python获取数据，改为public（jyq）
    static QVector<FxrPeriodicMessage*> m_allFxrMsg;
private:
    static QVector<FxrPeriodicMessage*> initAllFxrMsg();
    void sendEventFrame();
    void configureToDev();
    void saveMessageTodevice();
    void removeFromDev();
    void notifyUi();

private:
    quint16 m_id;
    quint8  m_offset;
    quint8  m_repetition;
    QString m_chnName;
    quint8  m_sync;         //0:None 1:Sync 2.Startup
    bool    m_nf;
    bool    m_pp;
    QByteArray m_message;
    bool    m_enable;
    quint8  m_txFlag;       //0:Event Triggered 1:Time Triggered
    QString m_comment;
    quint8 m_globalCtrl = 0x80;
    quint8 m_singnalCtrl = 0x80;
    quint8 m_mode = 0;
    quint8 m_bitSize = 0;
    quint8 m_startBit = 0;
    quint8 m_minValue = 0;
    quint8 m_maxValue = 0;

    bool m_active;          //所在节点是否激活
    // 0: Channel A 1: Channel B 2: Channel A And B
    int m_channelType = 0;
    QSharedPointer<DeBusDevice::FrUserDefinedRollCounter> p_frUserDefinedRollCounter;
};

#endif // FXRPERIODICMESSAGE_H
