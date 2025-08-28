#include "service_FD.h"
#include "ui_service_FD.h"
#include <QFileDialog>
#include "appmessagebox.h"
#include "diagnosewindow.h"
#include "wizbus_can.h"
#include "wizbus_docan.h"
#include "wizbus_dolin.h"
#include "ServiceInfo.h"
#include "utils.h"
#include <QTime>
#include <QThread>
#include <QtEndian>

const int maxRecvTime =2000;

quint8 calculateChecksum(const QByteArray &data,int dataSize)
{
    int actualSize=qMin(dataSize, data.size());
    if (actualSize<=0)
    {
        return 0;
    }
    quint32 sum=0;
    for (int i=0;i<actualSize;++i)
    {
        sum+=static_cast<quint8>(data.at(i));
    }
    return static_cast<quint8>(sum & 0xFF);
}

QByteArray toBigEndian(uint32_t value)
{
    QByteArray byteArray;
    QDataStream stream(&byteArray,QIODevice::WriteOnly);
    stream.setByteOrder(QDataStream::BigEndian);
    stream << value; // 写入数据，自动按设置的字节序转换
    return byteArray;
}

Service_FD::Service_FD(ModelItem* item,QWidget *parent)
    : ServiceBase(item,parent)
    , ui(new Ui::Service_FD)
{
    ui->setupUi(this);
    //初始化
    QStringList identifierList;
    for(uint16_t i=0;i<0xff;i++)
    {
        identifierList<<"0x"+QString("%1").arg(i,2,16,QLatin1Char('0'));
    }
    ui->cmbDataFormatIdentifier0xFD->addItems(identifierList);
    if(item->p_downloadContentList->size()==0)
    {
        ui->leAddressAndLengthFormatIdentifier0xFD->setText("0x22");
        ui->cmbDataFormatIdentifier0xFD->setCurrentIndex(0x00);
    }
    ui->tableWidget->verticalHeader()->setSectionResizeMode(QHeaderView::ResizeToContents);
    connect(ui->launch,&QPushButton::clicked,this,&ServiceBase::launch);
    ui->serviceName->setText(item->Name);
    connect(ui->serviceName,&QLineEdit::editingFinished,this,&ServiceBase::setName);
}

Service_FD::~Service_FD()
{
    delete ui;  
}

QByteArray Service_FD::hexString2ByteArray(const QString &s)
{
    return QByteArray::fromHex(s.toLatin1());
}

