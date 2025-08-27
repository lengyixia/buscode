#include "service_FD.h"
#include "ui_service_FD.h"
#include <QFileDialog>
#include "appmessagebox.h"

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
        ui->leAddressAndLengthFormatIdentifier0xFD->setText("0x00");
        ui->cmbDataFormatIdentifier0xFD->setCurrentIndex(0x00);
    }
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

void Service_FD::startDiagnose(const ModelItem *tmpitem)
{
    setServiceState(RUNNING);
    QList<PDownloadContent> dataTotx;
    if(parseFileToDownloadInfo(DllPath,dataTotx)!=0)//解析失败
    {
        if(m_window->getIsDignosing())
        {
            m_window->stopGrpService();
        }
        return;
    }
    for(auto& data:dataTotx)
    {
        //发送"$34 - Request Download"服务
        ModelItem item(this->m_window);
        item.serviceId=0x34;
        item.useDataKind=0;
        item.serviceData.append(serviceData);
        item.serviceData.append(userDefineData);
        item.serviceData.append(userDefineData2);
        item.serviceData.append(data->memSize);
        QByteArray arr=item.getTxData();

        switch(protocol){
        case 0: //CAN
        {
            wbSetDoCanIds(name.data(),internalRequestId,intermalResponseId);
            int ret=wbSendDoCanData(name.data(),(wb_uint8_t*)arr.data(),arr.size(),option);
            parseReturnCodeToString(ret,resultCode);retString=QString("[%1]%2").arg(ret).arg(QString(resultCode));
            QString time=QTime::currentTime().toString("hh:mm:ss.zzz");
            QString serviceName;
            getDiagnosticServicePath(serviceName);
            QMetaObject::invokeMethod(m_window,"showDiagnoseData",
                                      Q_ARG(const QString&,time),
                                      Q_ARG(const QString&,serviceName),
                                      Q_ARG(const QByteArray&,name),
                                      Q_ARG(bool,false),
                                      Q_ARG(int,ret),
                                      Q_ARG(const QString&,retString)
                                      );
            assertRet(ret);
            QThread::msleep(100);
            wb_uint8_t response[4096];
            wb_uint16_t sz=sizeof(response);
            ret=wbRecvDoCanData(name.data(),response,&sz,maxRecvTime);
            time=QTime::currentTime().toString("hh:mm:ss.zzz");
            parseReturnCodeToString(ret,resultCode);retString=QString("[%1]%2").arg(ret).arg(QString(resultCode));
            QMetaObject::invokeMethod(m_window,"showDiagnoseData",
                                      Q_ARG(const QString&,time),
                                      Q_ARG(const QString&,serviceName),
                                      Q_ARG(const QByteArray&,QByteArray((char*)response,sz)),
                                      Q_ARG(bool,true),
                                      Q_ARG(int,ret),
                                      Q_ARG(const QString&,retString)
                                      );
            //判断是否正反馈
            assertRet(ret);
            QByteArray m_data;
            QByteArray byteArray(reinterpret_cast<char*>(response), sz);
            if (byteArray.at(0) != UDS_NEGATIVE_RESPONSE_SID) { // 正响应
                // e.g. 71(0x31+0x40) 01 02 03
                if (byteArray.size() > 1) {
                    m_data = byteArray.mid(1);
                }
            } else {
                if (byteArray.size() < 3) {  //负响应
                    if(m_window->getIsDignosing())
                    {
                        m_window->stopGrpService();
                    }
                    return;
                }
            }

            if (m_data.size() <= 2) {
                if(m_window->getIsDignosing())
                {
                    m_window->stopGrpService();
                }
                return;
            }

            QByteArray maxNumberOfBlockLengthBa = m_data.right(m_data.size() - 2);
            quint32 maxNumberOfBlockLength = Utils::Base::byteArray2Ux(maxNumberOfBlockLengthBa, maxNumberOfBlockLengthBa.size());
            if (maxNumberOfBlockLength == 0) {
                if(m_window->getIsDignosing())
                {
                    m_window->stopGrpService();
                }
                return;
            }

            //发送"$36 - Transfer Data"服务
            item.serviceId = 0x36;
            item.useDataKind=0;
            item.serviceData.clear();
            int pos = 0;
            quint8 blockSequence = 1;
            while (pos < data->data.size()) {
                QByteArray rawData = data->data.mid(pos, maxNumberOfBlockLength - 2);
                pos += (maxNumberOfBlockLength - 2);

                item.serviceData.append(blockSequence);
                item.serviceData.append(rawData);
                QByteArray arr=item.getTxData();

                wbSetDoCanIds(name.data(),internalRequestId,intermalResponseId);
                int ret=wbSendDoCanData(name.data(),(wb_uint8_t*)arr.data(),arr.size(),option);
                QString time=QTime::currentTime().toString("hh:mm:ss.zzz");
                parseReturnCodeToString(ret,resultCode);retString=QString("[%1]%2").arg(ret).arg(QString(resultCode));
                QMetaObject::invokeMethod(m_window,"showDiagnoseData",
                                          Q_ARG(const QString&,time),
                                          Q_ARG(const QString&,serviceName),
                                          Q_ARG(const QByteArray&,name),
                                          Q_ARG(bool,false),
                                          Q_ARG(int,ret),Q_ARG(const QString&,retString));
                assertRet(ret);
                QThread::msleep(100);
                wb_uint8_t response[4096];
                wb_uint16_t sz=sizeof(response);
                ret=wbRecvDoCanData(name.data(),response,&sz,maxRecvTime);
                time=QTime::currentTime().toString("hh:mm:ss.zzz");
                parseReturnCodeToString(ret,resultCode);retString=QString("[%1]%2").arg(ret).arg(QString(resultCode));
                QMetaObject::invokeMethod(m_window,"showDiagnoseData",
                                          Q_ARG(const QString&,time),
                                          Q_ARG(const QString&,serviceName),
                                          Q_ARG(const QByteArray&,QByteArray((char*)response,sz)),
                                          Q_ARG(bool,true),
                                          Q_ARG(int,ret),Q_ARG(const QString&,retString));

                //判断是否超时
                assertRet(ret);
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
                wbSetDoCanIds(name.data(),internalRequestId,intermalResponseId);
                ret=wbSendDoCanData(name.data(),(wb_uint8_t*)arr.data(),arr.size(),option);
                time=QTime::currentTime().toString("hh:mm:ss.zzz");
                parseReturnCodeToString(ret,resultCode);retString=QString("[%1]%2").arg(ret).arg(QString(resultCode));
                QMetaObject::invokeMethod(m_window,"showDiagnoseData",
                                          Q_ARG(const QString&,time),
                                          Q_ARG(const QString&,serviceName),
                                          Q_ARG(const QByteArray&,name),
                                          Q_ARG(bool,false),
                                          Q_ARG(int,ret),Q_ARG(const QString&,retString));
                assertRet(ret);
                QThread::msleep(100);
                wb_uint8_t response[4096];
                wb_uint16_t sz=sizeof(response);
                ret=wbRecvDoCanData(name.data(),response,&sz,maxRecvTime);
                time=QTime::currentTime().toString("hh:mm:ss.zzz");
                parseReturnCodeToString(ret,resultCode);retString=QString("[%1]%2").arg(ret).arg(QString(resultCode));
                QMetaObject::invokeMethod(m_window,"showDiagnoseData",
                                          Q_ARG(const QString&,time),
                                          Q_ARG(const QString&,serviceName),
                                          Q_ARG(const QByteArray&,QByteArray((char*)response,sz)),
                                          Q_ARG(bool,true),
                                          Q_ARG(int,ret),Q_ARG(const QString&,retString));

                //判断是否是正反馈
                assertRet(ret);
            }

        }
            break;
        case 1: //lin
        {
            int ret=wbSendDoLinData(name.data(),(wb_uint8_t*)arr.data(),arr.size());
            QString time=QTime::currentTime().toString("hh:mm:ss.zzz");
            parseReturnCodeToString(ret,resultCode);retString=QString("[%1]%2").arg(ret).arg(QString(resultCode));

            QString serviceName;
            getDiagnosticServicePath(serviceName);
            QMetaObject::invokeMethod(m_window,"showDiagnoseData",
                                      Q_ARG(const QString&,time),
                                      Q_ARG(const QString&,serviceName),
                                      Q_ARG(const QByteArray&,name),
                                      Q_ARG(bool,false),
                                      Q_ARG(int,ret),Q_ARG(const QString&,retString));
            assertRet(ret);
            QThread::msleep(option);
            wb_uint8_t id ,nad;
            wb_uint8_t response[4096];
            wb_uint16_t sz=sizeof(response);
            ret=wbRecvDoLinData(name.data(),&id,&nad,response,&sz,maxRecvTime);
            time=QTime::currentTime().toString("hh:mm:ss.zzz");
            parseReturnCodeToString(ret,resultCode);retString=QString("[%1]%2").arg(ret).arg(QString(resultCode));

            QMetaObject::invokeMethod(m_window,"showDiagnoseData",
                                      Q_ARG(const QString&,time),
                                      Q_ARG(const QString&,serviceName),
                                      Q_ARG(const QByteArray&,QByteArray((char*)response,sz)),
                                      Q_ARG(bool,true),
                                      Q_ARG(int,ret),Q_ARG(const QString&,retString));


            //判断是否正反馈
            assertRet(ret);
            QByteArray m_data;
            QByteArray byteArray(reinterpret_cast<char*>(response), sz);
            if (byteArray.at(0) != UDS_NEGATIVE_RESPONSE_SID) { // 正响应
                // e.g. 71(0x31+0x40) 01 02 03
                if (byteArray.size() > 1) {
                    m_data = byteArray.mid(1);
                }
            } else {
                if (byteArray.size() < 3) {  //负响应
                    if(m_window->getIsDignosing())
                    {
                        m_window->stopGrpService();
                    }
                    return;
                }
            }

            if (m_data.size() <= 2) {
                if(m_window->getIsDignosing())
                {
                    m_window->stopGrpService();
                }
                return;
            }

            QByteArray maxNumberOfBlockLengthBa = m_data.right(m_data.size() - 2);
            quint32 maxNumberOfBlockLength = Utils::Base::byteArray2Ux(maxNumberOfBlockLengthBa, maxNumberOfBlockLengthBa.size());
            if (maxNumberOfBlockLength == 0) {
                if(m_window->getIsDignosing())
                {
                    m_window->stopGrpService();
                }
                return;
            }

            //发送"$36 - Transfer Data"服务
            item.serviceId = 0x36;
            item.useDataKind=0;
            item.serviceData.clear();
            int pos = 0;
            quint8 blockSequence = 1;
            while (pos < data->data.size()) {
                QByteArray rawData = data->data.mid(pos, maxNumberOfBlockLength - 2);
                pos += (maxNumberOfBlockLength - 2);

                item.serviceData.append(blockSequence);
                item.serviceData.append(rawData);
                QByteArray arr=item.getTxData();

                int ret=wbSendDoLinData(name.data(),(wb_uint8_t*)arr.data(),arr.size());
                QString time=QTime::currentTime().toString("hh:mm:ss.zzz");
                parseReturnCodeToString(ret,resultCode);retString=QString("[%1]%2").arg(ret).arg(QString(resultCode));

                QMetaObject::invokeMethod(m_window,"showDiagnoseData",
                                          Q_ARG(const QString&,time),
                                          Q_ARG(const QString&,serviceName),
                                          Q_ARG(const QByteArray&,name),
                                          Q_ARG(bool,false),
                                          Q_ARG(int,ret),Q_ARG(const QString&,retString));
                assertRet(ret);
                QThread::msleep(option);
                wb_uint8_t id ,nad;
                wb_uint8_t response[4096];
                wb_uint16_t sz=sizeof(response);
                ret=wbRecvDoLinData(name.data(),&id,&nad,response,&sz,maxRecvTime);
                time=QTime::currentTime().toString("hh:mm:ss.zzz");
                parseReturnCodeToString(ret,resultCode);retString=QString("[%1]%2").arg(ret).arg(QString(resultCode));

                QMetaObject::invokeMethod(m_window,"showDiagnoseData",
                                          Q_ARG(const QString&,time),
                                          Q_ARG(const QString&,serviceName),
                                          Q_ARG(const QByteArray&,QByteArray((char*)response,sz)),
                                          Q_ARG(bool,true),
                                          Q_ARG(int,ret),Q_ARG(const QString&,retString));

                //判断是否超时
                assertRet(ret);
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

                QMetaObject::invokeMethod(m_window,"showDiagnoseData",
                                          Q_ARG(const QString&,time),
                                          Q_ARG(const QString&,serviceName),
                                          Q_ARG(const QByteArray&,name),
                                          Q_ARG(bool,false),
                                          Q_ARG(int,ret),Q_ARG(const QString&,retString));
                assertRet(ret);
                QThread::msleep(option);
                wb_uint8_t id ,nad;
                wb_uint8_t response[4096];
                wb_uint16_t sz=sizeof(response);
                ret=wbRecvDoLinData(name.data(),&id,&nad,response,&sz,maxRecvTime);
                time=QTime::currentTime().toString("hh:mm:ss.zzz");
                parseReturnCodeToString(ret,resultCode);retString=QString("[%1]%2").arg(ret).arg(QString(resultCode));

                QMetaObject::invokeMethod(m_window,"showDiagnoseData",
                                          Q_ARG(const QString&,time),
                                          Q_ARG(const QString&,serviceName),
                                          Q_ARG(const QByteArray&,QByteArray((char*)response,sz)),
                                          Q_ARG(bool,true),
                                          Q_ARG(int,ret),Q_ARG(const QString&,retString));

                //判断是否是正反馈
                assertRet(ret);
            }
        }
        break;

        case 2:
        {
            int ackType=-1,nackCode=-1;
            char response[4096];
            int respSz=sizeof(response);
            int realRetSize{0};

            int ret=sendRequestWaitResponse(m_window->getInstance(),
                                            serviceId,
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
            getDiagnosticServicePath(serviceName);
            QMetaObject::invokeMethod(m_window,"showDiagnoseData",
                                      Q_ARG(const QString&,time),
                                      Q_ARG(const QString&,serviceName),
                                      Q_ARG(const QByteArray&,name),
                                      Q_ARG(bool,false),
                                      Q_ARG(int,ret),Q_ARG(const QString&,retString));
            assertRet(ret);
            QMetaObject::invokeMethod(m_window,"showDiagnoseData",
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
                    if(m_window->getIsDignosing())
                    {
                        m_window->stopGrpService();
                    }
                    return;
                }
            }

            if (m_data.size() <= 2) {
                if(m_window->getIsDignosing())
                {
                    m_window->stopGrpService();
                }
                return;
            }

            QByteArray maxNumberOfBlockLengthBa = m_data.right(m_data.size() - 2);
            quint32 maxNumberOfBlockLength = Utils::Base::byteArray2Ux(maxNumberOfBlockLengthBa, maxNumberOfBlockLengthBa.size());
            if (maxNumberOfBlockLength == 0) {
                if(m_window->getIsDignosing())
                {
                    m_window->stopGrpService();
                }
                return;
            }

            //发送"$36 - Transfer Data"服务
            item.serviceId = 0x36;
            item.useDataKind=0;
            item.serviceData.clear();
            int pos = 0;
            quint8 blockSequence = 1;
            while (pos < data->data.size()) {
                QByteArray rawData = data->data.mid(pos, maxNumberOfBlockLength - 2);
                pos += (maxNumberOfBlockLength - 2);

                item.serviceData.append(blockSequence);
                item.serviceData.append(rawData);
                QByteArray arr=item.getTxData();
                nackCode=-1,ackType=-1;

                int ret=sendRequestWaitResponse(m_window->getInstance(),serviceId,arr.data()+1,arr.size()-1
                                                ,&ackType,&nackCode,response,respSz,&realRetSize);
                QString time=QTime::currentTime().toString("hh:mm:ss.zzz");
                parseDoIpReturnCodeToString(ret,resultCode);retString=QString("[%1]%2").arg(ret).arg(QString(resultCode));

                QMetaObject::invokeMethod(m_window,"showDiagnoseData",
                                          Q_ARG(const QString&,time),
                                          Q_ARG(const QString&,serviceName),
                                          Q_ARG(const QByteArray&,name),
                                          Q_ARG(bool,false),
                                          Q_ARG(int,ret),Q_ARG(const QString&,retString));
                assertRet(ret);
                time=QTime::currentTime().toString("hh:mm:ss.zzz");
                QMetaObject::invokeMethod(m_window,"showDiagnoseData",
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
                int ret=sendRequestWaitResponse(m_window->getInstance(),serviceId,arr.data()+1,arr.size()-1
                                                ,&ackType,&nackCode,response,respSz,&realRetSize);
                time=QTime::currentTime().toString("hh:mm:ss.zzz");
                parseDoIpReturnCodeToString(ret,resultCode);retString=QString("[%1]%2").arg(ret).arg(QString(resultCode));

                QMetaObject::invokeMethod(m_window,"showDiagnoseData",
                                          Q_ARG(const QString&,time),
                                          Q_ARG(const QString&,serviceName),
                                          Q_ARG(const QByteArray&,name),
                                          Q_ARG(bool,false),
                                          Q_ARG(int,ret),Q_ARG(const QString&,retString));
                assertRet(ret);
                QThread::msleep(option);
                time=QTime::currentTime().toString("hh:mm:ss.zzz");
                QMetaObject::invokeMethod(m_window,"showDiagnoseData",
                                          Q_ARG(const QString&,time),
                                          Q_ARG(const QString&,serviceName),
                                          Q_ARG(const QByteArray&,QByteArray((char*)response,realRetSize)),
                                          Q_ARG(bool,true),
                                          Q_ARG(int,ret),Q_ARG(const QString&,retString));

                //判断是否是正反馈
                assertRet(ret);

           }
        }
    return;
}

void Service_FD::startDiagnose(const ModelItem &item)
{

}

void Service_FD::on_pbLoadFirmware0xFD_clicked()
{
    QString fileName = QFileDialog::getOpenFileName(this,
                                                    tr("Open Firmware"),
                                                    m_downloadfuncBlockFilePath,
                                                    tr("Firmware (*.hex *.bin *.s19)"));
    delete item->p_downloadContentList;
    item->p_downloadContentList=new QList<DownloadContent>;
    auto result=parseFileToDownloadInfo(fileName,*item->p_downloadContentList);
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
        QDataStream stream(&file);
        dt.data.resize(file.size());
        stream.readRawData(dt.data.data(), file.size());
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
