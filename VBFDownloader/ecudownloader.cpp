#include "ecudownloader.h"
#include "ui_ecudownloader.h"
#include "Debus_CAN.h"
#include "Debus_Common.h"
#include <math.h>
#include "mainwindow.h"
#include "activeperiodicmessage.h"
#include <QDebug>
#include <QMessageBox>
#include <QDir>

const QByteArray DefaultSession = QByteArrayLiteral("\x10\x01");
const QByteArray ProgrameSession = QByteArrayLiteral("\x10\x02");
const QByteArray EndTranster = QByteArrayLiteral("\x37\x00");

QStringList ECUDownloader::canChnUsedList;
QMutex ECUDownloader::mutex;

ECUDownloader::ECUDownloader(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::ECUDownloader)
{
    ui->setupUi(this);
    ui->progressBar->setRange(0, 100);
    ui->progressBar->setValue(0);
    defaultStyle=ui->plainTextEdit->styleSheet();
    connect(this,&ECUDownloader::runDownLoadStepInfo,this,[=](const QString& info,int state,int ret)
            {
        ui->plainTextEdit->appendPlainText(info);
        if(ret)
        {
            QString style("background-color: rgb(255, 0, 0);");
            ui->plainTextEdit->setStyleSheet(style);
        }
        else
            {
            if(state==0) //刚开始
            {
                ui->plainTextEdit->setStyleSheet(defaultStyle);
            }
            else if(state==1) //正在下载
            {
                QString style("background-color: rgb(0, 255, 255);");
                ui->plainTextEdit->setStyleSheet(style);
            }
            else if(state==2) //下载完成
            {
                QString style("background-color: rgb(0, 255, 0);");
                ui->plainTextEdit->setStyleSheet(style);
            }

        }
    });
}

ECUDownloader::~ECUDownloader()
{
    delete ui;
    if(logWriter)
    {
        delete logWriter;
        logWriter=nullptr;
    }
}

void ECUDownloader::setEcuName(const QString &name)
{
    ui->groupBox->setTitle(name);
}

QString ECUDownloader::getEcuName() const
{
    return ui->groupBox->title();
}

bool ECUDownloader::isEnable() const
{
    return ui->groupBox->isChecked();
}

QString ECUDownloader::getCanChnName() const
{
    if(downLoadIsRunning)
        return QString(chnNameArray);
    return ui->comboBox->currentText();
}
QString getCurentTimeStr()
{
    return QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss");
}
void ECUDownloader::startDownLoad()
{
    usedLogDir=MainWindow::getProgrameSettings().logDir;
    if(usedLogDir.isEmpty())
        usedLogDir="D:/DyProgameLog/VBFDownLoaderLog";
    QDir dir(usedLogDir);
    if(!dir.exists())
    {
        int ret=dir.mkpath(usedLogDir);
        qDebug()<<"mk ret:"<<ret;
    }

    if (!isEnable())
        return;
    if(downLoadIsRunning)
        return;
    if(downLoadThread.joinable())
        downLoadThread.join();
    chnNameArray = ui->comboBox->currentText().toLatin1().data();
    ui->testConnect->setEnabled(false);
    downLoadIsRunning=true;   
    ui->pushButton->setText("Stop");

    {
        QMutexLocker lock(&mutex);
        canChnUsedList<<QString(chnNameArray);
    }
    OpenCanChn(chnNameArray.data(),10000);
    setEcuParamit();
    ui->plainTextEdit->clear();
    QString str="***Download Start***";
    displayAndLog(str,0,0);
    ui->progressBar->setValue(0);
    downLoadThread=std::thread([this](){
        QString  displayStr;
        int ret=beforeDownLoad();
        if(ret)
            {
            displayStr=QString("%1 Run service before dwonload fail!:%2!").arg(getCurentTimeStr()).arg(ret);
            displayAndLog(displayStr,1,ret);
            goto END;
            }
        //加个延迟，防止界面一闪而过，用户不知道刷了没
        std::this_thread::sleep_for(std::chrono::seconds(3));
        ret=downLoad();
        if(ret)
            {
            displayStr=QString("%1 Download data to device fail:%2!").arg(getCurentTimeStr()).arg(ret);
            displayAndLog(displayStr,1,ret);
            goto END;
        }
        displayStr=QString("%1 Download data to device SUCCESS!").arg(getCurentTimeStr());
        displayAndLog(displayStr,1,ret);

        ret=afterDownLoad();
        if(ret)
        {
            displayStr=QString("%1 Run service after dwonload fail!:%2!").arg(getCurentTimeStr()).arg(ret);
            displayAndLog(displayStr,1,ret);
            goto END;
        }

    END:
        downLoadIsRunning=false;
        userStopDownLoad=false;
        QMetaObject::invokeMethod(this,[this](){
            ui->pushButton->setText("Start");
            ui->testConnect->setEnabled(true);
        });
        {
            QMutexLocker lock(&mutex);
            canChnUsedList.removeOne(QString(chnNameArray));
        }
        displayStr=QString("###Download End###");
        displayAndLog(displayStr,2,ret);

        //在每次下载的末尾插入3个空行，方便分析
        QStringList list;
        list<<"\r\n"<<"\r\n"<<"\r\n";
        writeLog(list);
    });

}

