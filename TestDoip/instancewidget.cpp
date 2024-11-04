#include "instancewidget.h"
#include "ui_instancewidget.h"
#include "dydoip.h"
#include <QDateTime>
#include <QThread>

InstanceWidget::InstanceWidget(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::InstanceWidget)
{
    ui->setupUi(this);
    createDoipInstance(true,&instance);
}

InstanceWidget::~InstanceWidget()
{
    delete ui;
    on_pushButton_5_clicked();
    destroyDoipInstance(instance);
}

void InstanceWidget::start()
{
    on_pushButton_4_clicked();
}

void InstanceWidget::stop()
{
    on_pushButton_5_clicked();
}

void InstanceWidget::on_pushButton_2_clicked()
{
    setConnectECUDirectly(instance,true,ui->lineEdit->text().toLatin1().data());
}

void InstanceWidget::on_pushButton_4_clicked()
{
    if(running)
        return;
    thread=QThread::create(&InstanceWidget::runTest,this);
    running=true;
    thread->start();
    connect(thread,&QThread::finished,this,[=](){
      thread->deleteLater();
      thread=nullptr;
    });
}

void InstanceWidget::runTest()
{
    int num=ui->spinBox->value();
    int al=0;
    int digNm=ui->spinBox_3->value();
    int delay=ui->spinBox_2->value();
    while(al++<num&&running)
    {
        QByteArray req;
        req.append(0x03);
        sendDiag(0x10,req);
        for(int i=0;i<digNm;++i)
        {
            req.clear();
            req.append(0x10).append((char)0x00);
            sendDiag(0x22,req);
            if(!running)
                break;
        }
        if(al<num)
            QThread::msleep(delay);
    }
    running=false;
}

void InstanceWidget::sendDiag(int service, const QByteArray &sdata)
{
    int ackType,ackCode;
    char resp[4096];
    int respLen=0;
    DiagnoseInfo info;
    info.service.append(service);
    info.serviceData=sdata;
    info.txTime=QDateTime::currentDateTime().toString("hh:mm:ss.zzz");
    int ret=sendRequestWaitResponse(instance,service,(char*)sdata.data(),sdata.size(),&ackType,&ackCode,resp,4096,&respLen);
        switch (ret) {
        case SUCCESS:
            info.ret="SUCCESS!";
            info.rxData=QByteArray(resp,respLen);
            break;
        case ConnectFail:
            info.ret="TCP Connect Fail!";
            break;
        case ResonseTimeout:
            info.ret="Response Time Out!";
            break;
        case NeedMoreSpace:
            info.ret="Need More Space!";
            break;
        case WriteDataFail:
            info.ret="Tcp Write Data Fail!";
            break;
        case RoutingActiveFail:
            info.ret="Routing Active Fail!";
            break;
        case BuildSocketError:
            info.ret="Creat Socket Error!";
            break;
        case InstanceInvalid:
            info.ret="Invalid handle!";
            break;
        default:
            break;
        }
       info.endTime=QDateTime::currentDateTime().toString("hh:mm:ss.zzz");
       info.channel=instance;
       emit diagnoseResult(info);
}

void InstanceWidget::on_pushButton_5_clicked()
{
    running=false;
    if(thread)
        thread->wait();
}
