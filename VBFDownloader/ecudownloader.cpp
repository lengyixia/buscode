#include "ecudownloader.h"
#include "ui_ecudownloader.h"
#include "Debus_CAN.h"
#include "Debus_Common.h"
#include <math.h>
#include "mainwindow.h"
#include <QDebug>
#include <QMessageBox>
const char sessionData1[] = {0x10, 0x02};
const char sessionData2[] = {0x27, 0x01};
const char sessionData3[] = {0x27, 0x02};
const char sessionData4[] = {0x37, 0x00};
// fromRawData 不拷贝数据，仅引用，需保证原数组生命周期比 QByteArray 长
const QByteArray ProgrameSession = QByteArray::fromRawData(sessionData1, 2);
const QByteArray RequestSeed = QByteArray::fromRawData(sessionData2, 2);
const QByteArray SendKey = QByteArray::fromRawData(sessionData3, 2);
const QByteArray EndTranster = QByteArray::fromRawData(sessionData4, 2);

QStringList ECUDownloader::canChnUsedList;


ECUDownloader::ECUDownloader(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::ECUDownloader)
{
    ui->setupUi(this);
    ui->progressBar->setRange(0, 100);
    ui->progressBar->setValue(0);
}

ECUDownloader::~ECUDownloader()
{
    delete ui;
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
    return ui->comboBox->currentText();
}

void ECUDownloader::startDownLoad()
{
    if (!isEnable())
        return;
    if(downLoadIsRunning)
        return;
    if(downLoadThread.joinable())
        downLoadThread.join();
    downLoadIsRunning=true;
    ui->pushButton->setText("Stop");
    chnNameArray = ui->comboBox->currentText().toLatin1().data();
    canChnUsedList<<ui->comboBox->currentText();
    OpenCanChn(ui->comboBox->currentText().toLatin1().data(),10000);
    setEcuParamit();

    downLoadThread=std::thread([this](){
        int ret=enterDownLoadSession();
        if(ret)
        {
            emit runDownLoadStepInfo(QString("Connect Ecu Fail:%1!").arg(ret),ret);
            goto END;
        }
        emit runDownLoadStepInfo("Connect Ecu Success!",0);
        ret=beforeDownLoad();
        if(ret)
            goto END;
        ret=downLoad();
        if(ret)
            goto END;
        ret=afterDownLoad();
        if(ret)
            {

            }

    END:
        downLoadIsRunning=false;
        userStopDownLoad=false;
        QMetaObject::invokeMethod(this,[this](){
            ui->pushButton->setText("Start");
        });
        canChnUsedList.removeOne(QString(chnNameArray));
    });

}

void ECUDownloader::stopDownLoad()
{
    userStopDownLoad=true;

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

}

int ECUDownloader::enterDownLoadSession()
{
    QByteArray resp;
    int ret=sendReqWaitResp(ProgrameSession,resp);
    qDebug() << ProgrameSession.toHex();
    if(ret)
        return ret;
    if(resp.at(0)!=0x50)
        return (int)ParseRespResult::ENTERSESSIONFAIL;
    //解锁
    ret=sendReqWaitResp(RequestSeed,resp);
    if(ret)
        return ret;
    resp.remove(0,2); //移除6701
    //移除尾部的padding
    while(resp.back()=='\0')
    {
        resp.chop(1);
    }
    //计算种子
    c_int32_t calret;
    QByteArray key(128,'\0');
    c_uint16_t keysize;
    auto& m_diagPara=MainWindow::getDiagParamiter();
    ret=calcUdsKeyFromSeed(m_diagPara.calcKeyDllPath.toUtf8().data(),
                             (c_uint8_t*)resp.data(),
                             resp.size(),
                             2,
                             m_diagPara.calcKeyVariant.toLatin1().data(),
                             &calret,
                             (c_uint8_t*)key.data(),key.size(),&keysize
                             );
    if(ret)
        return ret;
    key.resize(keysize);
    QByteArray unlockData=SendKey+key;
    ret=sendReqWaitResp(unlockData,resp);
    if(ret)
        return ret;
    if(resp.at(0)==0x67)
        return 0;
    return (int)ParseRespResult::UNLOCKFAIL;
}

