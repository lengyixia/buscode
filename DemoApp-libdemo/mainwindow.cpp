#include "mainwindow.h"
#include "ui_mainwindow.h"

#include "wizbus_basic.h"
#include "wizbus_basic_c++.h"
#include <QDebug>
#include "wizbus_error.h"
#include "wizbus_can.h"
#include <QThread>
#include <QtEndian>
#include <QDateTime>
#include "wizbus_docan.h"

#include "wizbus_lin.h"
#include "wizbus_devsetting.h"
#include <QElapsedTimer>
#include "wizbus_dolin.h"
#include "wizbus_ethernet.h"
#include <QMessageBox>

#include "wizbus_flexray.h"
#include <QFileDialog>
#include <QtXlsx>
#include <iostream>

#define PORTNAME ui->comboBox->currentText().toLatin1().data()
#define DEVNAME  ui->comboBox_4->currentText().toLatin1().data()
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    wbCreateRecvHandle(&recvHandle,50000);

    canTestmodel=new LibDemoDataModel(this);
    ui->tableView->setModel(canTestmodel);

    linTestModel=new LibDemoDataModel(this);
    ui->linTableView->setModel(linTestModel);
    linSlaveTestModel=new LibDemoDataModel(this);
    ui->linslavetableview->setModel(linSlaveTestModel);
    QList<int> width;
    width<<150<<80<<100<<800<<120;
    for(int i=0;i<5;i++)
    {
        ui->tableView->setColumnWidth(i,width[i]);
    }

    width.clear();
    width<<180<<60<<70<<160<<70;
    for(int i=0;i<5;i++)
    {
        ui->linTableView->setColumnWidth(i,width[i]);
        ui->linslavetableview->setColumnWidth(i,width[i]);
    }

    qRegisterMetaType<PDataPoter>("PDataPoter&");
    qRegisterMetaType<PDataPoter>("PDataPoter");

    freshPageTime=new QTimer(this);
    // freshPageTime->start(200);
    freshPageTime->callOnTimeout(this,[&]()
                                 {
        qDebug()<<"cccccccccccccccc";
        ui->label_29->setText(QString::number(allsendnum));
        ui->label_30->setText(QString::number(allrecvOKnum));
        ui->label_44->setText(QString::number(allSendLinNum));
        ui->label_46->setText(QString::number(masterAllRecvLinOkNum));
        ui->label_48->setText(QString::number(masterAllRecvLinErroNum));

        ui->label_54->setText(QString::number(slaveAllRecvLinErroNum));
        ui->label_56->setText(QString::number(slaveAllRecvLinOkNum));

        ui->spinBox_16->setValue(allrecvErrornum);
        canTestmodel->rePage();
        linTestModel->rePage();
        linSlaveTestModel->rePage();

        wb_uint8_t txErrNum=0;
        wb_uint8_t rxErrNum=0;
        wb_uint32_t lostNum=0;
        wb_uint64_t time=0;
        int ret=wbReadCanErrorStatistics(ui->comboBox_2->currentText().toLatin1().data(),
                                  &rxErrNum,&txErrNum,&lostNum,&time);
        if(ret==SUCCESS)
        {
            ui->label_25->setText(QString::number(rxErrNum));
            ui->label_32->setText(QString::number(txErrNum));
            ui->label_34->setText(QString::number(lostNum));
        }

    });

    e2eSendTime.callOnTimeout(this,&MainWindow::runread4);
    normalSendTime.callOnTimeout(this,&MainWindow::runread5);

    ui->listView->setModel(&masterDataModel);
    ui->listView_2->setModel(&slaveDataModel);

    testGetChnTime.setInterval(1000);

    connect(&testGetChnTime,&QTimer::timeout,this,[](){
        char chn[500];
        int ret=wbGetAvaliableEthChns(chn,500);
        qDebug()<<"get ret:"<<ret<<QString(chn);
    });
    // testGetChnTime.start();
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_pushButton_clicked()
{
//    int ret=wbSetRecvFilterByMask((uchar*)ui->comboBox->currentText().toLatin1().data(),ui->spinBox_3->value(),ui->spinBox_4->value());
}

void MainWindow::on_pushButton_2_clicked()
{
    char channel[1024];
    int ret=wbGetAvaliableChns(channel,1024);
    if(ret==SUCCESS)
    {
        QString str((char*)channel);
        QStringList list=str.split(",");
        ui->comboBox->clear();
        ui->comboBox->addItems(list);
    }
}


void MainWindow::on_pushButton_3_clicked()
{
    char versin[1024];
    int ret=wbGetLibVersion(versin,1024);
    if(ret==SUCCESS)
    {
        qDebug()<<"version:"<<QString(versin);
    }
}


void MainWindow::on_pushButton_4_clicked()
{
    if(ui->comboBox->currentText().isEmpty())
        return;
    int ret=wbOpenChn(ui->comboBox->currentText().toLatin1().data(),10);
    qDebug()<<"ret:"<<ret;

}


void MainWindow::on_pushButton_5_clicked()
{
   int ret=wbOpenChn(ui->lineEdit->text().toLatin1().data(),10);
    qDebug()<<"ret:"<<ret;
}


void MainWindow::on_pushButton_6_clicked()
{
    int ret=wbCloseChn(ui->comboBox->currentText().toLatin1().data());
    qDebug()<<"ret:"<<ret;
}

void MainWindow::on_pushButton_7_clicked()
{
    wbMessageFilter filter;
    qDebug()<<"size:"<<sizeof(wbMessageFilter);
    wb_uint32_t s[2]={0x22,0x33};
    filter.directionFilter=OnlyRx;
    filter.filterMode=Black;
    filter.idList=(MessageID*)&s;
    filter.idLeng=2;
    filter.filterType=IdMask;
    wbSetRecvFilter(ui->comboBox->currentText().toLatin1().data()
                    ,&filter);
}


void MainWindow::on_pushButton_8_clicked()
{
    wbMessageFilter filter;
    wbGetRecvFilter(ui->comboBox->currentText().toLatin1().data(),
                  &filter);
    qDebug()<<"filter:"<<filter.directionFilter
             <<filter.filterMode
             <<filter.filterType
             <<filter.idList
             <<filter.idLeng;

}



void MainWindow::on_pushButton_9_clicked()
{

}

QByteArray fromQString(const QString& str)
{
    QByteArray arr=str.toLatin1();
    QByteArray ret;
    for(auto ch:arr)
        ret.push_back(ch-0x30);
    return ret;
}

void MainWindow::on_pushButton_10_clicked()
{
    QByteArray arr;
    if(ui->checkBox_3->isChecked())
        arr=QByteArray::fromHex(ui->lineEdit_6->text().toLatin1());
    else
        arr=fromQString(ui->lineEdit_6->text());

    int ret= wbSendDoCanData(PORTNAME,(quint8*)arr.data(),arr.size(),
                            ui->checkBox_5->isChecked());
    if(ret==SUCCESS)
    {
    }
    else
    {
        ui->label_13->setText(QString("命令返回值错误：%1").arg(ret));
    }
}


void MainWindow::on_pushButton_11_clicked()
{
  QByteArray data=QByteArray::fromHex(ui->lineEdit_5->text().toLatin1());
  int ret= wbSendRawDataToDev(DEVNAME,(uchar*)data.data(),data.size());
  qDebug()<<"ret:"<<ret;
}

void MainWindow::on_pushButton_12_clicked()
{
     QByteArray arr;
     arr.append(0xaf);
     arr.append(0x80);
     arr.append(0xc6);
     char rec[128]={0};
     wb_uint32_t recv=sizeof(rec);

     int ret=wbSendCommandWaitResponse(DEVNAME,(uchar*)arr.data(),arr.length(),(uchar*)rec,&recv,1000);
     qDebug()<<"ret:"<<ret<<QByteArray(rec,recv).toHex(' ');
     qDebug()<<"len"<<recv;

}


void MainWindow::on_pushButton_13_clicked()
{
     int ret=wbEnableEmbeddedEmulation(PORTNAME,1);
     qDebug()<<"ret:"<<ret;
}


void MainWindow::on_pushButton_14_clicked()
{
     uchar c;
     int ret=wbGetEmbeddedEmulationState(PORTNAME,&c);
     qDebug()<<"c:"<<c;
}


void MainWindow::on_pushButton_15_clicked()
{
     int ret=wbRebootDevice(PORTNAME);
     qDebug()<<"ret:"<<ret;
}


void MainWindow::on_pushButton_16_clicked()
{
     uchar ch[20];
     uchar size=20;
     int ret=wbGetMacAddr(DEVNAME,ch,&size);
     qDebug()<<QByteArray((char*)ch,size).toHex(' ');
}



void MainWindow::on_pushButton_17_clicked()
{
     quint32 ip=0,mask=0,gateway=0;
     int ret=wbGetIpSettings(PORTNAME,&ip,&mask,&gateway);
     qDebug()<<ip<<mask<<gateway;
}


void MainWindow::on_pushButton_18_clicked()
{
     quint16 port=0;
     int ret=wbGetUdpPort(DEVNAME,&port);
     qDebug()<<"port:"<<port;
}

void MainWindow::on_pushButton_19_clicked()
{
     quint32 ip=0xafddccbb;
     quint32 mask=0xffffff00;
     quint32 gateway=0xafddcc01;
     int ret=wbSetIpAddress(PORTNAME,ip,mask,gateway);
     qDebug()<<"ret:"<<ret;

     quint16 prot=2222;
     ret=wbSetUdpPort(PORTNAME,prot);
     qDebug()<<"ret:"<<ret;

}

void MainWindow::on_pushButton_20_clicked()
{
     uchar ch[120];
     quint8 leng=120;
     int ret=wbGetDeviceTime(DEVNAME,ch,leng);
     qDebug()<<"time:"<<QString((char*)ch);
}

void MainWindow::on_pushButton_21_clicked()
{
     char channel[1024];
     int ret=wbGetAvaliableCanChns(channel,1024);
     if(ret==SUCCESS)
     {
        QString str((char*)channel);
        QStringList list=str.split(",");
        ui->comboBox_2->clear();
        ui->comboBox_2->addItems(list);
     }
}

#define CANPORT ui->comboBox_2->currentText().toLatin1().data()
void MainWindow::on_pushButton_22_clicked()
{
     int ret=wbOpenCanChn(ui->comboBox_2->currentText().toLatin1().data(),1000);
     qDebug()<<"ret:"<<ret;
     wbEnableRecvByChn(ui->comboBox_2->currentText().toLatin1().data(),1);
}


void MainWindow::on_pushButton_23_clicked()
{
     int ret=wbCloseCanChn(ui->comboBox_2->currentText().toLatin1().data());
     qDebug()<<"ret:"<<ret;
}

