#include "msgsenderdialog.h"
#include "ui_msgsenderdialog.h"
#include "utils.h"

#include <QDebug>
#include <QFileDialog>
#include <QListWidgetItem>
#include <QLineEdit>
#include <QTimer>
#include "wizbus_devsetting.h"

#include <QPushButton>
#include "wizbus_types.h"
#include "connobject.h"
#include "wizbus_basic_c++.h"


/// @date: 2023.08.30 change by name
/// @brief:
MsgSenderDialog::MsgSenderDialog(/*Project *p,*/ QWidget *parent) :
    QDialog(parent),
    ui(new Ui::MsgSenderDialog),
	m_isQueryResponseTimeout(true)
{
    ui->setupUi(this);

    /// @date: 2023.04.24 change by laiyh
    /// @brief:设定固定的字体大小
    QFont font_1;
    font_1.setPixelSize(15);
    font_1.setBold(true);
    ui->comboBox->setFont(font_1);
    ui->groupBox_53->setFont(font_1);
    ui->groupBox_54->setFont(font_1);
    ui->groupBox_55->setFont(font_1);

    /// @date: 2023.04.11 change by laiyh
    /// @brief:隐藏标题栏？图标
    setWindowFlags(windowFlags() & ~Qt::WindowContextHelpButtonHint);

    connect(this,&MsgSenderDialog::senddata,this,&MsgSenderDialog::recshowdata);

    QObject::connect(ui->comboBox->lineEdit(), &QLineEdit::returnPressed,this, &MsgSenderDialog::comboBox_returnPressed);
    if (!m_curname.isEmpty())
    {
        wbSetDevRawDataCallBackObj((const wb_int8_t *)m_curname.toUtf8().constData(),std::bind(&MsgSenderDialog::handleCmdResponse5,this,std::placeholders::_1,std::placeholders::_2));
    }

}

MsgSenderDialog::~MsgSenderDialog()
{
    delete ui;
}


void MsgSenderDialog::on_msgsend_clicked()
{
    emit ui->comboBox->lineEdit()->returnPressed();
}

void MsgSenderDialog::on_msgclear_clicked()
{
    ui->msgresult->clear();
}

void MsgSenderDialog::comboBox_returnPressed()
{

    sendHexStrCmd(ui->comboBox->currentText());

    m_isQueryResponseTimeout = false;
    QTimer::singleShot(1000, this, [=](){
        m_isQueryResponseTimeout = true;
    });

}

void MsgSenderDialog::on_msgloadfile_clicked()
{
    QString fileName = QFileDialog::getOpenFileName(this,
        tr("Open"), QString(), tr("BusInsight Message File (*.msg);;All Files (*.*)"));
    if (fileName.isEmpty())
        return;

    QFile inFile(fileName);

    if (!inFile.open(QIODevice::ReadOnly | QIODevice::Text)) {
        return;
    }

    ui->listWidget->clear();

    while (!inFile.atEnd())
    {
        QString line = QString(inFile.readLine().simplified());

        if (line.isEmpty())
            continue;

    #ifndef F_NO_DEBUG
        //qDebug() << line;
    #endif
        ui->listWidget->addItem(new QListWidgetItem(line));
    }
}

void MsgSenderDialog::on_listWidget_itemDoubleClicked(QListWidgetItem *item)
{
    QStringList sl = item->text().split('"');
    if ((sl.count() == 0) || sl[0].isEmpty())
        return;

    sendHexStrCmd(sl[0]);

    m_isQueryResponseTimeout = false;
    QTimer::singleShot(1000, this, [=](){
        m_isQueryResponseTimeout = true;
    });
}

void MsgSenderDialog::on_msgsendfile_clicked()
{
    QListWidget *listWidget = ui->listWidget;

    for(int i = 0; i < listWidget->count(); ++i) {
        QListWidgetItem* item = listWidget->item(i);
        QStringList sl = item->text().split('"');
        if ((sl.count() == 0) || sl[0].isEmpty())
            continue;
        sendHexStrCmd(sl[0]);
    }

    m_isQueryResponseTimeout = false;
    QTimer::singleShot(1000, this, [=](){
        m_isQueryResponseTimeout = true;
    });
}

void MsgSenderDialog::sendHexStrCmd(const QString &hexStr)
{
    wbSetDevRawDataCallBackObj((const wb_int8_t *)m_curname.toUtf8().constData(),std::bind(&MsgSenderDialog::handleCmdResponse5,this,std::placeholders::_1,std::placeholders::_2));
    ConnObject &connObj =  AppSingleton<ConnObject>::instance();
    m_curname = connObj.cur_devname;
    QString baHexStr = hexStr.simplified().replace(" ", "");

    if (baHexStr.isEmpty()) {
        return;
    }
    QString curDevName = m_curname;//ui->availableDevice->currentText();
    QByteArray raw = QByteArray::fromHex(baHexStr.toLatin1());
    int a = wbSendRawDataStrToDev((const wb_int8_t *)curDevName.toLatin1().data(),(wb_uint8_t*)baHexStr.toLatin1().data());
    qInfo() <<a;
}

void MsgSenderDialog::handleCmdResponse5(wb_uint8_t *datalen,wb_uint16_t dll)
{
   int length = int(dll);
    QByteArray m_rdata = QByteArray(reinterpret_cast<const char*>(datalen), length);
    emit senddata(m_rdata);

}

void MsgSenderDialog::recshowdata(QByteArray m_rdata)
{
    ui->msgresult->appendPlainText(m_rdata.toHex());
}
