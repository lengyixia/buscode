#include "instancewidget.h"
#include "ui_instancewidget.h"
#include "Debus_Doip.h"
#include <QDateTime>
#include <QThread>
#include <QTimer>
#include <QDebug>

InstanceWidget::InstanceWidget(bool hasServer, QWidget *parent) :
    QWidget(parent),
    ui(new Ui::InstanceWidget)
{
    ui->setupUi(this);
    createDoipInstance(&instance,true);
    testpresnetTimer=new QTimer(this);
    testpresnetTimer->setInterval(1000);
    testpresnetTimer->callOnTimeout(this,[this](){
        qDebug()<<"send tester presnet";
        QByteArray req;
        req.append((char)0x00);
        sendDiag(0x3e,req);
    });
    ui->stackedWidget->setCurrentIndex(hasServer);
    connect(this,&InstanceWidget::singalEnableTeseterprenset,this,&InstanceWidget::setEnalbleTeseterprenset);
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
    setConnectECUDirectly(instance,true,ui->lineEdit->text().toLatin1().data(),ui->spinBox_4->value());
    setConnectTcpType(instance,ui->radioButton->isChecked());
}

void InstanceWidget::on_pushButton_4_clicked()
{
    if(running)
        return;
    setDoipAddress(instance,ui->spinBox_7->value(),ui->spinBox_8->value());
    thread=QThread::create(&InstanceWidget::runTest,this);
    running=true;
    thread->start();
    connect(thread,&QThread::finished,this,[=](){
      thread->deleteLater();
      thread=nullptr;
      if(ui->stackedWidget->currentIndex()==1)
          {
          destroyDoipInstance(instance);
      }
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
        req.append(0x01);
        sendDiag(0x10,req);
        for(int i=0;i<digNm;++i)
        {
            req.clear();
            req.append(0xf1).append((char)0x86);
            sendDiag(0x22,req);
            if(!running)
                break;
        }
        if(al<num)
        {
            emit singalEnableTeseterprenset(true);
            QThread::msleep(delay);
            emit singalEnableTeseterprenset(false);
        }
    }
    running=false;
}

int InstanceWidget::sendDiag(int service, const QByteArray &sdata)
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
        case DOIP_SUCCESS:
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
       return ret;
}

void InstanceWidget::on_pushButton_5_clicked()
{
    running=false;
    if(thread)
        thread->wait();
}

void InstanceWidget::on_pushButton_clicked()
{
    setUserSrcIp(instance,ui->checkBox->isChecked(),ui->lineEdit_2->text().toLatin1().data(),ui->spinBox_5->value());
}

void InstanceWidget::setEnalbleTeseterprenset(bool b)
{
    if(b)
        testpresnetTimer->start();
    else
        testpresnetTimer->stop();
}

void InstanceWidget::on_pushButton_3_clicked()
{
    int ret=setTcpClientConnectionToInstance(instance,ui->lineEdit_3->text().toLatin1().data(),ui->spinBox_6->value());
    ui->label_9->setText(QString("Set Client Ret:%1").arg(ret));
    setDisableRoatingActive(instance,true);
}