void MainWindow::on_pushButton_24_clicked()
{
     if(sending.empty())
     {
//           recvNum.clear();
        SendObject::clearNum();
     }
     QString port=ui->comboBox_2->currentText();
     if(sending.contains(port))
        return;
     SendObject* boj(new SendObject(port,ui->spinBox_8->value(),
     ui->spinBox_5->value(),ui->spinBox_6->value(),ui->lineEdit_4->text().toInt(nullptr,16),
                                    nullptr));
     sending[port]=boj;
     QThread* txthread=new QThread(this);
     boj->setFrameSize(ui->spinBox_9->value());
     boj->setOption(ui->checkBox->isChecked(),ui->checkBox_2->isChecked());
     boj->setUseTime(ui->radioButton_3->isChecked());
     boj->setUseMyData(ui->radioButton->isChecked());
     boj->setUserData(QByteArray::fromHex(ui->lineEdit_3->text().toLatin1()));
     boj->moveToThread(txthread);
     txthread->start();
     connect(boj,&SendObject::finished,txthread,&QThread::quit);
     connect(boj,&SendObject::finished,this,&MainWindow::txFinished);
     connect(txthread,&QThread::finished,txthread,&QThread::deleteLater);
     connect(boj,&SendObject::allSendFrame,this,&MainWindow::displaySendnum);
}

void MainWindow::on_checkBox_toggled(bool checked)
{
     int ret=wbSetCanfdOption(CANPORT,checked,ui->checkBox_2->isChecked());
}

void MainWindow::on_pushButton_25_clicked()
{
     reading=true;
     readingThread=QThread::create(&MainWindow::runRead,this);
     connect(readingThread,&QThread::finished,this,[&](){
         readingThread->deleteLater();
         readingThread=nullptr;
     });
     readingThread->start();
}

void MainWindow::runRead()
{
     #define READNUM 5000
     PRxMsgVec vec;
     while(reading)
     {
        vec.clear();
        wb_uint32_t readnum=READNUM;
        int ret=wbRecvHandleMsg(recvHandle,vec,&readnum,1);
        int ok=0;int ng=0;
        if(ret==SUCCESS)
        {
            PDataPoter ddd(new std::vector<PData>);
            for(int i=0;i<readnum;i++)
            {
                qDebug()<<"msg name:"<<QString(vec[i]->frameName);
                PData recdata(new MessageStruct);

                recdata->time=QDateTime::fromSecsSinceEpoch(vec[i]->m_timestamp.stamp.time_t).toString("yyyy-MM-dd hh:mm:ss");
                recdata->time.append(".").append(QString::number(vec[i]->m_timestamp.stamp.millisecond));
                recdata->time.append(".").append(QString::number(vec[i]->m_timestamp.stamp.microsecond));
                recdata->id.append(QString::number(vec[i]->m_Id.canId,16));
                recdata->channel=QString((char*)vec[i]->chnName);
                recdata->errorcode=QString(QByteArray::fromRawData((char*)&(vec[i]->m_errCode),2).toHex(' '));
                if(recdata->errorcode=="00 00")
                {
                    ok++;
                    recdata->showRed=0;
                }
                else
                {
                    ng++;
                    recdata->showRed=1;
                }
                recdata->data=QString(QByteArray((char*)vec[i]->data,vec[i]->dataLeng).toHex(' '));
                ddd->emplace_back(recdata);

            }
            allrecvOKnum+=ok;
            allrecvErrornum+=ng;

            QMetaObject::invokeMethod(canTestmodel,"appendData",Q_ARG(PDataPoter,ddd));

        }
        else
        {
          QThread::msleep(1);
        }
     }
}

void MainWindow::runread2()
{
     QString portName=ui->comboBox_2->currentText();

     while(reading)
     {

        wb_uint8_t flag=0;
        wb_uint32_t id;
        wb_uint8_t data[64];
        wb_uint8_t len=sizeof(data);
        TIMESTAMP time;
        wb_uint16_t errocode;
        char msgName[120];
        int ret= wbRecvCanMsgExt(portName.toLatin1().data(),
                         &flag,&id,data,&len,&time.alltime,&errocode,msgName,10);
        std::vector<PData> ddd;
        if(ret==SUCCESS){
            qDebug()<<"msg Name:"<<QString(msgName);
            PData recdata(new MessageStruct);
          recdata->time=QDateTime::fromSecsSinceEpoch(time.stamp.time_t).toString("yyyy-MM-dd hh:mm:ss");
          recdata->time.append(".").append(QString::number(time.stamp.millisecond));
          recdata->time.append(".").append(QString::number(time.stamp.microsecond));
          recdata->id.append(QString::number(id,16));
          recdata->channel=portName;
          recdata->errorcode=QString(QByteArray::fromRawData((char*)&(errocode),2).toHex(' '));
          recdata->data=QString(QByteArray((char*)data,len).toHex(' '));
          ddd.emplace_back(recdata);
          QMetaObject::invokeMethod(canTestmodel,"appendData",Q_ARG(const std::vector<PData>&,ddd));

        }
        else
        {
            qDebug()<<"rettttt:"<<ret;
            QThread::msleep(1);
        }
     }
}

void MainWindow::runread3()
{
    QString portName=ui->comboBox_2->currentText();

    while(reading)
    {
        RxDataMessage rx[1024];
        wb_uint32_t rxnum=1024;
        int ret=wbRecvMsgBlocked(portName.toLatin1().data(),rx,&rxnum,1000);
        std::vector<PData> ddd;
        if(ret==SUCCESS){
            qDebug()<<"rx success"<<rxnum;

        }
        else
        {
            qDebug()<<"rettttt:"<<ret<<rxnum;
            QThread::msleep(1);
        }
    }
}

void MainWindow::runread4()
{
   QString portName=ui->comboBox_2->currentText();
    for(auto& str:FNameList)
   {
       auto c=rollCounter.value(str,0);
       int ret=wbSendCanFrameHasE2eExt(portName.toLatin1().data(),str.toLatin1().data(),0xc0,c);
       rollCounter[str]= ++c;
    }
}
void MainWindow::runread5()
{
    QString portName=ui->comboBox_2->currentText();
    for(auto& str:FNameList)
    {
        int ret=wbSendCanFrame(portName.toLatin1().data(),str.toLatin1().data(),0xc0);
    }
}



void MainWindow::on_pushButton_28_clicked()
{
   qDebug()<<sending.size();
   for(auto &cl:sending)
        QMetaObject::invokeMethod(cl,"quit");
   sending.clear();

}

void MainWindow::on_pushButton_29_clicked()
{
     reading=false;
}

void MainWindow::on_pushButton_26_clicked()
{
     auto func=std::bind(&MainWindow::callback,this,std::placeholders::_1,
                           std::placeholders::_2,std::placeholders::_3,
                           std::placeholders::_4,std::placeholders::_5,
                           std::placeholders::_6,std::placeholders::_7
                           );
     int ret=wbSetCanHandleRecvCallBackObj(recvHandle,func);
     qDebug()<<"ret:"<<ret;
}

void MainWindow::callback(wb_uint8_t, wb_uint32_t id, wb_uint8_t leng, wb_uint8_t * data,
                          wb_uint64_t time,
                          wb_uint16_t errcode,
                          wb_int8_t* ch
                          )
{
     TIMESTAMP tsp;
     tsp.alltime=time;
     PData recdata(new MessageStruct);

     recdata->time=QDateTime::fromSecsSinceEpoch(tsp.stamp.time_t).toString("yyyy-MM-dd hh:mm:ss");
     recdata->time.append(".").append(QString::number(tsp.stamp.millisecond));
     recdata->time.append(".").append(QString::number(tsp.stamp.microsecond));
     recdata->id.append(QString::number(id,16));
     recdata->channel=QString((char*)ch);
     recdata->errorcode=QString(QByteArray::fromRawData((char*)&errcode,2).toHex(' '));
     recdata->data=QString(QByteArray((char*)data,leng).toHex(' '));
     std::vector<PData> ddd;
     ddd.push_back(recdata);
     if(recdata->errorcode=="00 00")
     {
        allrecvOKnum++;
     }
     else
     {
        allrecvErrornum++;
     }
     QMetaObject::invokeMethod(canTestmodel,"appendData",Q_ARG(const std::vector<PData>&,ddd));
}

void MainWindow::on_pushButton_27_clicked()
{
     wbClearRecvCallBackFromCanHandle(recvHandle);
}

void MainWindow::on_checkBox_2_toggled(bool checked)
{
  int ret=wbSetCanfdOption(CANPORT,ui->checkBox->isChecked(),checked);
}

void MainWindow::on_pushButton_30_clicked()
{
  wbEnableDoCanByChn(PORTNAME,true);
}

void MainWindow::on_pushButton_31_clicked()
{
  wbEnableDoCanCanfd(PORTNAME,true,8);
}

void MainWindow::on_pushButton_32_clicked()
{
  wbSetDoCanIds(PORTNAME,ui->spinBox_12->value(),ui->spinBox_13->value());
}


void MainWindow::on_pushButton_33_clicked()
{
  wbBindChnToHandle(recvHandle,CANPORT);
}


void MainWindow::on_pushButton_34_clicked()
{
  wbUnbindChnFromHandle(recvHandle,CANPORT);
}

void MainWindow::closeEvent(QCloseEvent *)
{
  for (auto s : sending) {
        QMetaObject::invokeMethod(s,"quit",Qt::BlockingQueuedConnection);
  }
  reading=false;
  if(readingThread)
     readingThread->wait(1000);
  freshPageTime->stop();
}

void MainWindow::on_pushButton_35_clicked()
{
  allsendnum=0;
  allrecvOKnum=0;
  allrecvErrornum=0;
  ui->label_29->setText(QString::number(0));
  ui->label_30->setText(QString::number(0));
  ui->spinBox_16->setValue(allrecvErrornum);
  SendObject::clearAllSend();
}

void MainWindow::on_checkBox_4_toggled(bool checked)
{
  int ret;
  ret=wbEnableCanBusloadCal(ui->comboBox_2->currentText().toLatin1().data(),checked);

  qDebug()<<"set rret:"<<ret;
  auto func=std::bind(&MainWindow::getbuslod,this,std::placeholders::_1,std::placeholders::_2,std::placeholders::_3);
  wbSetRecvBusLoadCallBackObj(ui->comboBox_2->currentText().toLatin1().data(),func);
}

void MainWindow::getbuslod(float rate, wizbus::TIMESTAMP time, char *portname)
{
  QString load=QString::number(rate);
  QMetaObject::invokeMethod(ui->label_20,"setText",Q_ARG(const QString&,load));
  qDebug()<<"rate:"<<rate<<"time:"<<time.stamp.time_t;
}


void MainWindow::on_pushButton_37_clicked()
{
  char channel[1024];
  int ret=wbGetAvaliableCanChns(channel,1024);
  if(ret==SUCCESS)
  {
        QString str((char*)channel);
        QStringList list=str.split(",");
        ui->comboBox_3->clear();
        ui->comboBox_3->addItems(list);
  }
}


void MainWindow::on_pushButton_38_clicked()
{
  QString port=ui->comboBox_3->currentText();
  int ret=wbOpenChn(port.toLatin1().data(),1000);
  if(ret==SUCCESS)
  {
        qDebug()<<"here";
        ret= wbEnableDoCanByChn(port.toLatin1().data(),true);
        qDebug()<<"ret"<<ret;
        if(ret==SUCCESS)
            wbEnableRecvByCanChn(port.toLatin1().data(),true);
//        if(ret==SUCCESS)
//        {
//          qDebug()<<"here2";
//          auto func=std::bind(&MainWindow::recvDianoseData,this,std::placeholders::_1,std::placeholders::_2);
//          wbSetDoCanRecvDataCallBackObj((wb_uint8_t*)port.toLatin1().data(),func);
//        }
  }
}


void MainWindow::on_pushButton_39_clicked()
{
  QString port=ui->comboBox_3->currentText();
  int ret=wbCloseChn(port.toLatin1().data());
}


