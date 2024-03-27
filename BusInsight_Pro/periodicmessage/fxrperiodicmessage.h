#ifndef FXRPERIODICMESSAGE_H
#define FXRPERIODICMESSAGE_H

#include <QString>
namespace  ASAM::FIBEX {
    class FBFrame;
}
class FibexFrameKey;

enum class FxrMsgColumn
{
    Name,Id,Offset,Repetition,Channel,Sync,NF,PP,DataLen,Enable,TxFlag,
    Bit0,Bit1,Bit2,Bit3,Bit4,Bit5,Bit6,Bit7,
    Add,
    Comment,
};

enum class FxrSigColumn
{
    Name,RawValue,PhyValue,Unit,Comment,
};

class FxrPeriodicMessage
{
public:
    FxrPeriodicMessage(quint16 id = 0,quint8 offset = 0,quint8 repetition = 1,QString chnName = "FlexRay-1",quint8 sync = 0,
                       bool nf = false,bool pp = false,QByteArray message = QByteArray(32,0),bool enable = false,quint8 txFlag = 1);
    FxrPeriodicMessage(const QString &chnName,const FibexFrameKey &key,ASAM::FIBEX::FBFrame *frame);
    FxrPeriodicMessage(const FxrPeriodicMessage &fpm);
    ~FxrPeriodicMessage();

    void setId(quint16 id) { m_id = id; }
    void setOffset(quint8 offset) { m_offset = offset; }
    void setRepetition(quint8 repetition) { m_repetition = repetition; }
    void setChnName(const QString &chnName) { m_chnName = chnName; }
    void setSync(quint8 sync) { m_sync = sync; }
    void setNF(bool nf) { m_nf = nf; }
    void setPP(bool pp) { m_pp = pp; }
    void setMessage(const QByteArray &message) { m_message = message; }
    void setMessageLen(int len);
    void setBitData(int column,quint8 data);
    void setEnable(bool enable);
    void setTxFlag(quint8 txFlag) { m_txFlag = txFlag; }
    void setComment(const QString &comment) { m_comment = comment; }
    void setActive(bool active);

    quint16 getId() { return m_id; }
    quint8 getOffset() { return m_offset; }
    quint8 getRepetition() { return m_repetition; }
    QString getChnName() { return m_chnName; }
    quint8 getSync() { return m_sync; }
    bool isNF() { return m_nf; }
    bool isPP() { return m_pp; }
    QByteArray getMessage() { return m_message; }
    int getMessageLen() { return m_message.size(); }
    quint8 getBitData(int column) const { return m_message[column]; }
    QByteArray &getMessageRef() { return m_message; }
    bool isEnable() { return m_enable; }
    quint8 getTxFlag() { return m_txFlag; }
    QString getComment() { return m_comment; }
    bool isActive() { return m_active; }

    void setDataFromDb(const FibexFrameKey &key,ASAM::FIBEX::FBFrame *frame);
    QString toString() const;
    void setFromString(const QString &dataStr);

    //python获取数据，改为public（jyq）
    static QVector<FxrPeriodicMessage*> m_allFxrMsg;
private:
    static QVector<FxrPeriodicMessage*> initAllFxrMsg();
    void sendEventFrame();
    void configureToDev();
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

    bool m_active;          //所在节点是否激活
};

#endif // FXRPERIODICMESSAGE_H