void Service_FD::startDiagnose(int protocol,const QByteArray &name,int option,const ModelItem *tmpitem)
{
    CodeString resultCode;
    QString retString;
    if(tmpitem->p_downloadContentList==nullptr)
    {
        return;
    }
    for(auto& data:*(tmpitem->p_downloadContentList))
    {
        //发送"$34 - Request Download"服务
        ModelItem item(tmpitem->m_window);
        item.serviceId=0x34;
        item.useDataKind=0;
        item.serviceData.append(data.dataFormatIdentifier);
        item.serviceData.append(data.addressIdentifier);
        QByteArray memAddressArray(data.memAddress);
        std::reverse(memAddressArray.begin(),memAddressArray.end());
        QByteArray memSizeArray(data.memSize);
        std::reverse(memSizeArray.begin(),memSizeArray.end());
        item.serviceData.append(memAddressArray);
        item.serviceData.append(memSizeArray);
        item.useDataKind=2;
        QByteArray arr=item.getTxData();

        switch(protocol){
        case 0: //CAN
        {
            uint8_t recvNRC78=0;
            uint8_t respData[4096];
            uint16_t respLen=4096;
            wbSetDoCanIds(name.data(),tmpitem->internalRequestId,tmpitem->intermalResponseId);
            int ret=wbSendDoCanDataWaitResp(name.data(),(wb_uint8_t*)arr.data(),arr.size(),option,
                                            1000,true,1000,10000,&recvNRC78,respData,&respLen);
            if(ret)
            {
                if(tmpitem->m_window->getIsDignosing())
                {
                    tmpitem->m_window->stopGrpService();
                }
                return;
            }
            parseReturnCodeToString(ret,resultCode);
            retString=QString("[%1]%2").arg(ret).arg(QString(resultCode));
            QString time=QTime::currentTime().toString("hh:mm:ss.zzz");
            QString serviceName;
            tmpitem->getDiagnosticServicePath(serviceName);
            QMetaObject::invokeMethod(tmpitem->m_window,"showDiagnoseData",
                                      Q_ARG(const QString&,time),
                                      Q_ARG(const QString&,serviceName),
                                      Q_ARG(const QByteArray&,QByteArray(arr.data(),arr.size())),
                                      Q_ARG(bool,false),
                                      Q_ARG(int,ret),
                                      Q_ARG(const QString&,retString)
                                      );
            parseReturnCodeToString(ret,resultCode);
            retString=QString("[%1]%2").arg(ret).arg(QString(resultCode));
            QMetaObject::invokeMethod(tmpitem->m_window,"showDiagnoseData",
                                      Q_ARG(const QString&,time),
                                      Q_ARG(const QString&,serviceName),
                                      Q_ARG(const QByteArray&,QByteArray((char*)respData,respLen)),
                                      Q_ARG(bool,true),
                                      Q_ARG(int,ret),
                                      Q_ARG(const QString&,retString)
                                      );
            QByteArray serviceData;
            QByteArray byteArray(reinterpret_cast<char*>(respData), respLen);
            if (byteArray.at(0)!=UDS_NEGATIVE_RESPONSE_SID)
            { // 正响应
                // e.g. 71(0x31+0x40) 01 02 03
                if (byteArray.size()>1)
                {
                    serviceData = byteArray.mid(1);
                }
            }
            else
            {
                if (byteArray.size() < 3) {  //负响应
                    if(tmpitem->m_window->getIsDignosing())
                    {
                        tmpitem->m_window->stopGrpService();
                    }
                    return;
                }
            }

            if (serviceData.size() <= 2) {
                if(tmpitem->m_window->getIsDignosing())
                {
                    tmpitem->m_window->stopGrpService();
                }
                return;
            }
            quint8 maxBufferLength=serviceData.front()>>4;
            if(maxBufferLength==0)
            {
                if(tmpitem->m_window->getIsDignosing())
                {
                    tmpitem->m_window->stopGrpService();
                }
                return;
            }
            serviceData=serviceData.mid(1);
            if(maxBufferLength!=serviceData.size())
            {
                if(tmpitem->m_window->getIsDignosing())
                {
                    tmpitem->m_window->stopGrpService();
                }
                return;
            }
            quint64 maxNumberOfBlockLength=0;
            if(maxBufferLength==1)
            {
                quint8 tmpMaxBlockSize;
                memcpy(&tmpMaxBlockSize,serviceData.data(),serviceData.size());
                maxNumberOfBlockLength=tmpMaxBlockSize;
            }
            else if(maxBufferLength==2)
            {
                quint16 tmpMaxBlockSize;
                std::reverse(serviceData.begin(),serviceData.end());
                memcpy(&tmpMaxBlockSize,serviceData.data(),serviceData.size());
                maxNumberOfBlockLength=tmpMaxBlockSize;
            }
            else if(maxBufferLength==4)
            {
                quint32 tmpMaxBlockSize;
                std::reverse(serviceData.begin(),serviceData.end());
                memcpy(&tmpMaxBlockSize,serviceData.data(),serviceData.size());
                maxNumberOfBlockLength=tmpMaxBlockSize;
            }
            else if(maxBufferLength==8)
            {
                quint64 tmpMaxBlockSize;
                std::reverse(serviceData.begin(),serviceData.end());
                memcpy(&tmpMaxBlockSize,serviceData.data(),serviceData.size());
                maxNumberOfBlockLength=tmpMaxBlockSize;
            }
            else
            {
                if(tmpitem->m_window->getIsDignosing())
                {
                    tmpitem->m_window->stopGrpService();
                }
                return;
            }

            // docan最多只能发送4096字节，超过4096字节，按4096处理
            if(maxNumberOfBlockLength>4096)
            {
                maxNumberOfBlockLength=4096;
            }

            //发送"$36 - Transfer Data"服务
            item.serviceId=0x36;
            item.useDataKind=2;
            item.serviceData.clear();
            int pos=0;
            quint8 blockSequence=1;
            while (pos<data.data.size())
            {
                QByteArray rawData=data.data.mid(pos,maxNumberOfBlockLength-2);
                pos+=(maxNumberOfBlockLength-2);
                item.serviceData.clear();
                item.serviceData.append(blockSequence);
                item.serviceData.append(rawData);
                // 根据自己定义的算法计算一个校验和，接收到服务器对36服务的肯定应答时，将传出的校验和与该校验和做比较
                quint8 checksum=calculateChecksum(rawData,rawData.size());
                QByteArray arr=item.getTxData();
                uint8_t recvNRC78=0;
                uint8_t respData[4096];
                uint16_t respLen=4096;
                wbSetDoCanIds(name.data(),tmpitem->internalRequestId,tmpitem->intermalResponseId);
                int ret=wbSendDoCanDataWaitResp(name.data(),(wb_uint8_t*)arr.data(),arr.size(),option,
                                                1000,true,1000,100000,&recvNRC78,respData,&respLen);
                if(ret)
                {
                    if(tmpitem->m_window->getIsDignosing())
                    {
                        tmpitem->m_window->stopGrpService();
                    }
                    return;
                }
                QString time=QTime::currentTime().toString("hh:mm:ss.zzz");
                parseReturnCodeToString(ret,resultCode);
                retString=QString("[%1]%2").arg(ret).arg(QString(resultCode));
                QMetaObject::invokeMethod(tmpitem->m_window,"showDiagnoseData",
                                          Q_ARG(const QString&,time),
                                          Q_ARG(const QString&,serviceName),
                                          Q_ARG(const QByteArray&,arr),
                                          Q_ARG(bool,false),
                                          Q_ARG(int,ret),Q_ARG(const QString&,retString));
//                assertRet(ret);
                // 自己计算一个checksum，与服务器传出的checksum做对比
                QByteArray response36((char*)respData,respLen);
                if(response36.size()<3)
                {
                    if(tmpitem->m_window->getIsDignosing())
                    {
                        tmpitem->m_window->stopGrpService();
                    }
                    return;
                }
                response36=response36.mid(1);
                quint8 blockNumber=response36.front();
                if(blockSequence!=blockNumber)
                {
                    if(tmpitem->m_window->getIsDignosing())
                    {
                        tmpitem->m_window->stopGrpService();
                    }
                    return;
                }
                response36=response36.mid(1);
                quint8 obtainedCk=response36.front();
                if(checksum!=obtainedCk)
                {
                    if(tmpitem->m_window->getIsDignosing())
                    {
                        tmpitem->m_window->stopGrpService();
                    }
                    return;
                }
                parseReturnCodeToString(ret,resultCode);
                retString=QString("[%1]%2").arg(ret).arg(QString(resultCode));
                QMetaObject::invokeMethod(tmpitem->m_window,"showDiagnoseData",
                                          Q_ARG(const QString&,time),
                                          Q_ARG(const QString&,serviceName),
                                          Q_ARG(const QByteArray&,QByteArray((char*)respData,respLen)),
                                          Q_ARG(bool,true),
                                          Q_ARG(int,ret),Q_ARG(const QString&,retString));

                blockSequence++;
                if (blockSequence % 0xFF == 0) {
                    QCoreApplication::processEvents();
                }
            }

            //发送$37 - Request Transfer Exit服务
            item.serviceId = 0x37;
            item.useDataKind=0;
            item.serviceData.clear();
            QByteArray arr=item.getTxData();
            {
                uint8_t recvNRC78=0;
                uint8_t respData[4096];
                uint16_t respLen=4096;
                wbSetDoCanIds(name.data(),tmpitem->internalRequestId,tmpitem->intermalResponseId);
                int ret=wbSendDoCanDataWaitResp(name.data(),(wb_uint8_t*)arr.data(),arr.size(),option,
                                                1000,true,1000,10000,&recvNRC78,respData,&respLen);
                time=QTime::currentTime().toString("hh:mm:ss.zzz");
                parseReturnCodeToString(ret,resultCode);retString=QString("[%1]%2").arg(ret).arg(QString(resultCode));
                QMetaObject::invokeMethod(tmpitem->m_window,"showDiagnoseData",
                                          Q_ARG(const QString&,time),
                                          Q_ARG(const QString&,serviceName),
                                          Q_ARG(const QByteArray&,arr),
                                          Q_ARG(bool,false),
                                          Q_ARG(int,ret),Q_ARG(const QString&,retString));
//                assertRet(ret);
                QThread::msleep(100);
                time=QTime::currentTime().toString("hh:mm:ss.zzz");
                parseReturnCodeToString(ret,resultCode);
                retString=QString("[%1]%2").arg(ret).arg(QString(resultCode));
                QMetaObject::invokeMethod(tmpitem->m_window,"showDiagnoseData",
                                          Q_ARG(const QString&,time),
                                          Q_ARG(const QString&,serviceName),
                                          Q_ARG(const QByteArray&,QByteArray((char*)respData,respLen)),
                                          Q_ARG(bool,true),
                                          Q_ARG(int,ret),Q_ARG(const QString&,retString));

                //判断是否是正反馈
//                assertRet(ret);
            }

        }
            break;
        case 1: //lin
        {
            int ret=wbSendDoLinData(name.data(),(wb_uint8_t*)arr.data(),arr.size());
            QString time=QTime::currentTime().toString("hh:mm:ss.zzz");
            parseReturnCodeToString(ret,resultCode);retString=QString("[%1]%2").arg(ret).arg(QString(resultCode));

            QString serviceName;
            tmpitem->getDiagnosticServicePath(serviceName);
            QMetaObject::invokeMethod(tmpitem->m_window,"showDiagnoseData",
                                      Q_ARG(const QString&,time),
                                      Q_ARG(const QString&,serviceName),
                                      Q_ARG(const QByteArray&,name),
                                      Q_ARG(bool,false),
                                      Q_ARG(int,ret),Q_ARG(const QString&,retString));
//            assertRet(ret);
            QThread::msleep(option);
            wb_uint8_t id ,nad;
            wb_uint8_t response[4096];
            wb_uint16_t sz=sizeof(response);
            ret=wbRecvDoLinData(name.data(),&id,&nad,response,&sz,maxRecvTime);
            time=QTime::currentTime().toString("hh:mm:ss.zzz");
            parseReturnCodeToString(ret,resultCode);retString=QString("[%1]%2").arg(ret).arg(QString(resultCode));

            QMetaObject::invokeMethod(tmpitem->m_window,"showDiagnoseData",
                                      Q_ARG(const QString&,time),
                                      Q_ARG(const QString&,serviceName),
                                      Q_ARG(const QByteArray&,QByteArray((char*)response,sz)),
                                      Q_ARG(bool,true),
                                      Q_ARG(int,ret),Q_ARG(const QString&,retString));


            //判断是否正反馈
//            assertRet(ret);
            QByteArray m_data;
            QByteArray byteArray(reinterpret_cast<char*>(response), sz);
            if (byteArray.at(0) != UDS_NEGATIVE_RESPONSE_SID) { // 正响应
                // e.g. 71(0x31+0x40) 01 02 03
                if (byteArray.size() > 1) {
                    m_data = byteArray.mid(1);
                }
            } else {
                if (byteArray.size() < 3) {  //负响应
                    if(tmpitem->m_window->getIsDignosing())
                    {
                        tmpitem->m_window->stopGrpService();
                    }
                    return;
                }
            }

            if (m_data.size() <= 2) {
                if(tmpitem->m_window->getIsDignosing())
                {
                    tmpitem->m_window->stopGrpService();
                }
                return;
            }

            QByteArray maxNumberOfBlockLengthBa = m_data.right(m_data.size() - 2);
            quint32 maxNumberOfBlockLength = Utils::Base::byteArray2Ux(maxNumberOfBlockLengthBa, maxNumberOfBlockLengthBa.size());
            if (maxNumberOfBlockLength == 0) {
                if(tmpitem->m_window->getIsDignosing())
                {
                    tmpitem->m_window->stopGrpService();
                }
                return;
            }

            //发送"$36 - Transfer Data"服务
            item.serviceId = 0x36;
            item.useDataKind=0;
            item.serviceData.clear();
            int pos = 0;
            quint8 blockSequence = 1;
            while (pos < data.data.size()) {
                QByteArray rawData = data.data.mid(pos, maxNumberOfBlockLength - 2);
                pos += (maxNumberOfBlockLength - 2);

                item.serviceData.append(blockSequence);
                item.serviceData.append(rawData);
                QByteArray arr=item.getTxData();

                int ret=wbSendDoLinData(name.data(),(wb_uint8_t*)arr.data(),arr.size());
                QString time=QTime::currentTime().toString("hh:mm:ss.zzz");
                parseReturnCodeToString(ret,resultCode);retString=QString("[%1]%2").arg(ret).arg(QString(resultCode));

                QMetaObject::invokeMethod(tmpitem->m_window,"showDiagnoseData",
                                          Q_ARG(const QString&,time),
                                          Q_ARG(const QString&,serviceName),
                                          Q_ARG(const QByteArray&,name),
                                          Q_ARG(bool,false),
                                          Q_ARG(int,ret),Q_ARG(const QString&,retString));
//                assertRet(ret);
                QThread::msleep(option);
                wb_uint8_t id ,nad;
                wb_uint8_t response[4096];
                wb_uint16_t sz=sizeof(response);
                ret=wbRecvDoLinData(name.data(),&id,&nad,response,&sz,maxRecvTime);
                time=QTime::currentTime().toString("hh:mm:ss.zzz");
                parseReturnCodeToString(ret,resultCode);retString=QString("[%1]%2").arg(ret).arg(QString(resultCode));

                QMetaObject::invokeMethod(tmpitem->m_window,"showDiagnoseData",
                                          Q_ARG(const QString&,time),
                                          Q_ARG(const QString&,serviceName),
                                          Q_ARG(const QByteArray&,QByteArray((char*)response,sz)),
                                          Q_ARG(bool,true),
                                          Q_ARG(int,ret),Q_ARG(const QString&,retString));

                //判断是否超时
//                assertRet(ret);
                blockSequence++;
                if (blockSequence % 0xFF == 0) {
                    QCoreApplication::processEvents();
                }
            }

            //发送$37 - Request Transfer Exit服务
            item.serviceId = 0x37;
            item.useDataKind=0;
            item.serviceData.clear();
            QByteArray arr=item.getTxData();
            {
                int ret=wbSendDoLinData(name.data(),(wb_uint8_t*)arr.data(),arr.size());
                time=QTime::currentTime().toString("hh:mm:ss.zzz");
                parseReturnCodeToString(ret,resultCode);retString=QString("[%1]%2").arg(ret).arg(QString(resultCode));

                QMetaObject::invokeMethod(tmpitem->m_window,"showDiagnoseData",
                                          Q_ARG(const QString&,time),
                                          Q_ARG(const QString&,serviceName),
                                          Q_ARG(const QByteArray&,name),
                                          Q_ARG(bool,false),
                                          Q_ARG(int,ret),Q_ARG(const QString&,retString));
//                assertRet(ret);
                QThread::msleep(option);
                wb_uint8_t id ,nad;
                wb_uint8_t response[4096];
                wb_uint16_t sz=sizeof(response);
                ret=wbRecvDoLinData(name.data(),&id,&nad,response,&sz,maxRecvTime);
                time=QTime::currentTime().toString("hh:mm:ss.zzz");
                parseReturnCodeToString(ret,resultCode);retString=QString("[%1]%2").arg(ret).arg(QString(resultCode));

                QMetaObject::invokeMethod(tmpitem->m_window,"showDiagnoseData",
                                          Q_ARG(const QString&,time),
                                          Q_ARG(const QString&,serviceName),
                                          Q_ARG(const QByteArray&,QByteArray((char*)response,sz)),
                                          Q_ARG(bool,true),
                                          Q_ARG(int,ret),Q_ARG(const QString&,retString));

                //判断是否是正反馈
//                assertRet(ret);
            }
        }
        break;

        case 2:
        {
            int ackType=-1,nackCode=-1;
            char response[4096];
            int respSz=sizeof(response);
            int realRetSize{0};

            int ret=sendRequestWaitResponse(tmpitem->m_window->getInstance(),
                                            tmpitem->serviceId,
                                            arr.data()+1,
                                            arr.size()-1
                                            ,&ackType,
                                            &nackCode,
                                            response,
                                            respSz,
                                            &realRetSize);
            QString time=QTime::currentTime().toString("hh:mm:ss.zzz");
            parseDoIpReturnCodeToString(ret,resultCode);retString=QString("[%1]%2").arg(ret).arg(QString(resultCode));

            QString serviceName;
            tmpitem->getDiagnosticServicePath(serviceName);
            QMetaObject::invokeMethod(tmpitem->m_window,"showDiagnoseData",
                                      Q_ARG(const QString&,time),
                                      Q_ARG(const QString&,serviceName),
                                      Q_ARG(const QByteArray&,name),
                                      Q_ARG(bool,false),
                                      Q_ARG(int,ret),Q_ARG(const QString&,retString));
//            assertRet(ret);
            QMetaObject::invokeMethod(tmpitem->m_window,"showDiagnoseData",
                                      Q_ARG(const QString&,time),
                                      Q_ARG(const QString&,serviceName),
                                      Q_ARG(const QByteArray&,QByteArray((char*)response,realRetSize)),
                                      Q_ARG(bool,true),
                                      Q_ARG(int,ret),Q_ARG(const QString&,retString));

            QByteArray m_data;
            QByteArray byteArray(reinterpret_cast<char*>(response), realRetSize);
            if (byteArray.at(0) != UDS_NEGATIVE_RESPONSE_SID) { // 正响应
                // e.g. 71(0x31+0x40) 01 02 03
                if (byteArray.size() > 1) {
                    m_data = byteArray.mid(1);
                }
            } else {
                if (byteArray.size() < 3) {  //负响应
                    if(tmpitem->m_window->getIsDignosing())
                    {
                        tmpitem->m_window->stopGrpService();
                    }
                    return;
                }
            }

            if (m_data.size() <= 2) {
                if(tmpitem->m_window->getIsDignosing())
                {
                    tmpitem->m_window->stopGrpService();
                }
                return;
            }

            QByteArray maxNumberOfBlockLengthBa = m_data.right(m_data.size() - 2);
            quint32 maxNumberOfBlockLength = Utils::Base::byteArray2Ux(maxNumberOfBlockLengthBa, maxNumberOfBlockLengthBa.size());
            if (maxNumberOfBlockLength == 0) {
                if(tmpitem->m_window->getIsDignosing())
                {
                    tmpitem->m_window->stopGrpService();
                }
                return;
            }

            //发送"$36 - Transfer Data"服务
            item.serviceId = 0x36;
            item.useDataKind=0;
            item.serviceData.clear();
            int pos = 0;
            quint8 blockSequence = 1;
            while (pos < data.data.size()) {
                QByteArray rawData = data.data.mid(pos, maxNumberOfBlockLength - 2);
                pos += (maxNumberOfBlockLength - 2);

                item.serviceData.append(blockSequence);
                item.serviceData.append(rawData);
                QByteArray arr=item.getTxData();
                nackCode=-1,ackType=-1;

                int ret=sendRequestWaitResponse(tmpitem->m_window->getInstance(),tmpitem->serviceId,arr.data()+1,arr.size()-1
                                                ,&ackType,&nackCode,response,respSz,&realRetSize);
                QString time=QTime::currentTime().toString("hh:mm:ss.zzz");
                parseDoIpReturnCodeToString(ret,resultCode);retString=QString("[%1]%2").arg(ret).arg(QString(resultCode));

                QMetaObject::invokeMethod(tmpitem->m_window,"showDiagnoseData",
                                          Q_ARG(const QString&,time),
                                          Q_ARG(const QString&,serviceName),
                                          Q_ARG(const QByteArray&,name),
                                          Q_ARG(bool,false),
                                          Q_ARG(int,ret),Q_ARG(const QString&,retString));
//                assertRet(ret);
                time=QTime::currentTime().toString("hh:mm:ss.zzz");
                QMetaObject::invokeMethod(tmpitem->m_window,"showDiagnoseData",
                                          Q_ARG(const QString&,time),
                                          Q_ARG(const QString&,serviceName),
                                          Q_ARG(const QByteArray&,QByteArray((char*)response,realRetSize)),
                                          Q_ARG(bool,true),
                                          Q_ARG(int,ret),Q_ARG(const QString&,retString));
                blockSequence++;
                if (blockSequence % 0xFF == 0) {
                    QCoreApplication::processEvents();
                }
            }

            //发送$37 - Request Transfer Exit服务
            item.serviceId = 0x37;
            item.useDataKind=0;
            item.serviceData.clear();
            QByteArray arr=item.getTxData();
            {
                ackType=-1,nackCode=-1;
                int ret=sendRequestWaitResponse(tmpitem->m_window->getInstance(),tmpitem->serviceId,arr.data()+1,arr.size()-1
                                                ,&ackType,&nackCode,response,respSz,&realRetSize);
                time=QTime::currentTime().toString("hh:mm:ss.zzz");
                parseDoIpReturnCodeToString(ret,resultCode);retString=QString("[%1]%2").arg(ret).arg(QString(resultCode));

                QMetaObject::invokeMethod(tmpitem->m_window,"showDiagnoseData",
                                          Q_ARG(const QString&,time),
                                          Q_ARG(const QString&,serviceName),
                                          Q_ARG(const QByteArray&,name),
                                          Q_ARG(bool,false),
                                          Q_ARG(int,ret),Q_ARG(const QString&,retString));
//                assertRet(ret);
                QThread::msleep(option);
                time=QTime::currentTime().toString("hh:mm:ss.zzz");
                QMetaObject::invokeMethod(tmpitem->m_window,"showDiagnoseData",
                                          Q_ARG(const QString&,time),
                                          Q_ARG(const QString&,serviceName),
                                          Q_ARG(const QByteArray&,QByteArray((char*)response,realRetSize)),
                                          Q_ARG(bool,true),
                                          Q_ARG(int,ret),Q_ARG(const QString&,retString));

                //判断是否是正反馈
//                assertRet(ret);

           }
        }
    return;
        }
    }
}

