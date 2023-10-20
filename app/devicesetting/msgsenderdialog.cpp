#include "msgsenderdialog.h"
#include "ui_msgsenderdialog.h"
#include "project.h"
#include "xcmdframe.h"
#include "utils.h"

#include <QDebug>
#include <QFileDialog>
#include <QListWidgetItem>
#include <QLineEdit>
#include <QTimer>
/// @date: 2023.08.30 change by name
/// @brief:
MsgSenderDialog::MsgSenderDialog(Project *p, QWidget *parent) :
    QDialog(parent),
    ui(new Ui::MsgSenderDialog),
	pro(p),
	m_isQueryResponseTimeout(true)
{
	ui->setupUi(this);
    ui->m_gbPdCmd->hide();
	ui->m_cbMsgRaw->lineEdit()->setPlaceholderText("08 XX ...");

    /// @date: 2023.04.24 change by laiyh
    /// @brief:设定固定的字体大小
    QFont font_1;
    font_1.setPixelSize(16);
    font_1.setBold(true);
    ui->m_gbPdCmd->setFont(font_1);
    ui->groupBox_2->setFont(font_1);
    ui->groupBox_3->setFont(font_1);
    ui->groupBox_4->setFont(font_1);
    QFont font_2;
    font_2.setPixelSize(15);
    font_2.setBold(false);
    ui->m_cbCmd->setFont(font_2);
    ui->m_pbSendCmd->setFont(font_2);
    ui->m_cbMsgRaw->setFont(font_2);
    ui->m_pbSendMsg->setFont(font_2);
    ui->pbSendFile->setFont(font_2);
    ui->m_lwMsgFile->setFont(font_2);
    ui->m_pbLoad->setFont(font_2);
    ui->m_pteResult->setFont(font_2);
    ui->m_pbClear->setFont(font_2);

    /// @date: 2023.04.11 change by laiyh
    /// @brief:隐藏标题栏？图标
    setWindowFlags(windowFlags() & ~Qt::WindowContextHelpButtonHint);
	QObject::connect(pro, 
            &Project::halCmdFrameResponse,
			this, 
			&MsgSenderDialog::handleCmdResponse);

    QObject::connect(ui->m_cbMsgRaw->lineEdit(), &QLineEdit::returnPressed,
                     this, &MsgSenderDialog::msgRaw_returnPressed);

}

MsgSenderDialog::~MsgSenderDialog()
{
    delete ui;
}

void MsgSenderDialog::on_m_pbSendCmd_clicked()
{
	QByteArray raw;
	
	raw.clear();
	int index = ui->m_cbCmd->currentIndex();
	switch (index) {
		case 0:
			raw = XCmdFrame::buildCfgCmdGetVersion();
			break;
		default:
			break;
	}
	
	if (!raw.isEmpty()) {
		pro->sendMsgRaw(raw);
		
        m_isQueryResponseTimeout = false;
        QTimer::singleShot(1000, this, [=](){
            m_isQueryResponseTimeout = true;
        });
    }
}

void MsgSenderDialog::msgRaw_returnPressed()
{
    sendHexStrCmd(ui->m_cbMsgRaw->currentText());

    m_isQueryResponseTimeout = false;
    QTimer::singleShot(1000, this, [=](){
        m_isQueryResponseTimeout = true;
    });
}

void MsgSenderDialog::on_m_pbSendMsg_clicked()
{
    emit ui->m_cbMsgRaw->lineEdit()->returnPressed();
}

void MsgSenderDialog::handleCmdResponse(const QByteArray &raw)
{
    //QString text;

#ifndef F_NO_DEBUG
    //qDebug() << tr("cmdId = %1, response = %2").arg(cmdId, 2, 16, QChar('0')).arg(response);
#endif
    if (m_isQueryResponseTimeout)
        return;
        
    //XCmdFrame frame(raw);
    //QString response = frame.handleCmdResponse();
    //text = QString("ACK CMD [0x%1] - %2").arg(frame.cmdId(), 2, 16, QChar('0')).arg(response);
    
    ui->m_pteResult->appendPlainText(QString::fromLatin1(raw.toHex(' ')));

}

void MsgSenderDialog::on_m_pbClear_clicked()
{
    ui->m_pteResult->clear();
}

void MsgSenderDialog::on_m_pbLoad_clicked()
{
    QString fileName = QFileDialog::getOpenFileName(this,
        tr("Open"), QString(), tr("BusInsight Message File (*.msg);;All Files (*.*)"));
    if (fileName.isEmpty())
        return;

    QFile inFile(fileName);

    if (!inFile.open(QIODevice::ReadOnly | QIODevice::Text)) {
        return;
    }
    
	ui->m_lwMsgFile->clear();

    while (!inFile.atEnd())
    {
        QString line = QString(inFile.readLine().simplified());

        if (line.isEmpty())
            continue;
            
#ifndef F_NO_DEBUG        
        //qDebug() << line;
#endif
        ui->m_lwMsgFile->addItem(new QListWidgetItem(line));
    }
}

void MsgSenderDialog::sendHexStrCmd(const QString &hexStr)
{
    QString baHexStr = hexStr.simplified().replace(" ", "");

    if (baHexStr.isEmpty()) {
        return;
    }
    
    QByteArray raw = QByteArray::fromHex(baHexStr.toLatin1());
#ifndef F_NO_DEBUG
    qDebug() << tr("send raw = %1").arg(Utils::Base::formatByteArray(&raw));
#endif    
    pro->sendMsgRaw(raw);
}

void MsgSenderDialog::on_m_lwMsgFile_itemDoubleClicked(QListWidgetItem *item)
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

void MsgSenderDialog::on_pbSendFile_clicked()
{
    QListWidget *listWidget = ui->m_lwMsgFile;

//    QList<QListWidgetItem *> selections = listWidget->selectedItems();
//    for (const QListWidgetItem *item : selections) {
//        QStringList sl = item->text().split('"');
//        if ((sl.count() == 0) || sl[0].isEmpty())
//            continue;

//        sendHexStrCmd(sl[0]);
//    }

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
