#include "ecudownloader.h"
#include "ui_ecudownloader.h"
#include "Debus_CAN.h"
#include "Debus_Common.h"
#include <math.h>

const QByteArray ProgrameSession{0x10,0x02};
const QByteArray RequestSeed{0x27,0x01};
const QByteArray SendKey{0x27,0x02};



ECUDownloader::ECUDownloader(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::ECUDownloader)
{
    ui->setupUi(this);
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
    OpenCanChn(ui->comboBox->currentText().toLatin1().data(),10000);
    setEcuParamit();

    downLoadThread=std::thread([this](){
        int ret=enterDownLoadSession();
        if(ret)
        {
            emit runDownLoadStepInfo(QString("Connect Ecu Fail:%1!").arg(ret),ret);
            return;
        }
        emit runDownLoadStepInfo("Connect Ecu Success!",0);
        ret=beforeDownLoad();
        if(ret)
            return;
        ret=downLoad();
        if(ret)
            return;
        ret=afterDownLoad();
    });

}

void ECUDownloader::setChnParamiter(CHANNEL_PARAMETER *chnPara)
{
    m_chnPara=chnPara;
}

void ECUDownloader::setDiagParamiter(DIAGNOSE_PARAMETER *diagPara)
{
    m_diagPara=diagPara;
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
    if(m_chnPara->enable){
        SamplePoint sampleList[127];
        c_uint16_t len=sizeof(sampleList)/sizeof(DeBusDevice::SamplePoint);
        GetCanSamplePointList(bytearr.data(),m_chnPara->aBaudrate,sampleList,&len,false);
        float f=INFINITY;
        SamplePoint* useds=nullptr;
        for(int i=0;i<len;i++){
            auto minus=abs(sampleList[i].sample-m_chnPara->aSamplePoint);
            if(minus<f)
            {
                useds=&sampleList[i];
                f=minus;
            }
        }
        SetCanSamplePoint(bytearr.data(),useds,true,false);


        len=sizeof(sampleList)/sizeof(DeBusDevice::SamplePoint);
        GetCanSamplePointList(bytearr.data(),m_chnPara->aBaudrate,sampleList,&len,true);
        f=INFINITY;
        useds=nullptr;
        for(int i=0;i<len;i++){
            auto minus=abs(sampleList[i].sample-m_chnPara->aSamplePoint);
            if(minus<f)
            {
                useds=&sampleList[i];
                f=minus;
            }
        }
        SetCanSamplePoint(bytearr.data(),useds,true,true);

    }

    //设定诊断参数
    EnableDoCanByChn(bytearr.data(),true);
    SetDoCanIds(bytearr.data(),m_diagPara->requestId,m_diagPara->responseId);
    EnableDoCanCanfd(bytearr.data(),m_diagPara->useCanFd,m_diagPara->maxCanFdDlc);
    SetDoCanReqPadding(bytearr.data(),m_diagPara->transmitFramePadding,m_diagPara->useTransmitPadding);
    SetDoCanFlowControlPadding(bytearr.data(),m_diagPara->flowControlPadding,m_diagPara->useFlowControlPadding);

}

int ECUDownloader::enterDownLoadSession()
{
    QByteArray resp;
    int ret=sendReqWaitResp(ProgrameSession,resp);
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
    ret=calcUdsKeyFromSeed(m_diagPara->calcKeyDllPath.toUtf8().data(),
                             (c_uint8_t*)resp.data(),
                             resp.size(),
                             2,
                             m_diagPara->calcKeyVariant.toLatin1().data(),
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

int ECUDownloader::downLoad()
{
}

int ECUDownloader::afterDownLoad()
{
    return 0;
}

int ECUDownloader::sendReqWaitResp(const QByteArray &req, QByteArray &resp)
{
    c_uint8_t nrc78=0;
    c_uint16_t maxResp=4095;
    QByteArray willResp(maxResp,'\0');
    int ret= SendDoCanDataWaitResp(chnNameArray.data(),
                                    (const c_uint8_t*)req.data(),
                                    req.size(),
                                    m_diagPara->enableBrs,
                                    5000,
                                    true,
                                    5000,
                                    5000,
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
    int ret= SendDoCanDataWaitResp(chnNameArray.data(),
                                    (const c_uint8_t*)req.data(),
                                    req.size(),
                                    m_diagPara->enableBrs,
                                    5000,
                                    false,
                                    0,
                                    0,
                                    nullptr,
                                    nullptr,
                                    0);
    return ret;
}
