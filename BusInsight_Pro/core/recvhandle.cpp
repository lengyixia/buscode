#include "recvhandle.h"
#include "wizbus_basic.h"
#include "busdataframe.h"
#include <QDebug>

RecvHandle::RecvHandle(QObject *parent)
    : QObject(parent)
{
    int ret = wbCreateRecvHandle(&m_handle,5000);
    qDebug() << "wbCreateRecvHandle:" << ret;
}

void RecvHandle::onRecvNewMsg(const std::vector<std::shared_ptr<RxDataMessage> > &msgs)
{
    std::vector<std::shared_ptr<BusDataFrame>> dataframes;
    dataframes.reserve(msgs.size());
    for(auto msg : msgs)
    {
        qDebug() << msg->protocol;
        auto type = BusDataFrame::FrameType(msg->protocol);
        dataframes.push_back(std::make_shared<BusDataFrame>(type,msg));
    }
    emit readyRead(dataframes);
}