void MainWindow::on_pushButton_40_clicked()
{
  QString port=ui->comboBox_3->currentText();
  int id1=ui->lineEdit_7->text().toInt(nullptr,16);
  int id2=ui->lineEdit_8->text().toInt(nullptr,16);
  int ret=wbSetDoCanIds(port.toLatin1().data(),id1,id2);
  qDebug()<<"ret:"<<ret;
}

void MainWindow::on_pushButton_41_clicked()
{
  ui->lineEdit_10->clear();
  auto port=ui->comboBox_3->currentText().toLatin1();
  QByteArray arr=QByteArray::fromHex(ui->lineEdit_9->text().remove(QRegExp("\\s")).toLatin1());
  qDebug()<<"tx arr:"<<arr.toHex(' ');
  QElapsedTimer time;
  time.start();
  int ret=wbSendDoCanData(port.data(),(wb_uint8_t*)arr.data()
                                   ,arr.size(),ui->checkBox_5->isChecked(),7000);
  qDebug()<<"ret:"<<ret<<time.elapsed();
  if(ret==SUCCESS)
  {

  }
  else
      ui->lineEdit_10->setText("send request error");
}

void MainWindow::on_pushButton_42_clicked()
{
  QString port=ui->comboBox_3->currentText();
  int ret=wbClearDoCanConfig(port.toLatin1().data());
  qDebug()<<"ret:"<<ret;
}

void MainWindow::recvDianoseData(quint8 *ch, quint16 len)
{
  QByteArray arr((char*)ch,len);
  QMetaObject::invokeMethod(ui->lineEdit_10,"setText",Q_ARG(const QString&,arr.toHex(' ')));
}


void MainWindow::on_pushButton_43_clicked()
{
  int ret=wbSetCanBaudrate(ui->comboBox_2->currentText().toLatin1().data(),500000);
  qDebug()<<"ret:"<<ret;
}


void MainWindow::on_pushButton_44_clicked()
{
    SamplePoint sample{
        1000000,85.0,7,7,2,1,1
    };
    int ret=wbSetCanSamplePoint(ui->comboBox_2->currentText().toLatin1().data(),
                      &sample,1,false);
  qDebug()<<"ret:"<<ret;
}


void MainWindow::on_pushButton_45_clicked()
{
    SamplePoint smaple;
    wb_uint8_t option;
    int ret=wbGetCanSamplePoint(ui->comboBox_2->currentText().toLatin1().data(),
                                  &option,&smaple,false);
    qDebug()<<"ret:"<<ret<<"option"<<option<<smaple.baudrate<<smaple.sample<<smaple.pro_seg
             << smaple.phase_seg1<< smaple.phase_seg2;
}


void MainWindow::on_checkBox_5_toggled(bool checked)
{
  int dlc=ui->comboBox_5->currentText().toInt();
  int ret=wbEnableDoCanCanfd(ui->comboBox_3->currentText().toLatin1().data(),checked,dlc);
  qDebug()<<"ret:"<<ret;
}


void MainWindow::on_pushButton_46_clicked()
{
    SamplePoint sp[24];
    wb_uint16_t sz=24;
    wb_uint64_t rate=ui->comboBox_23->currentText().toInt();
    int ret=wbGetCanSamplePointList(ui->comboBox_2->currentText().toLatin1().data()
                                      ,rate,sp,&sz,false);
    qDebug()<<"ret:"<<ret;
    if(ret==SUCCESS)
    for(int i=0;i<sz;i++)
    {
        qDebug()<<QString("sample%1:").arg(i)<<sp[i].baudrate<<sp[i].sample
                 <<sp[i].pro_seg<<sp[i].phase_seg1<<sp[i].phase_seg2<<sp[i].preDivider<<sp[i].rJumpwidth;
    }
}


void MainWindow::on_pushButton_47_clicked()
{
  char name[1024];
  quint16 size=1024;
  int ret=wbGetDevNames(name,size);
  qDebug()<<QString((char*)(name));
  qDebug()<<"ret:"<<ret;
}

void MainWindow::displaySendnum(int num)
{
  allsendnum=num;
}

void MainWindow::txFinished(const QString &port)
{
  sending[port]->deleteLater();
  sending.remove(port);
}

void MainWindow::checkLostNum()
{
  /*
  qDebug()<<"start check!";
  std::sort(recvNum.begin(),recvNum.end()); //按照从小到大的顺序排列
  QList<long long> lostNum;

  qDebug()<<"all recv num:"<<recvNum.size();
  for(int i=1;i<recvNum.size();i++)
  {
      int sub=recvNum[i]-recvNum[i-1];
      qDebug()<<recvNum[i]<<recvNum[i-1];
      if(sub!=1)
      {
          for(int j=1;j<sub;j++)
                lostNum<<(recvNum[i-1]+j);
      }
  }

  QString str;
  qDebug()<<"lost size:"<<lostNum.size();
  for(int i=0;i<lostNum.size();i++)
  {
      if(i%10!=0)
          str.append(",");
      if(i%10==0)
          str.append("\n\r");
      str.append(QString::number(lostNum[i]));
  }
  ui->plainTextEdit->setPlainText(str);
  ui->label_25->setText(QString::number(lostNum.size()));
  qDebug()<<"end check!";
*/
}


void MainWindow::on_pushButton_48_clicked()
{
  QString port=ui->comboBox_3->currentText();
  int ret=wbSetDoCanReqPaddingData(port.toLatin1().data(),ui->spinBox_18->value(),true);
  qDebug()<<"ret:"<<ret;
}


void MainWindow::on_pushButton_49_clicked()
{
  char names[1024];
  quint16 len=1024;
  int ret=wbGetDevNames(names,len);

  qDebug()<<"len:"<<len;
  if(ret==SUCCESS)
  {
      QString str((char*)names);
      QStringList list=str.split(",");
      ui->comboBox_4->clear();
      ui->comboBox_4->addItems(list);
  }
}


void MainWindow::on_pushButton_50_clicked()
{
  qDebug()<<wbOpenCanChn(ui->comboBox_2->currentText().toLatin1().data(),1000);
  qDebug()<<wbBindChnToHandle(recvHandle,CANPORT);

}


void MainWindow::on_pushButton_51_clicked()
{
  qDebug()<<wbCloseCanChn(ui->comboBox_2->currentText().toLatin1().data());
  qDebug()<<wbUnbindChnFromHandle(recvHandle,CANPORT);
}


void MainWindow::on_pushButton_52_clicked()
{
  reading=true;
  readingThread2=QThread::create(&MainWindow::runread2,this);
  connect(readingThread2,&QThread::finished,this,[&](){
      readingThread2->deleteLater();
      readingThread2=nullptr;
  });
  readingThread2->start();
}

#define LINMASTERCHN ui->comboBox_6->currentText().toLatin1().data()
#define LINSLAVECHN ui->comboBox_12->currentText().toLatin1().data()

void MainWindow::on_pushButton_53_clicked()
{
  char channel[1024];
  int ret=wbGetAvaliableLinChns(channel,1024);
  if(ret==SUCCESS)
  {
      QString str((char*)channel);
      QStringList list=str.split(",");
      ui->comboBox_6->clear();
      ui->comboBox_6->addItems(list);
  }
}


void MainWindow::on_pushButton_54_clicked()
{
  int ret=wbOpenLinChn(LINMASTERCHN,2000);
  qDebug()<<"ret:"<<ret;
  ret=wbEnableRecvByChn(LINMASTERCHN,true);
  qDebug()<<"ret:"<<ret;
}


void MainWindow::on_pushButton_55_clicked()
{
  int ret=wbSetLinBaudrate(LINMASTERCHN,ui->spinBox_19->value());
   qDebug()<<"ret:"<<ret;
}


void MainWindow::on_pushButton_56_clicked()
{
   unsigned short rate=0;
   int ret=wbGetLinBaudrate(LINMASTERCHN,&rate);
   if(ret==0)
      ui->label_26->setText(QString::number(rate));
   else
      qDebug()<<__LINE__<<ret;
}

void MainWindow::on_pushButton_57_clicked()
{
   int ret=wbCloseLinChn(LINMASTERCHN);
   qDebug()<<"ret:"<<ret;
}


void MainWindow::on_pushButton_58_clicked()
{
   int ret=wbSetLinVersion(LINMASTERCHN,ui->comboBox_7->currentIndex());
   qDebug()<<"ret:"<<ret;
}



void MainWindow::on_pushButton_59_clicked()
{
   wb_uint8_t ver;
   wbGetLinVersion(LINMASTERCHN,&ver);

   ui->label_27->setText(ver==1?"lin 2.0":"lin 1.3");
}


void MainWindow::on_pushButton_62_clicked()
{
   int ret;
//  ret=wbOpenLinChn(LINCHN,1000);
//   qDebug()<<"open ret:"<<ret;
//   ret=wbSetLinBaudrate(LINCHN,10000);
//   qDebug()<<"badurate rate:"<<ret;
//   QByteArray arr=QByteArray::fromHex(ui->lineEdit_12->text().toLatin1());
//   ret=wbSetLinSlaveData(LINCHN,ui->lineEdit_11->text().toUInt(nullptr,16),(uchar*)arr.data(),arr.size(),true);
//   qDebug()<<"ret:"<<ret;

//   ret=wbEnableLinSlaveData(LINCHN,ui->lineEdit_11->text().toUInt(nullptr,16),true);
//   qDebug()<<"ret:"<<ret;

   ret= wbLinMasterSendHead(LINMASTERCHN,ui->lineEdit_13->text().toInt(nullptr,16));
//   qDebug()<<"ret:"<<ret;

//   wb_uint8_t flag;
//   wb_uint8_t linId;
//   wb_uint8_t linData[16];
//   wb_uint8_t size=16;
//   wb_uint8_t checkSum;

//   wb_uint64_t time;
//   wb_uint16_t errorcode;
//   ui->label_28->clear();
//   ret=wbRecvLinMessage(LINCHN,&flag,&linId,linData,&size,&checkSum,&time,&errorcode,100);
//   if(ret==SUCCESS)
//   {
//      QByteArray recv((char*)linData,size);
//      ui->label_28->setText(recv.toHex(' '));
//   }
//   else
//      qDebug()<<"read ret:"<<ret;
}


void MainWindow::on_pushButton_63_clicked()
{
   wb_uint8_t flag;
   wb_uint8_t linId;
   wb_uint8_t linData[16];
   wb_uint8_t size=16;
   wb_uint8_t checkSum;

   wb_uint64_t time;
   wb_uint16_t errorcode;

   int ret=wbRecvLinMsg(LINMASTERCHN,&flag,&linId,linData,&size,&checkSum,&time,&errorcode,100);
   if(ret==SUCCESS)
   {
      QByteArray recv((char*)linData,size);
      ui->label_28->setText(recv.toHex(' '));

      qDebug()<<"ddd:"<<flag<<linId<<size<<checkSum<<time<<errorcode;
   }
   else
      qDebug()<<"read ret:"<<ret;
}


void MainWindow::on_pushButton_64_clicked()
{
   QByteArray data=QByteArray::fromHex(ui->lineEdit_14->text().toLatin1());
    int ret=wbLinMasterSendHeadWithData(LINMASTERCHN,ui->lineEdit_13->text().toInt(nullptr,16)
                                   ,(wb_uint8_t*)data.constData(),data.size(),true);
   qDebug()<<"send ret:"<<ret;
}