void Service_FD::on_pbLoadFirmware0xFD_clicked()
{
    QString fileName = QFileDialog::getOpenFileName(this,
                                                    tr("Open Firmware"),
                                                    "",
                                                    tr("Firmware (*.hex *.bin *.s19)"));
    delete item->p_downloadContentList;
    item->p_downloadContentList=new QList<DownloadContent>;
    auto result=parseFileToDownloadInfo(fileName,*item->p_downloadContentList);
    if(result)
    {
        QMessageBox::warning(this,tr("Warning"),tr("File parsing failed. Check file validity."));
        return;
    }
    ui->leBinFileFullName0xFD->setText(fileName);
    updatePageInfoByLoadedFile();
}

int Service_FD::parseFileToDownloadInfo(const QString &fileName, QList<DownloadContent> &ret)
{
    if (fileName.endsWith("bin", Qt::CaseInsensitive))
    {
        DownloadContent dt;
        QFile file(fileName);
        if (!file.open(QIODevice::ReadOnly)) {
            return -1;
        }
        // bin文件memAddress刚开始默认为0x0000，memSize
        quint8 aalFormatIndetifier=ui->leAddressAndLengthFormatIdentifier0xFD->text().toUInt(nullptr,16);
        quint8 memAddressLength=aalFormatIndetifier>>4;
        quint8 memSizeLength=aalFormatIndetifier&0x0f;
        quint64 fileSize=file.size();
        memSizeLength=2;
        if(fileSize>65535)
        {
            memSizeLength=4;
        }
        if(fileSize>4294967295)
        {
            memSizeLength=8;
        }
        aalFormatIndetifier=memAddressLength<<4|memSizeLength;
        dt.addressIdentifier=aalFormatIndetifier;
        ui->leAddressAndLengthFormatIdentifier0xFD->setText("0x"+QString("%1").arg(aalFormatIndetifier,2,16,QLatin1Char('0')));
        dt.dataFormatIdentifier=ui->cmbDataFormatIdentifier0xFD->currentIndex();
        dt.memAddress.clear();
        dt.memAddress.append(hexString2ByteArray(QString("%1").arg(0,memAddressLength*2,16,QLatin1Char('0'))));
        dt.memSize.clear();
        dt.memSize.append(hexString2ByteArray(QString("%1").arg(fileSize,memSizeLength*2,16,QLatin1Char('0'))));
        dt.fileName=fileName;

        QDataStream stream(&file);
        dt.data.resize(file.size());
        stream.readRawData(dt.data.data(), file.size());
        qDebug()<<dt.data.toHex();
        ret.append(dt);
    }
    else if (fileName.endsWith("hex", Qt::CaseInsensitive)) {

        QString program = "srec_cat.exe";
        QFileInfo fileInfo(fileName);
        QFileInfo programInfo(program);
        if (!programInfo.exists()) {
            //            AppMessageBox::information(nullptr,tr("Tip"),tr("There are added signals that have been ignored."));
            return -1;
        }
        QString outputfileName = fileInfo.absolutePath() +"/"+ fileInfo.baseName() + ".s19";
        QStringList args;
        QSharedPointer<QProcess> m_process(new QProcess());
        args.append(fileName);
        args.append("-intel");
        args.append("-output");
        args.append(outputfileName);
        args.append("-Motorola");
        args.append("-address-length=3");
        m_process->start(program, args);
        parseFileToDownloadInfo(outputfileName,ret);
    }
    else if (fileName.endsWith("s19", Qt::CaseInsensitive))
    {
//        QSharedPointer<SrecFile> m_pFullSrecordFile(new SrecFile());
//        if (m_pFullSrecordFile->load("DllPath") == -1) {
//            return -1;
//        }

//        QByteArray block;
//        quint32 startAddr = 0;
//        int index = 0;
//        while (m_pFullSrecordFile->getNextContinuousBlock(&startAddr, &block) != -1)
//        {
//            PDownloadContent tmpDownloadContent(new DownloadContent);
//            if(index==0)
//            {
//                tmpDownloadContent->dataFormatIdentifier = m_addressAndLengthFormatIdentifier;
//                tmpDownloadContent->addressIdentifier = m_dataFormatIdentifier;
//                tmpDownloadContent->memAddress = Utils::Base::hexString2ByteArray(QString::number(startAddr, 16));
//                tmpDownloadContent->memSize = Utils::Base::hexString2ByteArray(QString::number(block.size(), 16));
//                tmpDownloadContent->data.append(block);

//                quint8 memAddressLength = m_addressAndLengthFormatIdentifier & 0x0F;
//                tmpDownloadContent->memAddress = tmpDownloadContent->memAddress.rightJustified(memAddressLength, 0, true);

//                quint8 memAddrSizeLength = (m_addressAndLengthFormatIdentifier >> 4) & 0x0F;
//                tmpDownloadContent->memSize = tmpDownloadContent->memSize.rightJustified(memAddrSizeLength, 0, true);
//            }
//            else
//            {
//                tmpDownloadContent->dataFormatIdentifier = m_addressAndLengthFormatIdentifier;
//                tmpDownloadContent->addressIdentifier = m_dataFormatIdentifier;
//                tmpDownloadContent->memAddress = Utils::Base::hexString2ByteArray(QString::number(startAddr, 16));
//                tmpDownloadContent->memSize = Utils::Base::hexString2ByteArray(QString::number(block.size(), 16));
//                tmpDownloadContent->data.append(block);
//            }
//            ret.push_back(tmpDownloadContent);
//            startAddr = startAddr + block.size();

//            index++;
//        }
    }
    return 0;
}

