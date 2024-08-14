#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "dydoip.h"
#include <QDebug>
#include <QDateTime>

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
}

void MainWindow::on_pushButton_2_clicked()
{
  setConnectECUDirectly(true,ui->lineEdit->text().toLatin1().data());
}

void MainWindow::on_pushButton_3_clicked()
{
    setDoipAddress(0x0e80,0x104f);
}

void MainWindow::on_pushButton_4_clicked()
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
       model->appendData(std::make_tuple(QDateTime::currentDateTime().toString("hh:mm:ss.zzz"),"Error",text));

   }
   else
   {
       QByteArray disData;
       disData.append(0x10).append(req);
       model->appendData(std::make_tuple(txtime,"Tx",
                         QString(disData.toHex(' '))));
       model->appendData(std::make_tuple(QDateTime::currentDateTime().toString("hh:mm:ss.zzz"),"Rx",
                         QString(QByteArray(resp,respLen).toHex(' '))));
   }

   for(int i=0;i<ui->spinBox->value();++i)
   {
   req.clear();
   req.append(0x10).append((char)0x00);
   auto txtime=QDateTime::currentDateTime().toString("hh:mm:ss.zzz");
   ret=sendRequestWaitResponse(0x22,req.data(),req.size(),&ackType,&ackCode,resp,4096,&respLen);
   if(ret)
   {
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
       model->appendData(std::make_tuple(QDateTime::currentDateTime().toString("hh:mm:ss.zzz"),"Error",text));

   }
   else
   {
       QByteArray disData;
       disData.append(0x22).append(req);
       model->appendData(std::make_tuple(txtime,"Tx",
                         QString(disData.toHex(' '))));
       model->appendData(std::make_tuple(QDateTime::currentDateTime().toString("hh:mm:ss.zzz"),"Rx",
                         QString(QByteArray(resp,respLen).toHex(' '))));
   }
   }

}