void ECUDownloader::stopDownLoad()
{
    userStopDownLoad=true;

}

QStringList ECUDownloader::getCurrentDownloadChn()
{
    QMutexLocker lock(&mutex);
    return canChnUsedList;
}

void ECUDownloader::setEnable(bool enable)
{
    ui->groupBox->setChecked(enable);
}

void ECUDownloader::setUsingChannel(const QString channel)
{
    ui->comboBox->setCurrentText(channel);
}

void ECUDownloader::updateCanChannel(const QStringList &list)
{
    auto string=ui->comboBox->currentText();
    ui->comboBox->clear();
    ui->comboBox->addItems(list);
    ui->comboBox->setCurrentText(string);
}

void ECUDownloader::setEcuParamit()
{
    using namespace DeBusDevice;
    //设定CAN总线参数
    auto bytearr=ui->comboBox->currentText().toLatin1();
    auto& m_chnPara=MainWindow::getChnParamiter();
    if(m_chnPara.enable){
        SamplePoint sampleList[127];
        c_uint16_t len=sizeof(sampleList)/sizeof(DeBusDevice::SamplePoint);
        GetCanSamplePointList(bytearr.data(),m_chnPara.aBaudrate,sampleList,&len,false);
        float f=INFINITY;
        SamplePoint* useds=nullptr;
        for(int i=0;i<len;i++){
            auto minus=abs(sampleList[i].sample-m_chnPara.aSamplePoint);
            if(minus<f)
            {
                useds=&sampleList[i];
                f=minus;
            }
        }
        SetCanSamplePoint(bytearr.data(),useds,true,false);


        len=sizeof(sampleList)/sizeof(DeBusDevice::SamplePoint);
        GetCanSamplePointList(bytearr.data(),m_chnPara.aBaudrate,sampleList,&len,true);
        f=INFINITY;
        useds=nullptr;
        for(int i=0;i<len;i++){
            auto minus=abs(sampleList[i].sample-m_chnPara.aSamplePoint);
            if(minus<f)
            {
                useds=&sampleList[i];
                f=minus;
            }
        }
        SetCanSamplePoint(bytearr.data(),useds,true,true);

    }

    //设定诊断参数
    auto& m_diagPara=MainWindow::getDiagParamiter();
    EnableDoCanByChn(bytearr.data(),true);
    EnableRecvByChn(bytearr.data(), true);
    SetDoCanIds(bytearr.data(),m_diagPara.requestId,m_diagPara.responseId);
    EnableDoCanCanfd(bytearr.data(),m_diagPara.useCanFd,m_diagPara.maxCanFdDlc);
    SetDoCanReqPadding(bytearr.data(),m_diagPara.transmitFramePadding,m_diagPara.useTransmitPadding);
    SetDoCanFlowControlPadding(bytearr.data(),m_diagPara.flowControlPadding,m_diagPara.useFlowControlPadding);
    if (m_diagPara.enableTesterPresent)
    {
        c_uint8_t option = 0x0;
        if (m_diagPara.enableBrs)
        {
            option |= 0x40;
        }
        StartDoCanAutoTesterPresent(bytearr, option, 1000, nullptr);
    }

    // 设定激活信息
    auto &periodicMessageList = MainWindow::getActivePeriodicMessage();
    int index = 0;
    for (const auto &periodicMessage: periodicMessageList)
    {
        TxDataMessage message;
        message.m_Id.canId = periodicMessage.getMessageId();
        message.option.CanOption.option = 0;
        if (periodicMessage.getFrameType() == 1)
        {
            message.option.CanOption.option |= (0x1 << 7);
            message.option.CanOption.frameType = 0;
        }
        if (periodicMessage.isEnableBrs())
        {
            message.option.CanOption.option |= (0x1 << 6);
        }
        QByteArray array = periodicMessage.getData();
        message.data = (c_uint8_t*)array.data();
        message.dataLen = array.size();
        qDebug() << periodicMessage.getData().toHex();
        qDebug() << "message.dataLen" << message.dataLen;
        int ret = SetCycleMsgInHw(bytearr.data(), index, periodicMessage.getMessagePeriod(), periodicMessage.getMessageDelay(), &message);
        qDebug() << "ret" << ret;
        EnableCycleMsgInHw(bytearr.data(),index++,true);
    }
}