void Service_FD::updatePageInfoByLoadedFile()
{
    if(item->p_downloadContentList==nullptr)
        return;
    ui->tableWidget->setRowCount(item->p_downloadContentList->size());
    for(int i=0;i<item->p_downloadContentList->size();i++)
    {
        DownloadContent downloadContent=item->p_downloadContentList->at(i);
        QTableWidgetItem *memAddressItem=new QTableWidgetItem("0x"+QString::fromUtf8(downloadContent.memAddress.toHex().toUpper()));
        QTableWidgetItem *memSizeItem=new QTableWidgetItem("0x"+QString::fromUtf8(downloadContent.memSize.toHex().toUpper()));
        ui->tableWidget->setItem(i,0,memAddressItem);
        ui->tableWidget->setItem(i,1,memSizeItem);
        memSizeItem->setFlags(memSizeItem->flags()&(~Qt::ItemIsEditable));
    }
}

void Service_FD::on_tableWidget_itemChanged(QTableWidgetItem *clickeditem)
{
    int row=clickeditem->row();
    int col=clickeditem->column();
    // hex,s19文件不能进行更改
    if(row>0||row>item->p_downloadContentList->size()||col!=0)
        return;
    quint8 aafi=ui->leAddressAndLengthFormatIdentifier0xFD->text().toUInt(nullptr,16);
    QString dataStr=clickeditem->text();
    if(dataStr.contains("0x"))
    {
        dataStr.remove("0x");
    }
    QByteArray memAddressArray=hexString2ByteArray(dataStr);
    quint8 memAddressLen=memAddressArray.size();
    aafi&=0x0f;
    aafi|=memAddressLen<<4;
    if(memAddressArray.size()<memAddressLen)
    {
        QByteArray tmpArray;
        QString tmpStr('0',(memAddressLen-memAddressArray.size())*2);
        tmpArray.append(hexString2ByteArray(tmpStr));
    }
    else
    {
        int diffSize=memAddressArray.size()-memAddressLen;
        while(diffSize--)
        {
            memAddressArray.remove(0,1);
        }
    }
    (*item->p_downloadContentList)[row].memAddress.clear();
    (*item->p_downloadContentList)[row].memAddress.append(memAddressArray);
    ui->leAddressAndLengthFormatIdentifier0xFD->setText("0x"+QString("%1").arg(aafi,2,16,QLatin1Char('0')));
}
