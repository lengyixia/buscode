#include "msgsenderdialog.h"
#include "ui_msgsenderdialog.h"
#include "connobject.h"
#include "appmessagebox.h"

#include <QDebug>
#include <QFileDialog>
#include <QListWidgetItem>
#include <QLineEdit>

#include "wizbus_types.h"
#include "wizbus_devsetting.h"
#include "wizbus_basic_c++.h"
#include "wizbus_error.h"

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
    ret = wbGetDevNames(devNames,sizeof(devNames));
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
        AppMessageBox::information(this,"Send Failed","No connected devices detected.");
        return;
    }

    QString text = ui->comboBox->lineEdit()->text();
    if(text.isEmpty()) return;
    text.replace(" ","");
    if(text.size()%2!=0)
    {
        AppMessageBox::information(this,"Send Failed","The length of the command should be an even number.");
        return;
    }

    int ret = 0;
    ret = wbSendRawDataStrToDev(devName.toLatin1().data(),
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
        AppMessageBox::information(this,"Send Failed","No connected devices detected.");
        return;
    }

    QListWidget *listWidget = ui->listWidget;
    for(int i = 0; i < listWidget->count(); ++i)
    {
        QListWidgetItem* item = listWidget->item(i);
        QStringList sl = item->text().split('"');
        if((sl.count() == 0) || sl[0].isEmpty()) continue;

        int ret = 0;
        ret = wbSendRawDataStrToDev(devName.toLatin1().data(),
                                    (quint8*)sl[0].toLatin1().data());
        if(ret != SUCCESS) qDebug() << __LINE__ << ret;
    }
}

void MsgSenderDialog::on_clearBtn_clicked()
{
<<<<<<< HEAD
    wbSetDevRawDataCallBackObj((const wb_int8_t *)m_curname.toUtf8().constData(),std::bind(&MsgSenderDialog::handleCmdResponse5,this,std::placeholders::_1,std::placeholders::_2));
    ConnObject &connObj =  AppSingleton<ConnObject>::instance();
    m_curname = connObj.cur_devname;
    QString baHexStr = hexStr.simplified().replace(" ", "");

    if (baHexStr.isEmpty()) {
        return;
    }
    QString curDevName = m_curname;//ui->availableDevice->currentText();
    int a = wbSendRawDataStrToDev((const wb_int8_t *)curDevName.toLatin1().data(),(wb_uint8_t*)baHexStr.toLatin1().data());
    qInfo() <<"sendmsg ret:"<<a;
=======
    ui->msgresult->clear();
>>>>>>> 5d32dd2d0fdf25938beb47a6c23aa49566764739
}

void MsgSenderDialog::on_devNamesCb_currentTextChanged(const QString &arg1)
{
    if(arg1.isEmpty()) return;

    int ret = 0;
    ret = wbSetDevRawDataCallBackObj(arg1.toLatin1().data(),std::bind(&MsgSenderDialog::devRawDataCb,this,std::placeholders::_1,std::placeholders::_2));
    if(ret != SUCCESS) qDebug() << __LINE__ << ret;
}

void MsgSenderDialog::devRawDataCb(quint8 *data, quint16 len)
{
    QByteArray rawData((char*)data,static_cast<int>(len));
    emit recvDevResponse(rawData);
}
