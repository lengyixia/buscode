#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "dydoip.h"
#include <QDebug>
#include <QDateTime>
#include <QThread>

QString ecuaddr("fd53:7cb8:383:2::4f");
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow),dataModel(new MyModel(this))
{
    ui->setupUi(this);
    ui->dataView->setModel(dataModel);

    ui->dataView->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);  //所有列都扩展自适应宽度，填充充满整个QTableView宽度
    ui->dataView->horizontalHeader()->setSectionResizeMode(0, QHeaderView::Fixed);//对第0列单独设置固定宽度
    ui->dataView->setColumnWidth(0, 100);
    ui->dataView->horizontalHeader()->setSectionResizeMode(1, QHeaderView::Fixed);//对第0列单独设置固定宽度
    ui->dataView->setColumnWidth(1, 50);//设置固定宽度

}

MainWindow::~MainWindow()
{
    delete ui;
}


void MainWindow::on_pushButton_clicked()
{
  doIpInit(true);
  doIpSetLogLevel(0);
}

void MainWindow::on_pushButton_2_clicked()
{
  setConnectECUDirectly(true,ui->lineEdit->text().toLatin1().data());
}

void MainWindow::on_pushButton_3_clicked()
{
  auto modle=qobject_cast<MyModel*>(ui->dataView->model());
  modle->clear();
  erroNum=0;
  ui->label_4->setText(QString::number(erroNum));
}

void MainWindow::on_pushButton_4_clicked()
{
    if(running)
        return;
    erroNum=0;
    ui->label_4->setText(QString::number(erroNum));
    running=true;
    auto t=QThread::create(&MainWindow::runTest,this);
    connect(t,&QThread::finished,t,&QThread::deleteLater);
    t->start();
}

void MainWindow::runTest()
{
    int num=ui->spinBox->value();
    int al=0;
    while(al++<num&&running)
    {
        QByteArray req;
        req.append(0x03);
        int ackType,ackCode;
        char resp[4096];
        int respLen=0;
        auto model=static_cast<MyModel*>(ui->dataView->model());
        auto txtime=QDateTime::currentDateTime().toString("hh:mm:ss.zzz");
        int ret=sendRequestWaitResponse(0x10,req.data(),req.size(),&ackType,&ackCode,resp,4096,&respLen);
        if(ret)
        {
            QString text;
            QMetaObject::invokeMethod(ui->label_4,"setText",Q_ARG(QString,QString::number(++erroNum)));
            switch (ret) {
            case ConnectFail:
                text="TCP Connect Fail!";
                break;
            case ResonseTimeout:
                text="Response Time Out!";
                break;
            case NeedMoreSpace:
                text="Need More Space!";
                break;
            case WriteDataFail:
                text="Tcp Write Data Fail!";
                break;
            case RoutingActiveFail:
                text="Routing Active Fail!";
                break;
            default:
                break;
            }
            QMetaObject::invokeMethod(model,"appendData",
                                      Q_ARG(const ModelData&,std::make_tuple(QDateTime::currentDateTime().toString("hh:mm:ss.zzz"),"Error",text)));

        }
        else
        {
            QByteArray disData;
            disData.append(0x10).append(req);
            QMetaObject::invokeMethod(model,"appendData",
                                      Q_ARG(const ModelData&,std::make_tuple(txtime,"Tx",
                                                                             QString(disData.toHex(' ')))));
            QMetaObject::invokeMethod(model,"appendData",
                                      Q_ARG(const ModelData&,std::make_tuple(QDateTime::currentDateTime().toString("hh:mm:ss.zzz"),"Rx",
                                                                             QString(QByteArray(resp,respLen).toHex(' ')))));
        }

        for(int i=0;i<20;++i)
        {
            req.clear();
            req.append(0x10).append((char)0x00);
            auto txtime=QDateTime::currentDateTime().toString("hh:mm:ss.zzz");
            ret=sendRequestWaitResponse(0x22,req.data(),req.size(),&ackType,&ackCode,resp,4096,&respLen);
            if(ret)
            {
                QMetaObject::invokeMethod(ui->label_4,"setText",Q_ARG(QString,QString::number(++erroNum)));
                QString text;
                switch (ret) {
                case ConnectFail:
                    text="TCP Connect Fail!";
                    break;
                case ResonseTimeout:
                    text="Response Time Out!";
                    break;
                case NeedMoreSpace:
                    text="Need More Space!";
                    break;
                case WriteDataFail:
                    text="Tcp Write Data Fail!";
                    break;
                case RoutingActiveFail:
                    text="Routing Active Fail!";
                    break;
                default:
                    break;
                }
                QMetaObject::invokeMethod(model,"appendData",
                                          Q_ARG(const ModelData&,std::make_tuple(QDateTime::currentDateTime().toString("hh:mm:ss.zzz"),"Error",text)));
            }
            else
            {
                QByteArray disData;
                disData.append(0x22).append(req);
                QMetaObject::invokeMethod(model,"appendData",
                                          Q_ARG(const ModelData&,std::make_tuple(txtime,"Tx",
                                                                                 QString(disData.toHex(' ')))));
                QMetaObject::invokeMethod(model,"appendData",
                                          Q_ARG(const ModelData&,std::make_tuple(QDateTime::currentDateTime().toString("hh:mm:ss.zzz"),"Rx",
                                                                                 QString(QByteArray(resp,respLen).toHex(' ')))));
            }
        }
        if(al<num)
            QThread::msleep(10*1000);
    }
    running=false;
}

void MainWindow::on_pushButton_5_clicked()
{
    running=false;
}
