#include "mainwindow.h"
#include "ui_mainwindow.h"

#include "digitaliosettings.h"
#include "analoginput.h"
#include "analogoutparmo.h"
#include "messagesettings.h"
#include "analoginputgraphic.h"
#include "bufferedanalogoutputgraphic.h"
#include "editframedialog.h"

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
    DigitalIoSettings settings;
    settings.exec();
}

void MainWindow::on_tb_analogInput_clicked()
{
    AnalogInputGraphic *graphic = new AnalogInputGraphic;
    graphic->show();
}

void MainWindow::on_tb_analogOutput_clicked()
{
    BufferedAnalogOutputGraphic *graphic = new BufferedAnalogOutputGraphic;
    graphic->show();
}

void MainWindow::on_tb_messageSettings_clicked()
{
    MessageSettings dialog;
    dialog.exec();
}
