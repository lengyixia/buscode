#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "dydoip.h"
#include <QDebug>

QString ecuaddr("fd53:7cb8:383:2::4f");
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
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
  setConnectECUDirectly(true,ecuaddr.toLatin1().data());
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
   int ret=sendRequestWaitResponse(0x10,req.data(),req.size(),&ackType,&ackCode,resp,4096,&respLen);
   qDebug()<<"ret:"<<ret<<"respLen"<<respLen<<QByteArray(resp,respLen).toHex(' ');
   req.clear();
   req.append(0x10).append((char)0x00);
   ret=sendRequestWaitResponse(0x22,req.data(),req.size(),&ackType,&ackCode,resp,4096,&respLen);
   qDebug()<<"ret:"<<ret<<"respLen"<<respLen<<QByteArray(resp,respLen).toHex(' ');
   ret=sendRequestWaitResponse(0x22,req.data(),req.size(),&ackType,&ackCode,resp,4096,&respLen);
   qDebug()<<"ret:"<<ret<<"respLen"<<respLen<<QByteArray(resp,respLen).toHex(' ');
}
