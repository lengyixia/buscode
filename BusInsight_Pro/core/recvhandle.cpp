#include "recvhandle.h"
#include "busdataframe.h"
#include "projectobject.h"

#include <QDebug>
#include <QThread>

#include "wizbus_basic.h"

RecvHandle::RecvHandle(QObject *parent)
    : QObject(parent)
{
    int ret = wbCreateRecvHandle(&m_handle,20000);
    qDebug() << "wbCreateRecvHandle:" << ret;
}

void RecvHandle::onRecvNewMsg(const std::vector<std::shared_ptr<RxDataMessage> > &msgs)
{
    std::vector<std::shared_ptr<BusDataFrame>> dataframes;
    dataframes.reserve(msgs.size());
    for(auto &msg : msgs)
    {
        dataframes.push_back(std::make_shared<BusDataFrame>(msg));
    }
    emit readyRead(dataframes);
}
