#include "canobject.h"
#include "busdataframe.h"

CanObject::CanObject(QObject *parent)
    :QObject(parent)
{
}

void CanObject::onRecvNewMsg(const std::vector<std::shared_ptr<RxDataMessage> > &msgs)
{
    std::vector<std::shared_ptr<BusDataFrame>> dataframes;
    for(int i =0;i<msgs.size();++i)
    {
        std::shared_ptr<BusDataFrame> frame(new BusDataFrame(BusDataFrame::FrameType::Can,msgs[i]));
        dataframes.push_back(frame);
    }
    emit readyRead(dataframes);
}