int ECUDownloader::beforeDownLoad()
{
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
    qDebug() << "ret.size();" << ret.size();
    return ret;
}
QByteArray makdRoutingControlData(int routingId,int routingControltype,QByteArray& para)
{
    //routingControltype:1启动，2停止，3：请求结果
    QByteArray ret;
    ret.append(0x31);
    ret.append(routingControltype);
    ret.append(Type2ByteArray(routingId,true));//例程ID
    ret.append(para);
    return ret;
}

int ECUDownloader::downLoad()
{
    const auto& files=MainWindow::getFileToDownLoad();
    QByteArray resp;
    for(const auto& vbf:files)
    {
        //执行刷写一个文件前的用户自定义的服务
        for(const auto& dt:vbf.ServiceBeforeDownload )
        {
            vector<char> req;
            req.push_back(dt.serviceId);
            req.insert(req.end(), dt.reqdata.begin(), dt.reqdata.end());
            QByteArray resp;
            int ret=sendReqWaitResp(QByteArray(req.data(), req.size()),resp,15000);
            if(ret)
                return ret;
            //这里比较对方回复的算法，需要设计不同的诊断回复的情形，目前就先判断包含，不够严谨
            if(!dt.checkedRespData.empty())
            {
                if(!resp.contains(QByteArray(dt.checkedRespData.data(), dt.checkedRespData.size())))
                    return (int)ParseRespResult::RESP_NOT_MATCH_USERDEFINED;
            }
        }
        auto& blocks=vbf.vbfInfo.dataBlocks;
        unsigned long long totalSize = 0;
        for (auto& dataBlock: blocks)
        {
            totalSize += dataBlock.data.size();
        }
        unsigned long long usedSize = 0;
        QMetaObject::invokeMethod(ui->progressBar, "setValue",
                Qt::QueuedConnection,  // 排队到主线程执行
                Q_ARG(int, usedSize));
        for(const auto& b:blocks)
        {
            auto arr=makeRequestDownLoadData(0,b.startAddress,b.length);
            int ret=sendReqWaitResp(arr,resp);
            if(ret)
                return ret;
            if(resp.at(0)!=0x74)
                return (int)ParseRespResult::REQUESTDONLOAD_RESP_NRC;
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
                usedSize += dt.size() - 2;
                int jindu = (usedSize * 1.0) / (totalSize * 1.0) * 100;
                QMetaObject::invokeMethod(ui->progressBar, "setValue",
                        Qt::QueuedConnection,  // 排队到主线程执行
                        Q_ARG(int, jindu));
            }
            //一个文件发送完毕：发送结束传输
            ret=sendReqWaitResp(EndTranster,resp);
            if(ret)
                return ret;
            if(resp.at(0)!=0x77)
                return (int)ParseRespResult::ENDTRANSFER_RESP_NRC;

            //执行计算CRC等例程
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
                return ret;
            //这里比较对方回复的算法，需要设计不同的诊断回复的情形，目前就先判断包含，不够严谨
            if(!dt.reqdata.empty())
            {
                if(!resp.contains(QByteArray(dt.reqdata.data(), dt.reqdata.size())))
                    return (int)ParseRespResult::RESP_NOT_MATCH_USERDEFINED;
            }
        }
    }
    return 0;
}

int ECUDownloader::afterDownLoad()
{
    return 0;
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
                                    5000,
                                    true,
                                    2000,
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
                                    5000,
                                    false,
                                    0,
                                    0,
                                    nullptr,
                                    nullptr,
                                    0);
    return ret;
}



void ECUDownloader::on_pushButton_clicked()
{
    if(!downLoadIsRunning)
    {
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