void MainWindow::on_pushButton_65_clicked()
{
   wb_uint8_t data[1024];
   wb_uint16_t size=sizeof(data);
   qDebug()<<"start time:"<<QDateTime::currentDateTime();
   int ret=wbRecvDoCanData(ui->comboBox_3->currentText().toLatin1().data(),data,&size,1000);
   qDebug()<<"start time:"<<QDateTime::currentDateTime();
}


void MainWindow::on_pushButton_66_clicked()
{
   char channel[1024];
   int ret=wbGetAvaliableLinChns(channel,1024);
   if(ret==SUCCESS)
   {
      QString str((char*)channel);
      QStringList list=str.split(",");
      ui->comboBox_12->clear();
      ui->comboBox_12->addItems(list);
   }
}


WB_HANDLE linSlaveHandle;
void MainWindow::on_pushButton_68_clicked()
{
   int ret=wbOpenLinChn(LINSLAVECHN,2000);
   qDebug()<<"ret:"<<ret;

   ret=wbCreateLinRecvHandle(&linSlaveHandle,1000);

   wbBindChnToLinHandle(linSlaveHandle,LINSLAVECHN);
}

void MainWindow::on_pushButton_60_clicked()
{
   QByteArray arr=QByteArray::fromHex(ui->lineEdit_12->text().toLatin1());
   int ret=wbSetLinSlaveData(LINSLAVECHN,ui->lineEdit_11->text().toUInt(nullptr,16),(uchar*)arr.data(),arr.size(),true);
   qDebug()<<"ret:"<<ret;
}

void MainWindow::on_pushButton_61_clicked()
{
   int ret=wbEnableLinSlaveData(LINSLAVECHN,ui->lineEdit_11->text().toUInt(nullptr,16),true);
   qDebug()<<"ret:"<<ret;
}
void MainWindow::on_pushButton_67_clicked()
{
   wb_uint8_t flag;
   wb_uint8_t linId;
   wb_uint8_t linData[16];
   wb_uint8_t size=16;
   wb_uint8_t checkSum;

   wb_uint64_t time;
   wb_uint16_t errorcode;

   int ret=wbRecvLinMsg(LINSLAVECHN,&flag,&linId,linData,&size,&checkSum,&time,&errorcode,100);
   if(ret==SUCCESS)
   {
      QByteArray recv((char*)linData,size);
      ui->label_14->setText(recv.toHex(' '));

      qDebug()<<"ddd:"<<flag<<linId<<size<<checkSum<<time<<errorcode;
   }
   else
      qDebug()<<"read ret:"<<ret;
}


void MainWindow::on_pushButton_69_clicked()
{
   wb_uint8_t flag;
   wb_uint8_t linId;
   wb_uint8_t linData[16];
   wb_uint8_t size=16;
   wb_uint8_t checkSum;

   wb_uint64_t time;
   wb_uint16_t errorcode;
   wb_int8_t linChn[20];

   int ret=wbRecvMsgByLinHandle(linSlaveHandle,&flag,&linId,linData,&size,&checkSum,&time,&errorcode,100,linChn);
   if(ret==SUCCESS)
   {
      QByteArray recv((char*)linData,size);
      ui->label_15->setText(recv.toHex(' '));

      qDebug()<<"ddd:"<<flag<<linId<<size<<checkSum<<time<<errorcode;
   }
   else
      qDebug()<<"read ret:"<<ret;
}


void MainWindow::on_pushButton_70_clicked()
{
   TxDataMessage msg;
   msg.m_Id.msgid=ui->lineEdit_16->text().toInt(nullptr,16);
   QByteArray data=QByteArray::fromHex(ui->lineEdit_17->text().toLatin1());
   msg.data=(wb_uint8_t*)data.data();
   msg.dataLen=data.size();
   msg.option.CanOption.option=0;


   int ret=wbSetCycleMsgInHw(DEVNAME,
                                  ui->spinBox_10->value(),
                                  ui->spinBox_11->value(),
                                  ui->spinBox_12->value()
                                 ,&msg);

   qDebug()<<"ret:"<<ret;
}


void MainWindow::on_pushButton_71_clicked()
{
   int ret=wbEnableCycleMsgInHw(DEVNAME,ui->spinBox_10->value(),true);
   qDebug()<<"enable ret:"<<ret;
}


void MainWindow::on_pushButton_72_clicked()
{
   int ret=wbEnableCycleMsgInHw(DEVNAME,ui->spinBox_10->value(),false);
   qDebug()<<"enable ret:"<<ret;
}


void MainWindow::on_pushButton_73_clicked()
{
   int ret=wbEnableDoLin(LINMASTERCHN,true);
   qDebug()<<"ret1:"<<ret;
   ret=wbSetDoLinMode(LINMASTERCHN,0);
   qDebug()<<"ret2:"<<ret;
}


void MainWindow::on_pushButton_84_clicked()
{
   int ret=wbEnableDoLin(LINSLAVECHN,true);
   qDebug()<<"ret1:"<<ret;
   ret=wbSetDoLinMode(LINSLAVECHN,1);
   qDebug()<<"ret2:"<<ret;
}


void MainWindow::on_pushButton_76_clicked()
{
   QByteArray arr=QByteArray::fromHex(ui->lineEdit_18->text().toLatin1());
   int ret=wbSetDoLinPadding(LINMASTERCHN,true,arr.toShort());
   qDebug()<<"ret:"<<ret;
}


void MainWindow::on_pushButton_78_clicked()
{
   QByteArray arr=QByteArray::fromHex(ui->lineEdit_20->text().toLatin1());
   int ret=wbSetDoLinPadding(LINSLAVECHN,true,arr.toShort());
   qDebug()<<"ret:"<<ret;
}


void MainWindow::on_pushButton_79_clicked()
{
   QByteArray arr=QByteArray::fromHex(ui->lineEdit_21->text().toLatin1());
   int ret=wbSetDoLinMasterNad(LINMASTERCHN,arr.toShort());
   qDebug()<<"ret:"<<ret;
}


void MainWindow::on_pushButton_80_clicked()
{
   QByteArray arr=QByteArray::fromHex(ui->lineEdit_22->text().toLatin1());
   int ret=wbSetDoLinMasterNad(LINSLAVECHN,arr.toShort());
   qDebug()<<"ret:"<<ret;
}


void MainWindow::on_pushButton_77_clicked()
{
   QByteArray arr=QByteArray::fromHex(ui->lineEdit_19->text().toLatin1());
   int ret=wbSetDoLinStMin(LINSLAVECHN,arr.toShort());
   qDebug()<<"ret1:"<<ret;
   ret=wbSetDoLinStMin(LINMASTERCHN,arr.toShort());
   qDebug()<<"ret2:"<<ret;
}



void MainWindow::on_pushButton_81_clicked()
{
    QByteArray arr(4001,'\0');
    for(int i=0;i<arr.size();i++){
        arr[i]=i;
    }
   // QByteArray arr=QByteArray::fromHex(ui->lineEdit_23->text().toLatin1());
   int ret=wbSendDoLinData(LINMASTERCHN,(wb_uint8_t*)arr.data(),arr.length(),3000);
   qDebug()<<__LINE__<<ret;
   QThread::msleep(50);
   // on_pushButton_74_clicked();

}


void MainWindow::on_pushButton_74_clicked()
{
   int ret=wbSendDoLinData(LINMASTERCHN,nullptr,0);
   qDebug()<<__LINE__<<ret;
}


void MainWindow::on_pushButton_82_clicked()
{
   ui->label_40->clear();
   uchar linid,nad;
   uchar buffer[1024];
   wb_uint16_t size=sizeof(buffer);
   int ret=wbRecvDoLinData(LINMASTERCHN,&linid,&nad,buffer,&size,1000);
   if(ret==SUCCESS)
   {
      ui->label_40->setText(QByteArray((char*)buffer,size).toHex(' '));
   }
   else
      qDebug()<<__LINE__<<ret;
}


void MainWindow::on_pushButton_83_clicked()
{
   auto func=std::bind(&MainWindow::SlaveRecv,this,std::placeholders::_1,std::placeholders::_2,std::placeholders::_3,std::placeholders::_4);
   int ret=wbSetDoLinRecvDataCallBackObj(LINSLAVECHN,func);
   qDebug()<<__LINE__<<ret;
}

void MainWindow::SlaveRecv(wb_uint8_t id, wb_uint8_t nad, wb_uint8_t *data, wb_uint16_t dataLen)
{
   qDebug()<<"recv dolin data:"<<(int)id<<(int)nad<<dataLen<<data;
   QByteArray arr=QByteArray::fromHex(ui->lineEdit_24->text().toLatin1());
   int ret=wbSendDoLinData(LINSLAVECHN,(uchar*)arr.data(),arr.size());
   qDebug()<<__LINE__<<ret;
}


void MainWindow::on_pushButton_75_clicked()
{
    wb_uint8_t id[100];
    wb_uint8_t num[1];
    int ret=wbGetSlaveIds(LINSLAVECHN,id,num);
    qDebug()<<ret;
}

void connectState(bool state){
    qDebug()<<"state change:"<<state;
}

void MainWindow::on_pushButton_85_clicked()
{
    setCommWithIengineStateCallBack(connectState);
}


void MainWindow::on_listView_customContextMenuRequested(const QPoint &pos)
{
    auto index=ui->listView->currentIndex();
    if(!index.isValid())
        return;
    auto m_contexMenu=new QMenu(this);
    connect(m_contexMenu,&QMenu::aboutToHide,m_contexMenu,&QMenu::deleteLater);
    auto act=m_contexMenu->addAction("remove");
    connect(act,&QAction::triggered,this,[=]{
        auto row=index.row();
        masterMsgList.removeAt(row);
        QStringList list;
        for(int i=0;i<masterMsgList.size();i++)
            list<<QString("id:0x%1,   data:%2").
                    arg(QString::number(masterMsgList.at(i).first,16),QString(masterMsgList.at(i).second.toHex(' ')));
        masterDataModel.setStringList(list);
    });
    m_contexMenu->exec(ui->listView->mapToGlobal(pos));
}


void MainWindow::on_pushButton_87_clicked()
{
    char  port[1024];
    wb_uint16_t leng=sizeof(port);
    ui->comboBox_14->clear();
    wbGetAvaliableLinChns(port,leng);
    QStringList ports=QString(port).split(",");
    ui->comboBox_14->addItems(ports);
}


void MainWindow::on_pushButton_86_clicked()
{
    if(!linMasterChn.isEmpty())
    {
        QMessageBox::information(this,"error","已经打开了一个master通道，请先关闭！");
        return;
    }
    if(ui->comboBox_17->findText(ui->comboBox_14->currentText())!=-1)
    {
        QMessageBox::information(this,"error","该通道已经作为slave打开！");
        return;
    }
   int ret= wbOpenLinChn(ui->comboBox_14->currentText().toLatin1().data(),10000);
   if(ret==SUCCESS)
   {
       linMasterChn=ui->comboBox_14->currentText();
       wbEnableRecvByLinChn(linMasterChn.toLatin1().data(),1);
       qDebug()<<"open ok";
   }
}


void MainWindow::on_pushButton_90_clicked()
{
    if(linMasterChn.isEmpty())
        return;
    int ret=wbCloseLinChn(linMasterChn.toLatin1().data());
    if(ret==SUCCESS)
        linMasterChn.clear();
}


