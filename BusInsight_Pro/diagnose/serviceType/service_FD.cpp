#include "service_FD.h"
#include "ui_service_FD.h"
#include <QFileDialog>
#include "appmessagebox.h"

Service_FD::Service_FD(ModelItem* item,QWidget *parent)
    : ServiceBase(item,parent)
    , ui(new Ui::Service_FD)
{
    ui->setupUi(this);

    ui->cmbDataFormatIdentifier0xFD->blockSignals(true);
    ui->cmbAddressAndLengthFormatIdentifier0xFD->blockSignals(true);
    for (int i = 0; i <= 0xFF; i++) {
        // function block download
        QString base1 = "0x"+ QString("%1:").arg(i, 2, 16, QLatin1Char('0')).toUpper();
        ui->cmbDataFormatIdentifier0xFD->addItem(base1);
        ui->cmbAddressAndLengthFormatIdentifier0xFD->addItem(base1);
    }
    ui->cmbDataFormatIdentifier0xFD->setCurrentIndex(item->m_dataFormatIdentifier);
    ui->cmbAddressAndLengthFormatIdentifier0xFD->setCurrentIndex(item->m_addressAndLengthFormatIdentifier);

    ui->cmbDataFormatIdentifier0xFD->blockSignals(false);
    ui->cmbAddressAndLengthFormatIdentifier0xFD->blockSignals(false);

    ui->leMemoryAddress0xFD->setText(item->DllPath);
    //初始化
    connect(ui->launch,&QPushButton::clicked,this,&ServiceBase::launch);
    ui->serviceName->setText(item->Name);
    connect(ui->serviceName,&QLineEdit::editingFinished,this,&ServiceBase::setName);

    ui->leMemoryAddress0xFD->setText(QString(item->userDefineData.toHex()));
    ui->leMemorySize0xFD->setText(QString(item->userDefineData2.toHex()));

}

Service_FD::~Service_FD()
{
    delete ui;  
}

QByteArray Service_FD::hexString2ByteArray(const QString &s)
{
    return QByteArray::fromHex(s.toLatin1());
}

void Service_FD::setFileName(const QString &fileName)
{
    m_fileName = fileName;
    updateRawData();
}

void Service_FD::setAddressAndLengthFormatIdentifier(const quint8 &addressAndLengthFormatIdentifier)
{
    m_addressAndLengthFormatIdentifier = addressAndLengthFormatIdentifier;
    updateRawData();
}

void Service_FD::setDataFormatIdentifier(const quint8 &dataFormatIdentifier)
{
    m_dataFormatIdentifier = dataFormatIdentifier;
    updateRawData();
}

void Service_FD::updateRawData()
{
    item->DllPath = m_fileName;
    item->m_dataFormatIdentifier = m_dataFormatIdentifier;
    item->m_addressAndLengthFormatIdentifier = m_addressAndLengthFormatIdentifier;
}

void Service_FD::startDiagnose(const ModelItem &item)
{

}

void Service_FD::on_pbLoadFirmware0xFD_clicked()
{
    QString fileName = QFileDialog::getOpenFileName(this,
                                                    tr("Open Firmware"),
                                                    m_downloadfuncBlockFilePath,
                                                    tr("Firmware (*.hex *.bin *.s19)"));
    if (fileName.isEmpty()) {
        return;
    }

    QFileInfo fileInfo(fileName);
    m_downloadfuncBlockFilePath = fileInfo.path();
    ui->leBinFileFullName0xFD->setText(fileName);
    setFileName(fileName);
}

void Service_FD::on_cmbDataFormatIdentifier0xFD_currentIndexChanged(int index)
{
    setDataFormatIdentifier(index);
}

void Service_FD::on_cmbAddressAndLengthFormatIdentifier0xFD_currentIndexChanged(int index)
{
    setAddressAndLengthFormatIdentifier(index);
}

void Service_FD::on_leMemoryAddress0xFD_editingFinished()
{
    QString memAddrStr = ui->leMemoryAddress0xFD->text();
    if (memAddrStr.isEmpty()) {
        return;
    }

    if (memAddrStr.startsWith("0x")) {
        memAddrStr = memAddrStr.right(memAddrStr.size() - 2);
    }

    item->userDefineData = hexString2ByteArray(memAddrStr);

}

void Service_FD::on_leMemorySize0xFD_editingFinished()
{
    QString memSizeStr = ui->leMemorySize0xFD->text();
    if (memSizeStr.isEmpty()) {
        return;
    }

    if (memSizeStr.startsWith("0x")) {
        memSizeStr = memSizeStr.right(memSizeStr.size() - 2);
    }

    item->userDefineData2 = hexString2ByteArray(memSizeStr);
}
