#include "mainwindow.h"
#include "ui_mainwindow.h"

#include "digitaliosettings.h"
#include "analoginput.h"
#include "analogoutparmo.h"
#include "messagesettings.h"
#include "analoginputgraphic.h"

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


void MainWindow::on_tb_digitalIoput_clicked()
{
    AnalogInputGraphic *graphic = new AnalogInputGraphic;
    graphic->show();
}

void MainWindow::on_tb_analogInput_clicked()
{
    AnalogInput analogInput;
    analogInput.exec();
}

void MainWindow::on_tb_analogOutput_clicked()
{
    AnalogoutParmo analogout;
    analogout.exec();
}

void MainWindow::on_tb_messageSettings_clicked()
{
    MessageSettings messageSettings;
    messageSettings.exec();
}
