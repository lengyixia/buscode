#include "EcuWidget.h"
#include "ui_EcuWidget.h"
#include<QSettings>
#include<QFileDialog>

EcuWidget::EcuWidget(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::EcuWidget)
{
    ui->setupUi(this);
}

EcuWidget::~EcuWidget()
{
    delete ui;
}

void EcuWidget::on_pushButton_connect_clicked()
{
    if(m_isConnected)
    {
        //do disconnect
        m_isConnected=false;
        ui->pushButton_connect->setText(tr("Connect"));
    }
    else
    {
        //do connect
        m_isConnected=true;
        ui->pushButton_connect->setText(tr("Disconnect"));
        ui->label_connectStatus->setText(tr("Connect to ECU Success."));
    }
}

void EcuWidget::on_pushButton_a2lName_clicked()
{
    QSettings settings(qApp->organizationName(), qApp->applicationName());
    QString path = settings.value("currentA2lPath").toString();

    auto fileName =QFileDialog::getOpenFileName(this,
                                                 tr("select an Asap file (A2L)"), path,
                                                 tr("ASAP files (*.a2l);;all files (*.*)"));
    if(fileName.isEmpty())
        return;
    emit sigA2lFileChanged(fileName);
    QFileInfo info{fileName};
    ui->label_a2lName->setText(info.baseName());
    settings.setValue("currentA2lPath",info.path());

}