void MainWindow::on_pushButton_89_clicked()
{
    wbSetLinVersion(ui->comboBox_14->currentText().toLatin1().data(),ui->comboBox_15->currentIndex());
}


void MainWindow::on_pushButton_88_clicked()
{
    wbSetLinBaudrate(ui->comboBox_14->currentText().toLatin1().data(),ui->spinBox_20->value());
}


void MainWindow::on_pushButton_91_clicked()
{
    masterMsgList.append(qMakePair(ui->spinBox_17->value(),QByteArray::fromHex(ui->lineEdit_25->text().toLatin1())));
    QStringList list;
    for(int i=0;i<masterMsgList.size();i++)
        list<<QString("id:0x%1,   data:%2").
                arg(QString::number(masterMsgList[i].first,16),QString(masterMsgList[i].second.toHex(' ')));
    masterDataModel.setStringList(list);
}


void MainWindow::on_pushButton_93_clicked()
{
    if(linTestRunning)
        return;

    auto thread=QThread::create([&](){
        linTestRunning=true;
        int i=0;
        while(true)
            {

            if(!linTestRunning)
                {
                emit stopTestLin();
                 break;
            }
            if(masterMsgList.isEmpty())
                continue;
            int ret;
            if(masterMsgList[i].second.isEmpty())
            {
                ret=wbLinMasterSendHead(linMasterChn.toLatin1().data(),masterMsgList[i].first);
            }
            else
                {
               ret= wbLinMasterSendHeadWithData(linMasterChn.toLatin1().data(),masterMsgList[i].first,
                                      (wb_uint8_t*)masterMsgList[i].second.data(),masterMsgList[i].second.size(),true);
            }
            if(ret==SUCCESS)
                allSendLinNum++;

            if(++i>=masterMsgList.size())
                i=0;
            QThread::msleep(ui->spinBox_21->value());
        }

    });
    connect(this,&MainWindow::stopTestLin,thread,&QThread::quit);
    thread->start();
}


void MainWindow::on_pushButton_95_clicked()
{
    linTestRunning=false;
}


void MainWindow::on_pushButton_94_clicked()
{
    if(linMasterRecving)
        return;
    auto thread=QThread::create([&](){
        linMasterRecving=true;
        auto chn=ui->comboBox_14->currentText();
        while(true){
            if(!linMasterRecving)
            {
                emit stopTestRecvLin();
                break;
            }

            uchar flag;
            uchar id;
            uchar data[16];
            uchar len=sizeof(data);
            uchar checksum=0;
            TIMESTAMP time;
            unsigned short errcode;

            int ret= wbRecvLinMsg(chn.toLatin1().data(),&flag,&id,data,&len,&checksum,&time.alltime,&errcode,1);
            if(ret==SUCCESS)
            {
                PDataPoter ddd(new std::vector<PData>);
                PData recdata(new MessageStruct);
                recdata->time=QDateTime::fromSecsSinceEpoch(time.stamp.time_t).toString("yyyy-MM-dd hh:mm:ss");
                recdata->time.append(".").append(QString::number(time.stamp.millisecond));
                recdata->time.append(".").append(QString::number(time.stamp.microsecond));
                recdata->id.append(QString::number(id,16));
                recdata->channel=QString(chn);
                recdata->showRed=(errcode&0x00ff)!=0;
                recdata->errorcode=QString(QByteArray::fromRawData((char*)&(errcode),2).toHex(' '));
                recdata->data=QString(QByteArray((char*)data,len).toHex(' '));

                ddd->emplace_back(recdata);
                QMetaObject::invokeMethod(linTestModel,"appendData",Q_ARG(PDataPoter,ddd));

                if((errcode&0xff)==0)
                {
                    masterAllRecvLinOkNum++;
                }
                else
                    masterAllRecvLinErroNum++;
                continue;

            }
            else
            {
                // qDebug()<<"recv lin master err:"<<ret;
            }
            QThread::msleep(ui->spinBox_21->value());

        }
    }
       );
    connect(this,&MainWindow::stopTestRecvLin,thread,&QThread::quit);
    thread->start();
}


void MainWindow::on_pushButton_92_clicked()
{
    allSendLinNum=0;
    masterAllRecvLinOkNum=0;
    masterAllRecvLinErroNum=0;
}


void MainWindow::on_pushButton_98_clicked()
{
    if(ui->comboBox_16->currentText().isEmpty())
        return;
    if(linMasterChn==ui->comboBox_16->currentText())
    {
        QMessageBox::information(this,"error","该通道已经作为master打开！");
        return;
    }
    if(ui->comboBox_17->findText(ui->comboBox_16->currentText())!=-1)
        return;
    if(wbOpenLinChn(ui->comboBox_16->currentText().toLatin1().data(),1000)==SUCCESS)
    {
        ui->comboBox_17->addItem(ui->comboBox_16->currentText());
        if(!linslaveHandle)
            wbCreateLinRecvHandle(&linslaveHandle,1000);
        wbBindChnToLinHandle(linslaveHandle,ui->comboBox_16->currentText().toLatin1().data());
    }
}


void MainWindow::on_pushButton_105_clicked()
{
    if(ui->comboBox_17->currentText().isEmpty())
        return;
    wbSetLinVersion(ui->comboBox_17->currentText().toLatin1().data(),ui->comboBox_15->currentIndex());
}


void MainWindow::on_pushButton_104_clicked()
{
    if(ui->comboBox_17->currentText().isEmpty())
        return;
    wbSetLinBaudrate(ui->comboBox_17->currentText().toLatin1().data(),ui->spinBox_23->value());
}


void MainWindow::on_listView_2_customContextMenuRequested(const QPoint &pos)
{
    auto index=ui->listView_2->currentIndex();
    if(!index.isValid())
        return;
    auto m_contexMenu=new QMenu(this);
    connect(m_contexMenu,&QMenu::aboutToHide,m_contexMenu,&QMenu::deleteLater);
    auto act=m_contexMenu->addAction("remove");
    connect(act,&QAction::triggered,this,[=]{
        auto dt=slaveMsgList.takeAt(index.row());
        slaveDataMap.remove(dt);
        wbClearLinSlaveData(dt.first.toLatin1().data(),dt.second);
        QStringList list;
        for(auto &key:slaveMsgList)
        {
            list<< QString("channel:%1    ,id:0x%2    ,data:%3").
                    arg(key.first,
                        QString::number(key.second,16),slaveDataMap[key].toHex(' '));
        }
        slaveDataModel.setStringList(list);
    });
    m_contexMenu->exec(ui->listView_2->mapToGlobal(pos));
}


void MainWindow::on_pushButton_100_clicked()
{
    if(ui->comboBox_17->currentText().isEmpty()||ui->lineEdit_26->text().isEmpty())
        return;
    auto key=qMakePair(ui->comboBox_17->currentText(),ui->spinBox_22->value());
    if(slaveDataMap.contains(key))
    {
        QMessageBox::warning(this,"error","已经配置该ID消息");
        return;
    }
    QByteArray data=QByteArray::fromHex(ui->lineEdit_26->text().toLatin1());
    int ret=wbSetLinSlaveData(ui->comboBox_17->currentText().toLatin1().data(),
                          ui->spinBox_22->value(),
                                (uchar*)data.data(),data.length(),1);
    if(ret==SUCCESS)
    {
    int ret=wbEnableLinSlaveData(ui->comboBox_17->currentText().toLatin1().data(),ui->spinBox_22->value(),true);
    qDebug()<<"ret:"<<ret;
    slaveDataMap[key]=data;
    slaveMsgList<<key;

    QStringList list;
    for(auto &key:slaveMsgList)
    {
        list<< QString("channel:%1    ,id:0x%2    ,data:%3").
                                  arg(key.first,
                                    QString::number(key.second,16),slaveDataMap[key].toHex(' '));
    }
    slaveDataModel.setStringList(list);
    }
    else
    {
        QMessageBox::warning(this,"error",QString("添加数据失败,errcode:%1").arg(ret));
    }
    ui->listView_2->viewport()->update();
}


void MainWindow::on_pushButton_101_clicked()
{
    if(!linslaveHandle)
        return;
    if(linSlaveRecving)
        return;
    auto thread=QThread::create([&](){
        linSlaveRecving=true;
        while(true){
            if(!linSlaveRecving)
            {
                emit stopTestRecvLinSlave();
                break;
            }

            uchar flag;
            uchar id;
            uchar data[16];
            uchar len=sizeof(data);
            uchar checksum=0;
            TIMESTAMP time;
            unsigned short errcode;
            char portname[20];
            int ret= wbRecvMsgByLinHandle(linslaveHandle,&flag,&id,data,&len,&checksum,&time.alltime,&errcode,1,portname);
            if(ret==SUCCESS)
            {
                PData recdata(new MessageStruct);
                recdata->time=QDateTime::fromSecsSinceEpoch(time.stamp.time_t).toString("yyyy-MM-dd hh:mm:ss");
                recdata->time.append(".").append(QString::number(time.stamp.millisecond));
                recdata->time.append(".").append(QString::number(time.stamp.microsecond));
                recdata->id.append(QString::number(id,16));
                recdata->channel=QString(portname);
                recdata->errorcode=QString(QByteArray::fromRawData((char*)&(errcode),2).toHex(' '));
                recdata->data=QString(QByteArray((char*)data,len).toHex(' '));
                recdata->showRed=(errcode&0x00ff)!=0;
                PDataPoter ddd(new std::vector<PData>);
                ddd->emplace_back(recdata);
                QMetaObject::invokeMethod(linSlaveTestModel,"appendData",Q_ARG(PDataPoter,ddd));

                if((errcode&0xff)==0)
                {
                    slaveAllRecvLinOkNum++;
                }
                else
                    slaveAllRecvLinErroNum++;
                continue;

            }
            else
            {
                // qDebug()<<"recv lin slave err:"<<ret;
            }
            QThread::msleep(ui->spinBox_21->value());

        };
    }
                                  );
    connect(this,&MainWindow::stopTestRecvLinSlave,thread,&QThread::quit);
    thread->start();
}


void MainWindow::on_pushButton_102_clicked()
{
    linSlaveRecving=false;
}


void MainWindow::on_pushButton_103_clicked()
{
    slaveAllRecvLinOkNum=0;
    slaveAllRecvLinErroNum=0;
}


void MainWindow::on_pushButton_96_clicked()
{
    linMasterRecving=false;
}


void MainWindow::on_pushButton_97_clicked()
{
    char  port[1024];
    wb_uint16_t leng=sizeof(port);
    ui->comboBox_16->clear();
    wbGetAvaliableLinChns(port,leng);
    QStringList ports=QString(port).split(",");
    ui->comboBox_16->addItems(ports);
}


void MainWindow::on_pushButton_99_clicked()
{
    if(ui->comboBox_17->currentText().isEmpty())
        return;
    wbCloseLinChn(ui->comboBox_17->currentText().toLatin1().data());
    wbUnbindChnFromHandle(linslaveHandle,ui->comboBox_17->currentText().toLatin1().data());
    ui->comboBox_17->removeItem(ui->comboBox_17->currentIndex());
}