int ECUDownloader::enterDefaultSession()
{
    // 进入默认会话
    QByteArray resp;
    int ret=sendReqWaitResp(ProgrameSession,resp);
    if(ret)
    {
        displayAndLog(QString("%1 Enter Programming session FAIL!").arg(getCurentTimeStr()), 0, ret);
        return ret;
    }
    return 0;
}

int ECUDownloader::enterDownLoadSession()
{
    // 进入编程会话
    QByteArray resp;
    int ret=sendReqWaitResp(ProgrameSession,resp);
    if(ret)
    {
        displayAndLog(QString("%1 Enter Programming session FAIL!").arg(getCurentTimeStr()), 0, ret);
        return ret;
    }
    if(resp.at(0)!=0x50)
    {
        displayAndLog(QString("%1 Enter the programming NRC!").arg(getCurentTimeStr()), 0, ret);
        return (int)ParseRespResult::ENTERSESSIONFAIL;
    }
    displayAndLog(QString("%1 Enter Programming session SUCCESS!").arg(getCurentTimeStr()), 0, ret);
    // // 请求种子
    auto& para=MainWindow::getDiagParamiter().unlockParamiter;

    QByteArray unlockReqarr;
    unlockReqarr.append(0x27).append(para.unlockLevel);
    ret=sendReqWaitResp(unlockReqarr,resp);
    if(ret)
    {
        displayAndLog(QString("%1 Req seed  FAIL!").arg(getCurentTimeStr()), 0, ret);
        return ret;
    }
    displayAndLog(QString("%1 Req seed SUCCESS!!!").arg(getCurentTimeStr()), 0, ret);
    resp.remove(0,2); //移除6701
    //移除尾部的padding
    while(!resp.isEmpty()&&resp.back()=='\0')
    {
        resp.chop(1);
    }
    if(resp.isEmpty()) //已经解锁了（重复调用27 XX场景）
        return 0;
    QByteArray unlockData;
    unlockData.append(0x27).append(para.unlockLevel+1);
    if(para.calkKeyFromDll)
    {
    //计算种子
    c_int32_t calret;
    QByteArray key(128,'\0');
    c_uint16_t keysize;
    ret=calcUdsKeyFromSeed(para.calcKeyDllPath.toUtf8().data(),
                             (c_uint8_t*)resp.data(),
                             resp.size(),
                             para.unlockLevel,
                             para.calcKeyVariant.toLatin1().data(),
                             &calret,
                             (c_uint8_t*)key.data(),key.size(),&keysize
                             );
    if(ret)
    {
        displayAndLog(QString("%1 Seed calculation FAIL!").arg(QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss")), 0, ret);
        return ret;
    }
    displayAndLog(QString("%1 Seed calculation SUCCESS!").arg(QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss")), 0, ret);
    key.resize(keysize);
    unlockData.append(key);

    }
    else //用户指定了key，直接发送
    {
        unlockData.append(QByteArray::fromHex(para.userKey.toLatin1()));
    }
    ret=sendReqWaitResp(unlockData,resp);
    if(ret)
    {
        displayAndLog(QString("%1 Unlocking FAIL!").arg(QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss")), 0, ret);
        return ret;
    }
    if(resp.at(0)!=0x67)
    {
        displayAndLog(QString("%1 Unlocking NRC!").arg(QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss")), 0, ret);
        return (int)ParseRespResult::UNLOCKFAIL;
    }
    displayAndLog(QString("%1 Unlocking SUCCESS!").arg(QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss")), 0, ret);
    return 0;
}



QByteArray makeRequestDownLoadData(char dataFormuaIdentifer,int startAddr,int dataLen)
{
    QByteArray arr;
    //dataFormuaIdentifer:高4比特代表是否压缩，地4bite代表是否加密，00代表无压缩加密
    arr.append(0x34).append(dataFormuaIdentifer);
    arr.append(0x44);//0x44:起始地址4字节，数据长度4字节
    arr.append(Type2ByteArray(startAddr,true));
    arr.append(Type2ByteArray(dataLen,true));

    return arr;
}

int parseRequestDownLoadResp(const QByteArray& resp){ //返回值:一个连续传输的block最大长度
     //第一个字节高四位为后面的有效字节长度
   char identifier=(resp.at(1)>>4)&0xf;
   int ret=0;
    for(int i=0;i<identifier;i++)
    {
        int mid=resp.at(i+2);
        ret+=(mid<<(identifier-1-i) * 8);
    }
    return ret;

}
QByteArray packSendDownloadData(QByteArray& src,int& lastBlock,int blockszie)
{
    auto left(src.left(blockszie));
    src.remove(0,blockszie);
    QByteArray ret;
    ret.append(0x36);
    ret.append(++lastBlock);
    ret.append(left);
    return ret;
}
QByteArray makeRoutineControlData(c_uint16_t RoutineId,int RoutineControltype,const QByteArray& para)
{
    //RoutineControltype:1启动，2停止，3：请求结果
    QByteArray ret;
    ret.append(0x31);
    ret.append(RoutineControltype);
    ret.append(Type2ByteArray(RoutineId,true));//例程ID
    ret.append(para);
    return ret;
}

int ECUDownloader::beforeDownLoad()
{
    int ret =enterDefaultSession(); //进入默认会话
    //做一些在默认会话下做的服务
    auto& diagpara=MainWindow::getDiagParamiter();
    if(diagpara.RoutineIdDef.CheckProgrammingPreconditionsId.id>=0) //编程条件检查
    {
        auto byarr=makeRoutineControlData(diagpara.RoutineIdDef.CheckProgrammingPreconditionsId.id,0x01,QByteArray());
        QByteArray resp;
        ret=sendReqWaitResp(byarr,resp,5000);
    }
    vector<char> req;
    QByteArray responseData;
    auto userDefineService = MainWindow::getServiceBeforeAndAfterFlush();
    for (auto &service: userDefineService.ServiceBeforeDownload)
    {

        req.clear();
        req.push_back(service.serviceId);
        req.insert(req.end(), service.reqdata.begin(), service.reqdata.end());
        ret = sendReqWaitResp(QByteArray(req.data(), req.size()), responseData);
        if (ret || !responseData.size() || !responseData.contains(QByteArray(service.checkedRespData.data(), service.checkedRespData.size())))
            return ret;
    }
    return ret;
}
int ECUDownloader::downLoad()
{
    const auto& files=MainWindow::getFileToDownLoad();
    const auto& diagPara=MainWindow::getDiagParamiter();
    QByteArray resp;
    unsigned long long totalSize = 0;
    unsigned long long usedSize = 0;
    for (const auto &vbfFile: files)
    {
        for (const auto &dataBlock: vbfFile.vbfInfo.dataBlocks)
        {
            totalSize += dataBlock.data.size();
        }
    }
    // 给用户展示此次刷程任务的总字节数
    displayAndLog(QString("Total bytes to download: %1").arg(totalSize), 0, 0);
    for(const auto& vbf:files)
    {
        //每次刷新文件前执行一次进入编程会话功能
        QString displayStr;
        int ret=enterDownLoadSession();
        if(ret)
        {
            displayStr=QString("%1 Enter Download Session Fail:%2,Abort!").arg(getCurentTimeStr()).arg(ret);
            displayAndLog(displayStr,0,ret);
            return ret;
        }
        displayStr=QString("%1 Enter Download Session Success!").arg(getCurentTimeStr());
        displayAndLog(displayStr,0,ret);
        //执行刷写一个文件前的用户自定义的服务
        for(const auto& dt:vbf.ServiceBeforeDownload )
        {
            vector<char> req;
            req.push_back(dt.serviceId);
            req.insert(req.end(), dt.reqdata.begin(), dt.reqdata.end());
            QByteArray resp;
            ret=sendReqWaitResp(QByteArray(req.data(), req.size()),resp,15000);
            if(ret)
            {
                displayStr=QString("%1 Run service %2 FAIL!").arg(getCurentTimeStr(),QString::fromStdString(dt.serviceName));
                displayAndLog(displayStr, 1, ret);
                return ret;
            }
            //这里比较对方回复的算法，需要设计不同的诊断回复的情形，目前就先判断包含，不够严谨
            if(!dt.checkedRespData.empty())
            {
                if(!resp.contains(QByteArray(dt.checkedRespData.data(), dt.checkedRespData.size())))
                {
                    displayStr=QString("%1 Service %2 resp not COMPARE!Compare data:%3,Resp data:%4").arg(getCurentTimeStr(),
                                                                                                            QString::fromStdString(dt.serviceName),
                                                                                                            QString(QByteArray(dt.checkedRespData.data(), dt.checkedRespData.size()).toHex()),
                                                                                                            QString(resp.toHex()));
                    displayAndLog(displayStr,1, ret);
                    return (int)ParseRespResult::RESP_NOT_MATCH_USERDEFINED;
                }
            }
            displayStr=QString("%1 Run service %2 SUCCESS!").arg(getCurentTimeStr(),QString::fromStdString(dt.serviceName));
            displayAndLog(displayStr, 1, ret);
        }
        auto& vfbInfo=vbf.vbfInfo;
        //下载前，如果文件定义了擦除区间，执行擦除例程
        for(auto& erase:vfbInfo.eraseBlocks)
        {
            QByteArray para;
            para.append(Type2ByteArray(erase.startAddress,true));
            para.append(Type2ByteArray(erase.length,true));
            auto erasearr=makeRoutineControlData(diagPara.RoutineIdDef.eraseFlashId.id,
                                                   diagPara.RoutineIdDef.eraseFlashId.type,para);
            ret=sendReqWaitResp(erasearr,resp,15000);
            if(ret){
                displayStr=QString("%1 Run Routine Erase flash fail: %2!").arg(QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss"),QString::number(ret));
                displayAndLog(displayStr, 1, 0);
                return ret;
            }

            if(resp.at(0)!=0x71)
            {
                displayStr=QString("%1 Routine Erase flash NRC!").arg(QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss"));
                displayAndLog(displayStr, 1, 0);
                return (int)ParseRespResult::ERASE_RESP_NRC;
            }
        }

        auto& blocks=vfbInfo.dataBlocks;

        QMetaObject::invokeMethod(ui->progressBar, "setValue",
                Qt::QueuedConnection,  // 排队到主线程执行
                Q_ARG(int, usedSize));
        displayStr=QString("%1 Start dwonload %2!").arg(QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss"),vbf.fileName);
        displayAndLog(displayStr, 1, 0);
        int blockNumber=0;
        for(const auto& b:blocks)
        {
            // 在刷写一个block前执行用户自定义的block前服务
            vector<char> req;
            for (const auto &userService: b.ServiceBeforeDownload)
            {
                req.clear();
                req.push_back(userService.serviceId);
                req.insert(req.end(), userService.reqdata.begin(), userService.reqdata.end());
                QByteArray resp;
                ret=sendReqWaitResp(QByteArray(req.data(), req.size()),resp,15000);
                if(ret)
                {
                    displayStr=QString("%1 Run user service %2 FAIL!").arg(QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss"), QString::fromStdString(userService.serviceName.data()));
                    displayAndLog(displayStr, 1, ret);
                    return ret;
                }
                //这里比较对方回复的算法，需要设计不同的诊断回复的情形，目前就先判断包含，不够严谨
                if(!userService.checkedRespData.empty())
                {
                    if(!resp.contains(QByteArray(userService.checkedRespData.data(), userService.checkedRespData.size())))
                    {
                        displayStr=QString("%1 Service %2 resp not COMPARE!Compare data:%3,Resp data:%4").arg(getCurentTimeStr(),
                                                                                                                QString::fromStdString(userService.serviceName),
                                                                                                                QString(QByteArray(userService.checkedRespData.data(), userService.checkedRespData.size()).toHex()),
                                                                                                                QString(resp.toHex()));
                        displayAndLog(displayStr,1, ret);
                        return (int)ParseRespResult::RESP_NOT_MATCH_USERDEFINED;
                    }
                }
                displayStr=QString("%1 Run service %2 SUCCESS!").arg(QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss"), QString::fromStdString(userService.serviceName));
                displayAndLog(displayStr, 1, ret);
            }
            //发送请求下载
            auto arr=makeRequestDownLoadData(0,b.startAddress,b.length);
            int ret=sendReqWaitResp(arr,resp);          
            if(ret)
            {
                displayAndLog(QString("%1 Req dwonload FAIL!").arg(QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss")), 0, ret);
                return ret;
            }
            if(resp.at(0)!=0x74)
            {
                displayAndLog(QString("%1 Req dwonload NRC!").arg(QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss")), 0, ret);
                return (int)ParseRespResult::REQUESTDONLOAD_RESP_NRC;
            }

            int blocksize=parseRequestDownLoadResp(resp);
            // 除去id+sub id
            blocksize -= 2;
            QByteArray data=QByteArray(b.data.data(),b.data.size());
            int currentBlockIndex=0;
            //开始发送一个文件
            while(!data.isEmpty())
            {
                auto dt=packSendDownloadData(data,currentBlockIndex,blocksize);
                int ret=sendReqWaitResp(dt,resp);
                if(ret)
                    return ret;
                if(resp.at(0)!=0x76)
                    return (int)ParseRespResult::TRANSTERDATA_RESP_NRC;
                std::this_thread::sleep_for(std::chrono::milliseconds(50));
                usedSize += dt.size() - 2;
                int jindu = (usedSize * 1.0) / (totalSize * 1.0) * 100;
                QMetaObject::invokeMethod(ui->progressBar, "setValue",
                        Qt::QueuedConnection,  // 排队到主线程执行
                        Q_ARG(int, jindu));
            }
            //一个block发送完毕：发送结束传输
            ret=sendReqWaitResp(EndTranster,resp);
            if(ret)
            {
                return ret;
            }

            if(resp.at(0)!=0x77)
            {
                return (int)ParseRespResult::ENDTRANSFER_RESP_NRC;
            }

            displayAndLog(QString("%1 Download File(%2) block(%3) SUCCESS!").arg(QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss"), vbf.fileName,QString::number(blockNumber)), 1, ret);

            //如果用户定义了校验CRC的例程ID，则执行CRC校验
            // if(vfbInfo.swPartType!="SBL") //SBL,SSBL一般为二级引导程序，不知道需不需要校验CRC
            if(diagPara.RoutineIdDef.checkCrcId.id>=0){
                QByteArray checkcrcpara;
                checkcrcpara.append(Type2ByteArray(b.startAddress,true));
                checkcrcpara.append(Type2ByteArray(b.length,true));
                auto checkcrcdata=makeRoutineControlData(diagPara.RoutineIdDef.checkCrcId.id,diagPara.RoutineIdDef.checkCrcId.type,checkcrcpara);
                ret=sendReqWaitResp(checkcrcdata,resp);
                if(ret)
                {
                    displayAndLog(QString("%1 Run calc CRC Routine FAIL:%2!").arg(QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss"),QString::number(ret)), 0, ret);
                    return ret;
                }

                if(resp.at(0)!=0x71)
                {
                    displayAndLog(QString("%1 Run calc CRC resp NRC!").arg(QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss")), 0, ret);
                    return (int)ParseRespResult::CALC_CRC_RESP_NRC;
                }

                QByteArray blockCrc(b.checksum.data(),b.checksum.size());
                auto respCrc=resp.right(2);
                if(respCrc!=blockCrc)
                {
                    displayStr=QString("%1 File(%2) Block(%3) CRC Check FAIL!Block CRC:%4,Resp CRC:%5").arg(QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss"),
                                                                                                              vbf.fileName,
                                                                                                              QString::number(blockNumber),
                                                                                                              QString(blockCrc.toHex()),
                                                                                                              QString(respCrc.toHex()));
                    displayAndLog(displayStr, 0, ret);
                    return (int)ParseRespResult::CRC_RESP_NOT_EQUAL;

                }
            }

            //执行单个block 下载完之后的例程
            for (const auto &userService: b.ServiceAfterDownload)
            {
                req.clear();
                req.push_back(userService.serviceId);
                req.insert(req.end(), userService.reqdata.begin(), userService.reqdata.end());
                int ret=sendReqWaitResp(QByteArray(req.data(), req.size()),resp,15000);
                if(ret)
                {
                    displayAndLog(QString("%1 Run service %2 FAIL!").arg(QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss"), QString::fromStdString(userService.serviceName.data())), 0, ret);
                    return ret;
                }
                //这里比较对方回复的算法，需要设计不同的诊断回复的情形，目前就先判断包含，不够严谨
                if(!userService.checkedRespData.empty())
                {
                    if(!resp.contains(QByteArray(userService.checkedRespData.data(), userService.checkedRespData.size())))
                    {
                        displayAndLog(QString("%1 Service %2 resp not COMPARE!Compare data:%3,Resp data:%4").arg(getCurentTimeStr(),QString::fromStdString(userService.serviceName),
                                                                                                                 QString(QByteArray(userService.checkedRespData.data(), userService.checkedRespData.size()).toHex()),QString(resp.toHex())),
                                      0, ret);
                        return (int)ParseRespResult::RESP_NOT_MATCH_USERDEFINED;
                    }
                }
                displayAndLog(QString("%1 Run service %2 SUCCESS!").arg(QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss"), QString::fromStdString(userService.serviceName.data())), 1, ret);
            }
            blockNumber++;
        }
        displayAndLog(QString("%1 Download  %2 SUCCESS!").arg(QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss"), vbf.fileName), 1, 0);

        //如果一个文件中含有callinfo字段，则在刷写完毕后要执行
        if(vbf.vbfInfo.callAddr)
        {
            auto callAddrpara=Type2ByteArray(vbf.vbfInfo.callAddr,true);
            auto runcalladdrdata=makeRoutineControlData(diagPara.RoutineIdDef.activeSecBootloaderId.id,diagPara.RoutineIdDef.activeSecBootloaderId.type,callAddrpara);
            ret=sendReqWaitResp(runcalladdrdata,resp,15000);
            if(ret)
            {
                displayStr=QString("%1 Run call active bootloader Routine Fail:%2!").arg(QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss"),
                                                                       QString::number(ret));
                displayAndLog(displayStr, 1, ret);
                return ret;
            }

            if(resp.at(0)!=0x71)
            {
                displayStr=QString("%1 Run call active bootloader Routine NRC!").arg(QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss"));
                displayAndLog(displayStr, 1, ret);
                return (int)ParseRespResult::RUN_ACTIVE_BOOTLOADER_RESP_NRC;
            }

            displayStr=QString("%1 Run call active bootloader Routine SUCCESS!").arg(QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss"));
            displayAndLog(displayStr, 1, ret);
        }

        //执行刷写一个文件后的用户自定义的服务
        for(const auto& dt:vbf.ServiceAfterDownload )
        {
            vector<char> req;
            req.push_back(dt.serviceId);
            req.insert(req.end(), dt.reqdata.begin(), dt.reqdata.end());
            QByteArray resp;
            int ret=sendReqWaitResp(QByteArray(req.data(), req.size()),resp,15000);
            if(ret)
            {
                displayAndLog(QString("%1 Run user service %2 FAIL!").arg(QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss"), QString::fromStdString(dt.serviceName.data())), 0, ret);
                return ret;
            }
            //这里比较对方回复的算法，需要设计不同的诊断回复的情形，目前就先判断包含，不够严谨
            if(!dt.reqdata.empty())
            {
                if(!resp.contains(QByteArray(dt.checkedRespData.data(), dt.checkedRespData.size())))
                {
                    displayAndLog(QString("%1 Service %2 resp not COMPARE!Compare data:%3,Resp data:%4").arg(getCurentTimeStr(),QString::fromStdString(dt.serviceName),
                                                                                                             QString(QByteArray(dt.checkedRespData.data(), dt.checkedRespData.size()).toHex()),QString(resp.toHex())),
                                  0, ret);
                    return (int)ParseRespResult::RESP_NOT_MATCH_USERDEFINED;
                }
            }
            displayAndLog(QString("%1 Run user service %2 SUCCESS!").arg(QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss"), QString::fromStdString(dt.serviceName)), 0, ret);
        }

    }

    //刷完之后执行有效性检查
    if(diagPara.RoutineIdDef.CheckValidApplicationId.id>=0)
    {
        auto checkValidArr=makeRoutineControlData(diagPara.RoutineIdDef.CheckValidApplicationId.id,0x01,QByteArray());
        QByteArray resp;
        int ret=sendReqWaitResp(checkValidArr,resp,5000);
        if(ret)
        {
            displayAndLog(QString("%1 Run Check Valid App Routine FAIL!:%2").arg(QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss"),QString::number(ret)), 1, ret);
            return ret;
        }
        if(resp.at(0)!=0x71)
        {
            displayAndLog(QString("%1 Run Check Valid App Routine RESP NRC!:%2").arg(QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss"),QString(resp.toHex())), 1, ret);
            return (int)ParseRespResult::RUN_CHECK_VALID_APP_RESP_NRC;
        }

        if(resp.at(resp.size()-1)!=0x2) //1:未就绪，2：就绪
        {
            displayAndLog(QString("%1 Run Check Valid App Routine RESP NOT AVALIABLE!").arg(QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss")), 1, ret);
            return (int)ParseRespResult::RUN_CHECK_VALID_APP_RESP_NOT_AVALIABLE;
        }
    }

    return 0;
}

int ECUDownloader::afterDownLoad()
{
    int ret=enterDefaultSession(); //从编程会话退回到默认会话
    //处理下载完的服务
    vector<char> req;
    QByteArray responseData;
    auto userDefineService = MainWindow::getServiceBeforeAndAfterFlush();
    for (auto &service: userDefineService.ServiceAfterDownload)
    {

        req.clear();
        req.push_back(service.serviceId);
        req.insert(req.end(), service.reqdata.begin(), service.reqdata.end());
        ret = sendReqWaitResp(QByteArray(req.data(), req.size()), responseData);
        if (ret || !responseData.size() || !responseData.contains(QByteArray(service.checkedRespData.data(), service.checkedRespData.size())))
            return ret;
    }
    return ret;
}

int ECUDownloader::sendReqWaitResp(const QByteArray &req, QByteArray &resp,int maxWaitTimeNrc)
{
    c_uint8_t nrc78=0;
    c_uint16_t maxResp=4095;
    QByteArray willResp(maxResp,'\0');
    auto& m_diagPara=MainWindow::getDiagParamiter();
    int ret= SendDoCanDataWaitResp(chnNameArray.data(),
                                    (const c_uint8_t*)req.data(),
                                    req.size(),
                                    m_diagPara.enableBrs,
                                    3000,
                                    true,
                                    10000,
                                    maxWaitTimeNrc,
                                    &nrc78,
                                    (c_uint8_t*)willResp.data(),
                                    &maxResp);
    if(ret)
        return ret;
    willResp.resize(maxResp);
    resp.swap(willResp);
    return 0;
}

int ECUDownloader::sendReqNoResp(const QByteArray &req)
{
    auto& m_diagPara=MainWindow::getDiagParamiter();
    int ret= SendDoCanDataWaitResp(chnNameArray.data(),
                                    (const c_uint8_t*)req.data(),
                                    req.size(),
                                    m_diagPara.enableBrs,
                                    10000,
                                    false,
                                    0,
                                    0,
                                    nullptr,
                                    nullptr,
                                    0);
    return ret;
}

void ECUDownloader::writeLog(const QStringList &logData)
{

    if(!lastLogDate.isValid())
    {
        lastLogDate=QDate::currentDate();
        QString fileNm=usedLogDir+"/"+ui->groupBox->title()+"_"+lastLogDate.toString("yyyyMMdd")+".log";
        logWriter=new LogWriter(fileNm);
    }
    else
    {
        if(lastLogDate!=QDate::currentDate()) //跨天了
        {
            if(logWriter)
            {
                logWriter->deleteLater();
            }
            lastLogDate=QDate::currentDate();
            QString fileNm=usedLogDir+"/"+ui->groupBox->title()+"_"+lastLogDate.toString("yyyyMMdd")+".log";
            logWriter=new LogWriter(fileNm);
        }

        if(!logWriter)
        {
            QString fileNm=usedLogDir+"/"+ui->groupBox->title()+"_"+lastLogDate.toString("yyyyMMdd")+".log";
            logWriter=new LogWriter(fileNm);
        }
    }

    logWriter->writeLog(logData);

}

void ECUDownloader::displayAndLog(const QString &str,int state, int ret)
{
    QStringList list;
    list<<str<<QString::number(ret);
    writeLog(list);
    emit runDownLoadStepInfo(str,state,ret);
}

void ECUDownloader::addUdsDataToDisplay(const QString &requestData, const QString &responseData, int state, int ret)
{
    displayAndLog(QString("requset data: %1  response data: %2 ret: %3").arg(requestData,responseData,QString::number(ret)), state, ret);
}

void ECUDownloader::on_pushButton_clicked()
{
    if(!downLoadIsRunning)
    {
        bool erase=MainWindow::checkEraseRoutineIdValid();
        if(!erase)
        {
            QString str=QString("Critical,Erase Routine Id not configured!"
                                  "Please config Routine Id in Trasmit Setting Window!");
            QMessageBox::critical(nullptr,"Error",str);
            return;
        }

        bool active=MainWindow::checkActiveBooloaderRoutineIdValid();
        if(!active)
        {
            QString str=QString("Critical,Active bootloader Routine Id not configured!"
                                  "Please config Active bootloader Routine Id in Trasmit Setting Window!");
            QMessageBox::critical(nullptr,"Error",str);
            return;
        }

        bool crc=MainWindow::checkCalcCrcRoutineIdValid();
        if(!crc)
        {
            QString str=QString("Warning! Calc Routine ID not configured,"
                                  "programe will not check CRC after download! Continue?");
            auto bt=QMessageBox::question(nullptr,"Warning",str);
            if(bt!=QMessageBox::Yes)
                return;
        }

        if(canChnUsedList.contains(ui->comboBox->currentText()))
        {
            QMessageBox::critical(nullptr,"Error",QString("%1 has been used,please select another!").arg(ui->comboBox->currentText()));
            return;
        }
        startDownLoad();
    }
    else
    {
        auto bt= QMessageBox::question(nullptr,"Info",QString("The download is running! Do you wan't to stop it?"));
        if(bt!=QMessageBox::Yes)
            return;
        stopDownLoad();
        if(downLoadThread.joinable())
            downLoadThread.join();
    }
}


void ECUDownloader::on_testConnect_clicked()
{
    int ret=enterDownLoadSession();
    QString displayStr;
    if(ret)
    {
        QString displayStr=QString("%1 Connect Ecu Fail:%2,Abort!").arg(getCurentTimeStr()).arg(ret);
        displayAndLog(displayStr,0,ret);
    }
    displayStr=QString("%1 Connect Ecu Success!").arg(getCurentTimeStr());
    displayAndLog(displayStr,0,0);

}

