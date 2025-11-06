#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QFileDialog>
#include "wizbusDbMng.h"
#include <QDebug>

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
    QString filename=QFileDialog::getOpenFileName(this);
    int ret=LoadFibexFile("fr1",filename.toLatin1().data());
    qDebug()<<"ret:"<<ret;
}