void MainWindow::on_pushButton_106_clicked()
{
    int ret;
    if(ui->checkBox_7->isChecked())
    {
        ret=wbSetUserTimeToDevice(ui->comboBox_4->currentText().toLatin1().data(),ui->lineEdit_28->text().toLatin1().data());
    }
    else
    {
       ret= wbSetLocalTimeToDevice(ui->comboBox_4->currentText().toLatin1().data());
    }

    qDebug()<<"ret:"<<ret;
}


void MainWindow::on_pushButton_107_clicked()
{
    if(ui->lineEdit_27->text().isEmpty())
        return ;

    QString cmd("af80a65742");

    QByteArray arr=QByteArray::fromHex(cmd.toLatin1());

    QString name=ui->lineEdit_27->text();
    arr.append(name.toLatin1());
    wbSendRawDataToDev(DEVNAME,(uchar*)arr.data(),arr.size());

}

#define FRCHANEL ui->comboBox_19->currentText().toLatin1().data()
void MainWindow::on_pushButton_108_clicked()
{
    char chnls[1024];
    int ret=wbGetAvaliableFrChns(chnls,1024);

    QString chn(chnls);
    ui->comboBox_19->clear();
    ui->comboBox_19->addItems(chn.split(","));
}


void MainWindow::on_pushButton_109_clicked()
{
    int ret=wbOpenFrChn(FRCHANEL,5000);
    qDebug()<<"ret:"<<ret;
}


void MainWindow::on_pushButton_110_clicked()
{
    QString name=QFileDialog::getOpenFileName(this);
    int ret=wbLoadFibexFile(FRCHANEL,name.toLatin1().data());
    ui->label_57->setText(QString::number(ret));
}


void MainWindow::on_pushButton_111_clicked()
{
    char ecus[1024];
    int ret=wbGetFibexEcuList(FRCHANEL,ecus,1024);
    ui->label_57->setText(QString::number(ret));
    ui->comboBox_20->clear();
    ui->comboBox_20->addItems(QString(ecus).split(","));
}


void MainWindow::on_pushButton_112_clicked()
{
    int ret=wbSetFrProtocolPara(FRCHANEL,ui->comboBox_20->currentText().toLatin1().data(),ui->checkBox_6->isChecked());
    qDebug()<<"ret:"<<ret;
}


void MainWindow::on_pushButton_113_clicked()
{
    char frames[1024][120];
    int number=1024;
    int ret=wbGetAllFrFrameNames(FRCHANEL,frames,&number);
    if(ret==SUCCESS){
        ui->comboBox_21->clear();
        for(int i=0;i<number;i++)
        {
            ui->comboBox_21->addItem(QString(frames[i]));
        }
    }
}


void MainWindow::on_pushButton_114_clicked()
{
    int ret=wbStartSendFrFrame(FRCHANEL,ui->comboBox_21->currentText().toLatin1().data(),0);
    qDebug()<<"ret:"<<ret;
    if(ret==SUCCESS)
    {
        if(ui->comboBox_22->findText(ui->comboBox_21->currentText())==-1)
            ui->comboBox_22->addItem(ui->comboBox_21->currentText());
    }
}


void MainWindow::on_pushButton_115_clicked()
{
    int ret=wbStopSendFrFrame(FRCHANEL,ui->comboBox_22->currentText().toLatin1().data());
    if(ret==SUCCESS)
        ui->comboBox_22->removeItem(ui->comboBox_22->currentIndex());
}


void MainWindow::on_pushButton_116_clicked()
{
    wbEnableRecvByFrChn(FRCHANEL,true);
}

void MainWindow::recvFrMsg()
{
    RxDataMessage msg[100];
    while(readfr) {
         wb_uint32_t num=100;
        int ret=wbRecvMsg(FRCHANEL,msg,&num,100);
        if(ret==SUCCESS)
        {
            for(int i=0;i<num;i++)
            {
                qDebug()<<"frame name:"<<QString(msg[i].frameName);
                qDebug()<<"slotid:"<<msg[i].m_Id.flexrayId.slotId<<msg[i].m_Id.flexrayId.offset<<msg[i].m_Id.flexrayId.repetition;
            }
        }
        else
            qDebug()<<"read err:"<<ret;
    }
}

void MainWindow::on_pushButton_117_clicked()
{
    readfr=true;
    auto t=QThread::create(&MainWindow::recvFrMsg,this);
    t->start();
}


void MainWindow::on_pushButton_118_clicked()
{
    readfr=false;
}


void MainWindow::on_pushButton_119_clicked()
{
    SamplePoint sp[24];
    wb_uint16_t sz=24;
    wb_uint64_t rate=ui->comboBox_23->currentText().toInt();
    int ret=wbGetCanSamplePointList(ui->comboBox_2->currentText().toLatin1().data()
                                      ,rate,sp,&sz,true);
    qDebug()<<"ret:"<<ret;

    if(ret==SUCCESS)
    for(int i=0;i<sz;i++)
    {
        qDebug()<<QString("sample%1:").arg(i)<<sp[i].baudrate<<sp[i].sample
                 <<sp[i].pro_seg<<sp[i].phase_seg1<<sp[i].phase_seg2<<sp[i].preDivider<<sp[i].rJumpwidth;
    }
}


void MainWindow::on_pushButton_120_clicked()
{
    SamplePoint sample{
        5000000,85.0,7,7,2,1,1
    };
    int ret=wbSetCanSamplePoint(ui->comboBox_2->currentText().toLatin1().data(),
                                  &sample,0,true);
    qDebug()<<"ret:"<<ret;
}


void MainWindow::on_pushButton_121_clicked()
{
    SamplePoint smaple;
    wb_uint8_t option;
   int ret=wbGetCanSamplePoint(ui->comboBox_2->currentText().toLatin1().data(),
                                  &option,&smaple,true);
    qDebug()<<"ret:"<<ret<<smaple.baudrate<<smaple.sample<<smaple.pro_seg
            << smaple.phase_seg1<< smaple.phase_seg2;
}


void MainWindow::on_pushButton_122_clicked()
{
    int ret=wbSetCanBaudrate(ui->comboBox_2->currentText().toLatin1().data(),
                               ui->comboBox_23->currentText().toInt());

    qDebug()<<"ret:"<<ret;
}


void MainWindow::on_pushButton_123_clicked()
{
    int ret=wbSendFrFrameOnce(ui->comboBox_19->currentText().toLatin1().data(),ui->comboBox_21->currentText().toLatin1().data(),0);
    qDebug()<<"ret:"<<ret;
}


void MainWindow::on_pushButton_125_clicked()
{
    QByteArray arr;
    for(int i=0;i<8;i++)
        arr.append(i);

    int k=0;
    int txid=0x100;

    while(k<500){
       int ret= wbSendCanDataMsg(ui->comboBox_2->currentText().toLatin1().data(),txid,(wb_uint8_t*)arr.data(),arr.size(),0);
        qDebug()<<"send ret:"<<ret;

        wb_uint8_t flag;
       wb_uint32_t id;
       wb_uint8_t data[256];
       wb_uint8_t len=255;
        wb_uint64_t time;
       wb_uint16_t err;

       ret=wbRecvCanMsg(ui->comboBox_2->currentText().toLatin1().data(),&flag,&id,data,&len,&time,&err,500);
       txid++;
       k++;
       arr[0]=arr.at(0)+1;
       qDebug()<<"recv ret:"<<ret<<"id"<<id<<"data[0]"<<(int)data[0];
    }

}

struct Testsz
{
    int a;
    char c1;
    char c2[5];

};

void MainWindow::on_pushButton_126_clicked()
{
    qDebug()<<"rx data size:"<<sizeof(RxDataMessage);
    qDebug()<<"tx data size:"<<sizeof(TxDataMessage);
    qDebug()<<"errorcode size:"<<sizeof(tagErrCode);
    qDebug()<<"time stamp size:"<<sizeof(TIMESTAMP);
    qDebug()<<"msgid size:"<<sizeof(MessageID);
    qDebug()<<"option size:"<<sizeof(OPTION);
    qDebug()<<"protocol size:"<<sizeof(PROTOCOL);

    qDebug()<<"tsssss:"<<sizeof(Testsz);

    qDebug()<<"message filter:"<<sizeof(wbMessageFilter);
}


void MainWindow::on_pushButton_127_clicked()
{
    ChannelInfo info[1];
    wb_uint16_t sz=1;
    int ret=wbGetChnsByDev(DEVNAME,info,&sz);
    qDebug()<<"ret:"<<ret;
    for(int i=0;i<sz;i++)
    {
        qDebug()<<QString(info[i].name)<<info[i].protocol;
    }
}

void MainWindow::on_pushButton_128_clicked()
{
    for(int i=0;i<10;i++)
    {
        TxDataMessage msg;
        msg.m_Id.linId.linId=i;
        QByteArray arr(8,i);
        msg.data=(wb_uint8_t*)arr.data();
        msg.dataLen=arr.size();
        msg.option.LinOption.needAddChecksum=1;
        wbSetCycleMsgInHw(LINMASTERCHN,i,140,20*i,&msg);
    }
}


void MainWindow::on_pushButton_129_clicked()
{
    for(int i=0;i<10;i++)
    {
        wbEnableCycleMsgInHw(LINMASTERCHN,true,i);
    }
}


void MainWindow::on_pushButton_130_clicked()
{
    for(int i=0;i<10;i++)
    {
        wbEnableCycleMsgInHw(LINMASTERCHN,false,i);
    }
}


void MainWindow::on_pushButton_131_clicked()
{
    QByteArray data=QByteArray::fromHex(ui->lineEdit_5->text().toLatin1());
    QByteArray resp(1024,0);
    uint32_t len=resp.size();
    int ret= wbSendCommandWaitResponse(DEVNAME,(uchar*)data.data(),data.size(),(wb_uint8_t*)resp.data(),&len,500);
    resp.resize(len);
    qDebug()<<"ret:"<<ret<<resp.toHex(' ');
}


void MainWindow::on_pushButton_132_clicked()
{
    QString path=QFileDialog::getOpenFileName(this,"Select Ldf","","LDF Files (*.LDF *.ldf)");
    if(path.isEmpty())
        return;
    qDebug()<<"load ret:"<<wbLoadLdfFile(LINMASTERCHN,path.toLatin1().data());
    char frames[100][120];
    int sz=100;
    memset(frames,0,sizeof(frames));

    int ret=wbGetAllLinFrameNames(LINMASTERCHN,frames,&sz);
    qDebug()<<"get frame ret:"<<ret;
    if(ret==SUCCESS)
    {
        for(int i=0;i<sz;i++){
            ui->comboBox_24->addItem(QString(frames[i]));
        }
    }

}

void MainWindow::updateSignalList(const QString &name)
{
   ui->comboBox_25->clear();
   char sigs[100][120];
   int sz=100;
   int ret=wbGetLinSignalsInFrame(LINMASTERCHN,name.toLatin1().data(),sigs,&sz);
   qDebug()<<"get signal ret:"<<ret;
   if(ret==SUCCESS){
       for(int i=0;i<sz;i++){
           ui->comboBox_25->addItem(QString(sigs[i]));
       }
   }
}


void MainWindow::on_comboBox_24_currentTextChanged(const QString &arg1)
{
    updateSignalList(arg1);
}


