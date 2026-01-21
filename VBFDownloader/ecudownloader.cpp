#include "ecudownloader.h"
#include "ui_ecudownloader.h"
#include "Debus_CAN.h"
#include <math.h>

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
