#ifndef TOTALMESSAGE_H
#define TOTALMESSAGE_H

#include <QHash>
#include <QSharedPointer>
#include <QMutex>

#include "xtrigger.h"
/// @date: 2023.08.30 change by name
/// @brief:
class TotalMessage
{
public:
    TotalMessage();
    ~TotalMessage();

    //TODO: add GetMessage function when you need
    //GetMessage return message stored in m_totalMsgs, if not exist, insert into m_totalmsgs
    QSharedPointer<XFrameData> GetFlexrayFrame(const FibexFrameKey &frameKey, ASAM::FIBEX::Fibex *pNetwork = nullptr, const int bus = BUS_FLEXRAY1);
    QSharedPointer<XFrameData> GetCanFrame(const quint32 msgId, Vector::DBC::Network *pNetwork = nullptr, const int bus = BUS_CAN1);
    QSharedPointer<XFrameData> GetLDFFrame(const quint32 msgId, ASAM::LDF::LdfNetwork *pNetwork = nullptr, const int bus = BUS_LIN1);

    /// @date: 2022.12.28 change by mahg
    /// @brief:运行中发现根节点的绘图页面如果有预定义节点的信号，由于绘图页面也会添加数据，导致预定义节点中读取配置文件的数据就加不进来了
    /// 增加一个标识是否为从文件读取的参数的标识，如果为真，需要更新已经存在的参数
    QSharedPointer<XFrameData> GetFrame(const XFrameData &fd,bool isFromconfig);

    QSharedPointer<XFrameData> GetExistFrameByName(QString name) {return m_totalMsgs[name].second;}

    void removeTotalMessageByName(const QString& framName);
    int getMessageNums(const QString&);

private:
    /// @date: 2023.01.10 change by mahg
    /// @brief:使用pair的第一个参数标识有多少个节点使用了该帧的数据，当删除时first为0才删除
    typedef QPair<int,QSharedPointer<XFrameData>> Mpair;
    QHash<QString, Mpair> m_totalMsgs;
    QMutex m_mutex;
};

#endif // TOTALMESSAGE_H