void MainWindow::on_pushButton_133_clicked()
{
    double value=0;
    int ret=wbGetLinSignalPhyValue(LINMASTERCHN,ui->comboBox_24->currentText().toLatin1().data()
                                     ,ui->comboBox_25->currentText().toLatin1().data(),&value);
    qDebug()<<"get value ret:"<<ret;
    if(ret==SUCCESS)
        ui->doubleSpinBox->setValue(value);
}


void MainWindow::on_pushButton_134_clicked()
{
    QString path=QFileDialog::getOpenFileName(this,"Open DBC","","DBC File (*.dbc *.DBC)");
    if(path.isEmpty())
        return;
    QByteArray chnNmae=ui->comboBox_2->currentText().toLatin1();
    int ret=wbLoadDbcFile(chnNmae.data(),path.toLatin1().data());
    qDebug()<<"ret:"<<ret;
    ui->loaddbcret->setText(QString::number(ret));

    char arr[1024][120];
    int num=1024;
    wbGetAllCanFrameNames(chnNmae.data(),arr,&num);
    ui->comboBox_28->blockSignals(true);
    ui->comboBox_28->clear();
    for(auto i=0;i<num;i++)
    {
        ui->comboBox_28->addItem(QString(arr[i]));
    }
    ui->comboBox_28->blockSignals(false);
    num=1024;
    wbGetCanSignalsInFrame(chnNmae.data(),ui->comboBox_28->currentText().toLatin1().data(),
                           arr,&num);
    ui->comboBox_29->clear();
    for(auto i=0;i<num;i++)
    {
        ui->comboBox_29->addItem(QString(arr[i]));
    }
}


void MainWindow::on_pushButton_135_clicked()
{
    wbChangeLinSignalPhyValue(LINMASTERCHN,ui->comboBox_24->currentText().toLatin1().data()
                              ,ui->comboBox_25->currentText().toLatin1().data(),ui->doubleSpinBox->value());
    qDebug()<<"sned ret:"<< wbLinMasterSendFrame(LINMASTERCHN,ui->comboBox_24->currentText().toLatin1().data()
                         ,1,0);
}


void MainWindow::on_pushButton_136_clicked()
{
    RxDataMessage msg;
    wb_uint32_t num=1;
    wbRecvMsg(LINMASTERCHN,&msg,&num,1000);
    double value;
    wbGetLinSignalPhyValueFromRaw(LINMASTERCHN,ui->comboBox_24->currentText().toLatin1().data()
                                  ,ui->comboBox_25->currentText().toLatin1().data(),(const char*)msg.data,msg.dataLeng,&value);
    qDebug()<<"value:"<<value;

    uint64_t raw=ui->doubleSpinBox_2->value();
    qDebug()<<"ret:"<<wbSetLinSignalRawValueToFrameRaw(LINMASTERCHN,msg.data,msg.dataLeng,ui->comboBox_24->currentText().toLatin1().data(),ui->comboBox_25->currentText().toLatin1().data(),
                                     raw);

    wbLinMasterSendHeadWithData(LINMASTERCHN,msg.m_Id.linId.linId,msg.data,msg.dataLeng-1,1);

}


void MainWindow::on_pushButton_137_clicked()
{
    wbChangeLinSignalPhyValue(LINMASTERCHN,ui->comboBox_24->currentText().toLatin1().data()
                              ,ui->comboBox_25->currentText().toLatin1().data(),ui->doubleSpinBox->value());
    qDebug()<<"sned ret:"<< wbLinSlaveSetFrame(LINMASTERCHN,ui->comboBox_24->currentText().toLatin1().data()
                                                    ,1,0);
}

QByteArray test(8,0);
void MainWindow::on_pushButton_138_clicked()
{
    encodeDataByRaw((wb_uint8_t*)test.data(),ui->spinBox_24->value(),ui->spinBox_25->value(),false,ui->spinBox_26->value());
    qDebug()<<"test:"<<test.toHex(' ');
}




void MainWindow::on_pushButton_139_clicked()
{
    double v;
    wbGetLinSignalPhyValueFromRaw(LINMASTERCHN,ui->comboBox_24->currentText().toLatin1().data()
                           ,ui->comboBox_25->currentText().toLatin1().data(),test.data(),test.size(),&v);
    qDebug()<<"value:"<<v;
}


void MainWindow::on_pushButton_140_clicked()
{
    QByteArray arr(8,0);
    wbSetLinSignalRawValueToFrameRaw(LINMASTERCHN,(wb_uint8_t*)arr.data(),arr.size(),ui->comboBox_24->currentText().toLatin1().data()
                                     ,ui->comboBox_25->currentText().toLatin1().data(),ui->spinBox_26->value());
    qDebug()<<"ssssss:"<<arr.toHex(' ');

}


void MainWindow::on_pushButton_141_clicked()
{
    int index = ui->comboBox_26->currentIndex();
    IpString ip, mask;
    int ret = wbGetTargetEcuIpv4(ui->comboBox_27->currentText().toLatin1().data(), index, &ip, &mask);
    qDebug() << __LINE__ << ret;
    QString ipStr = QString(ip.ip);
    QString maskStr = QString(mask.ip);
    ui->textEdit->setText("ip: " + ipStr + "       " + "mask: " + maskStr);
}

void MainWindow::on_pushButton_147_clicked()
{
    ui->comboBox_27->clear();
    char ch[4096];
    int ret = wbGetAvaliableEthChns(ch, 4096);
    if(ret==SUCCESS)
    {
        QStringList list = QString(ch).split(",");
        for(auto eth : list)
        {
            ui->comboBox_27->addItem(eth);
        }
    }

}

void MainWindow::on_pushButton_148_clicked()
{
    wbOpenEthChannel(ui->comboBox_27->currentText().toLatin1().data(), 1000);
}

void MainWindow::on_pushButton_142_clicked()
{
    int index = ui->comboBox_26->currentIndex();
    IpString ip;
    int ret = wbGetEthChnLanIpv4(ui->comboBox_27->currentText().toLatin1().data(), index, &ip);
    qDebug() << __LINE__ << ret;
    QString ipStr = QString(ip.ip);
    ui->textEdit->setText("ip: " + ipStr);
}

void MainWindow::on_pushButton_143_clicked()
{
    int index = ui->comboBox_26->currentIndex();
    IpString ip;
    int ret = wbGetSpecifyDeviceIpV4(ui->comboBox_27->currentText().toLatin1().data(), index, &ip);
    qDebug() << __LINE__ << ret;
    QString ipStr = QString(ip.ip);
    ui->textEdit->setText("ip: " + ipStr);
}

void MainWindow::on_pushButton_144_clicked()
{
    int index = ui->comboBox_26->currentIndex();
    IpString ip;
    wb_int8_t mask;
    int ret = wbGetTargetEcuIpv6(ui->comboBox_27->currentText().toLatin1().data(), index, &ip, &mask);
    qDebug() << __LINE__ << ret;
    QString ipStr = QString(ip.ip);
    QString maskStr = QString::number((int)mask, 10);
    ui->textEdit->setText("ip: " + ipStr + "       " + "mask: " + maskStr);
}

void MainWindow::on_pushButton_145_clicked()
{
    int index = ui->comboBox_26->currentIndex();
    IpString ip;
    int ret = wbGetEthChnLanIpv6(ui->comboBox_27->currentText().toLatin1().data(), index, &ip);
    qDebug() << __LINE__ << ret;
    QString ipStr = QString(ip.ip);
    ui->textEdit->setText("ip: " + ipStr);
}



void MainWindow::on_pushButton_146_clicked()
{
    int index = ui->comboBox_26->currentIndex();
    IpString ip;
    int ret = wbGetSpecifyDeviceIpV6(ui->comboBox_27->currentText().toLatin1().data(), index, &ip);
    qDebug() << __LINE__ << ret;
    QString ipStr = QString(ip.ip);
    ui->textEdit->setText("ip: " + ipStr);
}

void MainWindow::on_pushButton_154_clicked()
{
    int index = ui->comboBox_26->currentIndex();
    QString IpStr = ui->lineEdit_29->text();
    QString maskStr = ui->lineEdit_30->text();
    int ret = wbSetTargetEcuIpv4(ui->comboBox_27->currentText().toLatin1().data(), index, IpStr.toLatin1().data(), maskStr.toLatin1().data());
    qDebug() << __LINE__ << ret;
}

void MainWindow::on_pushButton_149_clicked()
{
    int index = ui->comboBox_26->currentIndex();
    QString IpStr = ui->lineEdit_31->text();
    int ret = wbSetEthChnLanIpv4(ui->comboBox_27->currentText().toLatin1().data(), index, IpStr.toLatin1().data());
    qDebug() << __LINE__ << ret;
}

void MainWindow::on_pushButton_150_clicked()
{
    int index = ui->comboBox_26->currentIndex();
    QString IpStr = ui->lineEdit_32->text();
    int ret = wbSetSpecifyDeviceIpV4(ui->comboBox_27->currentText().toLatin1().data(), index, IpStr.toLatin1().data());
    qDebug() << __LINE__ << ret;
}

void MainWindow::on_pushButton_151_clicked()
{
    int index = ui->comboBox_26->currentIndex();
    QString IpStr = ui->lineEdit_33->text();
    QString maskStr = ui->lineEdit_34->text();
    int ret = wbSetTargetEcuIpv6(ui->comboBox_27->currentText().toLatin1().data(), index, IpStr.toLatin1().data(), maskStr.toInt());
    qDebug() << __LINE__ << ret;
}

void MainWindow::on_pushButton_152_clicked()
{
    int index = ui->comboBox_26->currentIndex();
    QString IpStr = ui->lineEdit_35->text();
    int ret = wbSetEthChnLanIpv6(ui->comboBox_27->currentText().toLatin1().data(), index, IpStr.toLatin1().data());
    qDebug() << __LINE__ << ret;
}

void MainWindow::on_pushButton_153_clicked()
{
    int index = ui->comboBox_26->currentIndex();
    QString IpStr = ui->lineEdit_36->text();
    int ret = wbSetSpecifyDeviceIpV6(ui->comboBox_27->currentText().toLatin1().data(), index, IpStr.toLatin1().data());
    qDebug() << __LINE__ << ret;
}

void MainWindow::on_pushButton_155_clicked()
{
    reading=true;
    readingThread3=QThread::create(&MainWindow::runread3,this);
    connect(readingThread3,&QThread::finished,this,[&](){
        readingThread3->deleteLater();
        readingThread3=nullptr;
    });
    readingThread3->start();
}


