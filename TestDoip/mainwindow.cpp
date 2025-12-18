#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "Debus_Doip.h"
#include <QDebug>
#include "instancewidget.h"

QString ecuaddr("fd53:7cb8:383:2::4f");
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow),dataModel(new MyModel(this))
{
    qRegisterMetaType<DiagnoseInfo>("DiagnoseInfo");
    ui->setupUi(this);
    ui->dataView->setModel(dataModel);
    ui->dataView->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);  //所有列都扩展自适应宽度，填充充满整个QTableView宽度
    ui->dataView->horizontalHeader()->setSectionResizeMode(0, QHeaderView::Fixed);//对第0列单独设置固定宽度
    ui->dataView->setColumnWidth(0, 80);
    ui->dataView->horizontalHeader()->setSectionResizeMode(1, QHeaderView::Fixed);//对第0列单独设置固定宽度
    ui->dataView->setColumnWidth(1, 150);
    ui->dataView->horizontalHeader()->setSectionResizeMode(2, QHeaderView::Fixed);//对第0列单独设置固定宽度
    ui->dataView->setColumnWidth(2, 60);//设置固定宽度
    ui->dataView->horizontalHeader()->setSectionResizeMode(3, QHeaderView::Fixed);//对第0列单独设置固定宽度
    ui->dataView->setColumnWidth(3, 150);//设置固定宽度
    ui->dataView->horizontalHeader()->setSectionResizeMode(4, QHeaderView::Fixed);//对第0列单独设置固定宽度
    ui->dataView->setColumnWidth(4, 150);//设置固定宽度
    ui->dataView->horizontalHeader()->setSectionResizeMode(5, QHeaderView::Fixed);//对第0列单独设置固定宽度
    ui->dataView->setColumnWidth(5, 150);//设置固定宽度
}

MainWindow::~MainWindow()
{
    delete ui;
}


void MainWindow::on_pushButton_clicked()
{
    doIpInit();
    startTcpSever(13400);
}


void MainWindow::on_pushButton_3_clicked()
{
  auto modle=qobject_cast<MyModel*>(ui->dataView->model());
  modle->clear();
  erroNum=0;
}

void MainWindow::on_pushButton_4_clicked()
{
    for(auto i=0;i<ui->tabWidget->count();i++){
        InstanceWidget* w=qobject_cast<InstanceWidget*>(ui->tabWidget->widget(i));
        w->stop();
    }
}

void MainWindow::on_pushButton_6_clicked()
{
    InstanceWidget* widget=new InstanceWidget(this);
    connect(widget,&InstanceWidget::diagnoseResult,dataModel,&MyModel::appendData);
    ui->tabWidget->addTab(widget,QString::number(widget->getInsNumber()));
}

void MainWindow::on_pushButton_7_clicked()
{
   doIpSetLogLevel(1);
}

void MainWindow::on_pushButton_2_clicked()
{
    for(auto i=0;i<ui->tabWidget->count();i++){
        InstanceWidget* w=qobject_cast<InstanceWidget*>(ui->tabWidget->widget(i));
        w->start();
    }
}

void MainWindow::on_pushButton_5_clicked()
{
    InstanceWidget* widget=new InstanceWidget("198.19.60.202",ui->tabWidget);
    connect(widget,&InstanceWidget::diagnoseResult,dataModel,&MyModel::appendData);
    ui->tabWidget->addTab(widget,QString::number(widget->getInsNumber()));
}

