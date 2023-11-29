#include "linobject.h"
#include "busdataframe.h"
#include <QDebug>

LinObject::LinObject(QObject *parent)
    : QObject(parent)
{
}

void LinObject::onRecvNewMsg(const std::vector<std::shared_ptr<wizbus::RxDataMessage> > &msgs)
{
    std::vector<std::shared_ptr<BusDataFrame>> dataframes;
    for(int i =0;i<msgs.size();++i)
    {
//        std::shared_ptr<BusDataFrame> frame(new BusDataFrame(BusDataFrame::FrameType::Can,msgs[i]));
//        dataframes.push_back(frame);
        qDebug() << msgs[i]->m_Id.linId.linId;
    }
//    emit readyRead(dataframes);
}