void MainWindow::on_pushButton_156_clicked()
{
    QString portName=ui->comboBox_2->currentText();
    CanE2EOption e2eOption;
    e2eOption.e2eType=E2E_CRC8;
    e2eOption.e2eOption.e2eCrc8Option.startValue=0xff;
    e2eOption.e2eOption.e2eCrc8Option.endXorValue=0xff;
    e2eOption.e2eOption.e2eCrc8Option.poly=0x1d;
    e2eOption.e2eSignalName="Checksum";
    e2eOption.calE2eSignalsKey=nullptr;
    wbAddCalcE2eOption(portName.toLatin1().data(),"C_IPB_APBSysSt",&e2eOption);
    // FNameList<<"C_IPB_APBSysSt";

    e2eOption.e2eType=E2E_XOR;
    e2eOption.e2eOption.e2eXorOption.startValue=0x00;
    e2eOption.e2eOption.e2eXorOption.endXorValue=0xff;
    e2eOption.e2eSignalName="Checksum";
    e2eOption.calE2eSignalsKey=nullptr;
    wbAddCalcE2eOption(portName.toLatin1().data(),"C_IPB_AccelOffset",&e2eOption);
    // FNameList<<"C_IPB_AccelOffset";

    e2eOption.e2eType=E2E_CRC16;
    e2eOption.e2eOption.e2eCrc16Option.startValue=0xffff;
    e2eOption.e2eOption.e2eCrc16Option.endXorValue=0x0000;
    e2eOption.e2eOption.e2eCrc16Option.poly=0x1021;
    e2eOption.e2eSignalName="Checksum";
    e2eOption.calE2eSignalsKey=nullptr;
    wbAddCalcE2eOption(portName.toLatin1().data(),"I_CDCU_LDCU_Ctrl",&e2eOption);
    // FNameList<<"I_CDCU_LDCU_Ctrl";

    e2eOption.e2eType=E2E_PROFILE;
    e2eOption.e2eOption.e2eProfileOption.crcType=PROFILE_CRC8;
    e2eOption.e2eOption.e2eProfileOption.dataIdPosittion=AtHead;
    e2eOption.e2eOption.e2eProfileOption.dataIdUsedType=DependOnRollCounterLow;
    e2eOption.e2eOption.e2eProfileOption.dataIdLow=0x01;
    e2eOption.e2eOption.e2eProfileOption.dataIdHigh=0x07;
    e2eOption.e2eOption.e2eProfileOption.ProfileCrcOption.profileCrc8_Option.startValue=0x00;
    e2eOption.e2eOption.e2eProfileOption.ProfileCrcOption.profileCrc8_Option.endXorValue=0x00;
    e2eOption.e2eOption.e2eProfileOption.ProfileCrcOption.profileCrc8_Option.poly=0x1d;

    e2eOption.e2eSignalName="Checksum";
    e2eOption.calE2eSignalsKey="E2E_Order";
    wbAddCalcE2eOption(portName.toLatin1().data(),"C_LDCU_FTorqInfo",&e2eOption);
    // FNameList<<"C_LDCU_FTorqInfo";

    e2eOption.e2eType=E2E_PROFILE;
    e2eOption.e2eOption.e2eProfileOption.crcType=PROFILE_CRC8;
    e2eOption.e2eOption.e2eProfileOption.dataIdPosittion=AtHead;
    e2eOption.e2eOption.e2eProfileOption.dataIdUsedType=DependOnRollCounterLow;
    e2eOption.e2eOption.e2eProfileOption.dataIdLow=0x11;
    e2eOption.e2eOption.e2eProfileOption.dataIdHigh=0x03;
    e2eOption.e2eOption.e2eProfileOption.ProfileCrcOption.profileCrc8_Option.startValue=0x00;
    e2eOption.e2eOption.e2eProfileOption.ProfileCrcOption.profileCrc8_Option.endXorValue=0x00;
    e2eOption.e2eOption.e2eProfileOption.ProfileCrcOption.profileCrc8_Option.poly=0x1d;

    e2eOption.e2eSignalName="Checksum";
    e2eOption.calE2eSignalsKey="E2E_Order";
    wbAddCalcE2eOption(portName.toLatin1().data(),"C_EPS_SASInfo_E2E",&e2eOption);
    // FNameList<<"C_EPS_SASInfo_E2E";

    e2eOption.e2eType=E2E_PROFILE;
    e2eOption.e2eOption.e2eProfileOption.crcType=PROFILE_CRC8;
    e2eOption.e2eOption.e2eProfileOption.dataIdPosittion=AtHead;
    e2eOption.e2eOption.e2eProfileOption.dataIdUsedType=DependOnRollCounterLow;
    e2eOption.e2eOption.e2eProfileOption.dataIdLow=0xB1;
    e2eOption.e2eOption.e2eProfileOption.dataIdHigh=0x01;
    e2eOption.e2eOption.e2eProfileOption.ProfileCrcOption.profileCrc8_Option.startValue=0x00;
    e2eOption.e2eOption.e2eProfileOption.ProfileCrcOption.profileCrc8_Option.endXorValue=0x00;
    e2eOption.e2eOption.e2eProfileOption.ProfileCrcOption.profileCrc8_Option.poly=0x1d;

    e2eOption.e2eSignalName="Checksum";
    e2eOption.calE2eSignalsKey="E2E_Order";
    wbAddCalcE2eOption(portName.toLatin1().data(),"C_EPS_MotorInfo",&e2eOption);
    FNameList<<"C_EPS_MotorInfo";

}


void MainWindow::on_pushButton_157_clicked()
{
    e2eSendTime.start(100);
}


void MainWindow::on_pushButton_158_clicked()
{
    QString file=QFileDialog::getOpenFileName(this,"Select xlsx","",QString("*.xlsx"));
    if(file.isEmpty())
        return;
    QXlsx::Document xlsx(file);
    for(int i=2;i<65535;i++)
    {
        QString frname= xlsx.read(i,1).toString();

        if(frname.isEmpty())
            break;
        qDebug()<<"frname:"<<frname;
    }

}


void MainWindow::on_pushButton_159_clicked()
{
    QString fileName=QFileDialog::getOpenFileName(this,"Select cs","",QString("*.csv"));
    if(fileName.isEmpty())
        return;
    QFile file(fileName);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
        return;
    QString portName=ui->comboBox_2->currentText();
    QTextStream stream(&file);
    while (!stream.atEnd())
    {
        QString line = stream.readLine();
        QStringList row = line.split(',', Qt::SkipEmptyParts);
        for(auto& str:row)
            str=str.trimmed();
        if(row.at(0)=="frameName")
            continue;
        if(row.isEmpty())
            break;
        QString cc=row.at(1)+"/"+row.at(2);
        QByteArray ccsignal=cc.toLatin1();
        CanE2EOption e2eOption;
        e2eOption.e2eSignalName=ccsignal.data();

        if(row.at(3)=="SUM")
        {
            e2eOption.e2eType=E2E_SUM;
            e2eOption.e2eOption.e2eSumOption.startValue=row.at(4).toInt();
            e2eOption.e2eOption.e2eSumOption.endXorValue=row.at(5).toInt();
        }
        if(row.at(3)=="XOR")
        {
            e2eOption.e2eType=E2E_XOR;
            e2eOption.e2eOption.e2eXorOption.startValue=row.at(4).toInt();
            e2eOption.e2eOption.e2eXorOption.endXorValue=row.at(5).toInt();
            e2eOption.e2eOption.e2eXorOption.high4bit_xor_low4bit=row.at(6).toInt();
        }
        if(row.at(3)=="CRC16")
        {
            e2eOption.e2eType=E2E_CRC16;
            e2eOption.e2eOption.e2eCrc16Option.startValue=row.at(4).toInt();
            e2eOption.e2eOption.e2eCrc16Option.endXorValue=row.at(5).toInt();
            e2eOption.e2eOption.e2eCrc16Option.poly=row.at(6).toInt(nullptr,16);
        }

        wbAddCalcE2eOption(portName.toLatin1().data(),row.at(0).toLatin1().data(),&e2eOption);
        FNameList<<row.at(0);
        qDebug()<<"add:"<<row.at(0);
    }

    file.close();

}


void MainWindow::on_pushButton_160_clicked()
{
    QString fileName=QFileDialog::getOpenFileName(this,"Select cs","",QString("*.csv"));
    if(fileName.isEmpty())
        return;
    QFile file(fileName);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
        return;
    QTextStream stream(&file);
    while (!stream.atEnd())
    {
        QString line = stream.readLine();
        QStringList row = line.split(',', Qt::SkipEmptyParts);
        auto nm=row.at(0).trimmed();
        if(nm=="frameName")
            continue;
        if(nm.isEmpty())
            break;
        FNameList<<nm;
    }

    file.close();
}


void MainWindow::on_pushButton_161_clicked()
{
    normalSendTime.start(100);
}

void MainWindow::on_pb_loadDbc_clicked()
{
    QString fileName=QFileDialog::getOpenFileName(this, tr("Open File"));
    qDebug()<<ui->comboBox_2->currentText();
    int ret = wbLoadDbcFile(ui->comboBox_2->currentText().toLatin1().data(), fileName.toLatin1().data());
    qDebug() << "wbLoadDbcFile" << ret;
}

void MainWindow::on_pushButton_162_clicked()
{
    QString frameName=ui->lineEdit_37->text();
    QString signalName=ui->lineEdit_38->text();
    int ret = wbChangeCanSignalRawValue(ui->comboBox_2->currentText().toLatin1().data(), frameName.toLatin1().data(), signalName.toLatin1().data(), ui->spinBox_28->value());
    qDebug() << "wbChangeCanSignalPhyValue" << ret;
    qDebug() << "ui->spinBox_28->value()" << ui->spinBox_28->value();
}

void MainWindow::on_pushButton_163_clicked()
{
    QString frameName=ui->lineEdit_37->text();
    int ret = wbSendCanFrame(ui->comboBox_2->currentText().toLatin1().data(), frameName.toLatin1().data(), 0);
    qDebug() << "wbSendCanFrame" << ret;
}

void MainWindow::on_comboBox_28_currentIndexChanged(int index)
{
    char arr[1024][120];
    int num=1024;
    QByteArray chnNmae=ui->comboBox_2->currentText().toLatin1();
    QByteArray fname=ui->comboBox_28->currentText().toLatin1();
    wbGetCanSignalsInFrame(chnNmae.data(),fname.data(),
                           arr,&num);
    ui->comboBox_29->clear();
    for(auto i=0;i<num;i++)
    {
        ui->comboBox_29->addItem(QString(arr[i]));
    }
}


void MainWindow::on_spinBox_28_valueChanged(int arg1)
{
    QByteArray chnNmae=ui->comboBox_2->currentText().toLatin1();
    QByteArray fname=ui->comboBox_28->currentText().toLatin1();
    QByteArray sname=ui->comboBox_29->currentText().toLatin1();
    int ret=wbChangeCanSignalRawValue(chnNmae.data(),fname.data(),sname.data(),arg1);
    qDebug()<<"change raw ret:"<<ret;
}


void MainWindow::on_spinBox_29_valueChanged(int arg1)
{
    QByteArray chnNmae=ui->comboBox_2->currentText().toLatin1();
    QByteArray fname=ui->comboBox_28->currentText().toLatin1();
    QByteArray sname=ui->comboBox_29->currentText().toLatin1();
    int ret=wbChangeCanSignalPhyValue(chnNmae.data(),fname.data(),sname.data(),arg1);
    qDebug()<<"change phy ret:"<<ret;
}



void MainWindow::on_pushButton_124_clicked()
{
    char sigs[1024][120];
    int number=1024;
    int ret=wbGetFrSignalsInFrame(FRCHANEL,ui->comboBox_21->currentText().toLatin1().data(),sigs,&number);
    qDebug()<<"get sigs ret:"<<ret;
    ui->comboBox_30->clear();
    for(auto i=0;i<number;i++){
        ui->comboBox_30->addItem(QString(sigs[i]));
    }
}


void MainWindow::on_pushButton_164_clicked()
{
    int ret=wbChangeFrSignalPhyValue(FRCHANEL,ui->comboBox_21->currentText().toLatin1().data(),ui->comboBox_30->currentText().toLatin1().data(),ui->doubleSpinBox_3->value());
    qDebug()<<"change FR signal ret:"<<ret;
}

