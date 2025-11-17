#include "msgsenderdialog.h"
#include "ui_msgsenderdialog.h"
#include "appmessagebox.h"

#include <QDebug>
#include <QFileDialog>
#include <QListWidgetItem>
#include <QLineEdit>

#include "SDev_Types.h"
#include "SDev_DeviceSetting.h"
#include "SDev_Common_c++.h"

MsgSenderDialog::MsgSenderDialog(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::MsgSenderDialog)
{
    ui->setupUi(this);
    setWindowFlags(Qt::Drawer);

    QLineEdit *lineEdit = ui->comboBox->lineEdit();
    QRegExp regex("^[0-9A-Fa-f\\s]*$");
    QRegExpValidator *validator = new QRegExpValidator(regex, lineEdit);
    lineEdit->setValidator(validator);
    connect(lineEdit,&QLineEdit::returnPressed,this,&MsgSenderDialog::on_sendBtn_clicked);

    connect(this,&MsgSenderDialog::recvDevResponse,this,&MsgSenderDialog::onRecvDevResponse,Qt::QueuedConnection);
}

MsgSenderDialog::~MsgSenderDialog()
{
    delete ui;
}

void MsgSenderDialog::showEvent(QShowEvent *event)
{
    on_refreshBtn_clicked();
    return QDialog::showEvent(event);
}

void MsgSenderDialog::onRecvDevResponse(const QByteArray &ba)
{
    ui->msgresult->appendPlainText(ba.toHex(' '));
}

void MsgSenderDialog::on_refreshBtn_clicked()
{
    const QString oldDevName = ui->devNamesCb->currentText();
    ui->devNamesCb->clear();

    char devNames[1024] = {0};
    int ret = 0;
    ret = SDev_GetDevNames(devNames,sizeof(devNames));
    if(ret != SUCCESS)
    {
        qDebug() << __LINE__ << ret;
        return;
    }
    ui->devNamesCb->addItems(QString(devNames).split(","));
    ui->devNamesCb->setCurrentText(oldDevName);
}

void MsgSenderDialog::on_sendBtn_clicked()
{
    const QString devName = ui->devNamesCb->currentText();
    if(devName.isEmpty())
    {
        AppMessageBox::information(this,tr("Send Failed"),tr("No connected devices detected."));
        return;
    }

    QString text = ui->comboBox->lineEdit()->text();
    if(text.isEmpty()) return;
    text.replace(" ","");
    if(text.size()%2!=0)
    {
        AppMessageBox::information(this,tr("Send Failed"),tr("The length of the command should be an even number."));
        return;
    }

    int ret = 0;
    ret = SDev_SendRawDataStrToDev(devName.toLatin1().data(),
                                (quint8*)text.toLatin1().data());
    if(ret != SUCCESS) qDebug() << __LINE__ << ret;
}

void MsgSenderDialog::on_loadFileBtn_clicked()
{
    QString fileName = QFileDialog::getOpenFileName(this,
                                                    tr("Open"),
                                                    QString(),
                                                    tr("BusInsight Message File (*.msg);;All Files (*.*)"));
    if(fileName.isEmpty()) return;

    QFile inFile(fileName);
    if (!inFile.open(QIODevice::ReadOnly | QIODevice::Text)) {
        return;
    }

    ui->listWidget->clear();
    while(!inFile.atEnd())
    {
        QString line = QString(inFile.readLine().simplified());
        if(line.isEmpty()) continue;
        ui->listWidget->addItem(new QListWidgetItem(line));
    }
}

void MsgSenderDialog::on_autoRunBtn_clicked()
{
    const QString devName = ui->devNamesCb->currentText();
    if(devName.isEmpty())
    {
        AppMessageBox::information(this,tr("Send Failed"),tr("No connected devices detected."));
        return;
    }

    QListWidget *listWidget = ui->listWidget;
    for(int i = 0; i < listWidget->count(); ++i)
    {
        QListWidgetItem* item = listWidget->item(i);
        QStringList sl = item->text().split('"');
        if((sl.count() == 0) || sl[0].isEmpty()) continue;

        int ret = 0;
        ret = SDev_SendRawDataStrToDev(devName.toLatin1().data(),
                                    (quint8*)sl[0].toLatin1().data());
        if(ret != SUCCESS) qDebug() << __LINE__ << ret;
    }
}

void MsgSenderDialog::on_clearBtn_clicked()
{
    ui->msgresult->clear();
}

void MsgSenderDialog::on_devNamesCb_currentTextChanged(const QString &arg1)
{
    if(arg1.isEmpty())
        return;

    for(int i{0};i!=ui->devNamesCb->count();++i)
    {
        auto &&deviceName{ui->devNamesCb->itemText(i)};
        int ret = 0;
        ret = SDev_SetDevRawDataCallBackObj(deviceName.toLatin1().data(),nullptr);
        if(ret != SUCCESS)
            qDebug() << __LINE__ << ret;
    }

    int ret = 0;
    ret = SDev_SetDevRawDataCallBackObj(arg1.toLatin1().data(),
                                     std::bind(&MsgSenderDialog::devRawDataCb,this,std::placeholders::_1,std::placeholders::_2));
    if(ret != SUCCESS) qDebug() << __LINE__ << ret;
}

void MsgSenderDialog::devRawDataCb(const quint8 *data, quint16 len)
{
    QByteArray rawData((char*)data,static_cast<int>(len));
    emit recvDevResponse(rawData);
}
