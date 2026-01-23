#include "flashingfileconfigdialog.h"
#include "ui_flashingfileconfigdialog.h"

// 手动将16进制字符串转为QByteArray
QByteArray hexStringToByteArray(const QString &hexStr)
{
    QByteArray byteArray;
    QString cleanHex = hexStr.trimmed(); // 去除空格，统一转大写

    if (cleanHex.length() % 2 != 0) {;
        return byteArray;
    }

    // 每2个字符转换为1个字节
    for (int i = 0; i < cleanHex.length(); i += 2) {
        QString byteStr = cleanHex.mid(i, 2); // 截取2个字符
        bool ok;
        uchar byte = byteStr.toUInt(&ok, 16); // 16进制转无符号字符
        if (ok) {
            byteArray.append(byte);
        } else {
            return QByteArray();
        }
    }
    return byteArray;
}

QString byteArrayToHexString(const QByteArray &byteArray, bool uppercase = true, const QString &separator = "")
{
    QString hexStr;

    // 遍历每个字节，转为两位十六进制字符串
    for (int i = 0; i < byteArray.size(); ++i) {
        // 将单个字节转为两位十六进制（补前导0）
        QString byteHex = QString("%1").arg(static_cast<uchar>(byteArray.at(i)), 2, 16, QChar('0'));

        // 统一大小写
        if (uppercase) {
            byteHex = byteHex.toUpper();
        } else {
            byteHex = byteHex.toLower();
        }

        // 拼接字符串（最后一个字节不加分隔符）
        hexStr += byteHex;
        if (i != byteArray.size() - 1 && !separator.isEmpty()) {
            hexStr += separator;
        }
    }

    return hexStr;
}

FlashingFileConfigDialog::FlashingFileConfigDialog(VBFFileInfoToDownLoad &fileToDownLoadInfo, QWidget *parent) :
    QDialog(parent),
    ui(new Ui::FlashingFileConfigDialog),
    m_fileInfoToDownload(fileToDownLoadInfo)
{
    ui->setupUi(this);
    initTablewidgetBeforeFlashing();
    initTablewidgetAfterFlashing();
    setWindowTitle(m_fileInfoToDownload.fileName);
}

FlashingFileConfigDialog::~FlashingFileConfigDialog()
{
    delete ui;
}

void FlashingFileConfigDialog::on_toolButton_bAddServiec_clicked()
{
    addServiceOnTablewidget(ui->tableWidget_beforeflashing, 0);
}

void FlashingFileConfigDialog::on_toolButton_bDeleteService_clicked()
{
    delServiceOnTablewidget(ui->tableWidget_beforeflashing, 0);
}

void FlashingFileConfigDialog::on_toolButton_bUpperService_clicked()
{
    upperServiceOnTablewidget(ui->tableWidget_beforeflashing, 0);
}

void FlashingFileConfigDialog::on_toolButton_aAddService_clicked()
{
    addServiceOnTablewidget(ui->tableWidget_afterflashing, 1);
}

void FlashingFileConfigDialog::on_toolButton_aDeleteService_clicked()
{
    delServiceOnTablewidget(ui->tableWidget_afterflashing, 1);
}

void FlashingFileConfigDialog::on_toolButton_aUpperService_clicked()
{
    upperServiceOnTablewidget(ui->tableWidget_beforeflashing, 1);
}

void FlashingFileConfigDialog::addServiceOnTablewidget(QTableWidget *widget, int widgetFlag)
{
    auto row = widget->rowCount();
    widget->setRowCount(row + 1);
    widget->setItem(row, 0, new QTableWidgetItem(""));
    widget->setItem(row, 1, new QTableWidgetItem(""));
    widget->setItem(row, 2, new QTableWidgetItem(""));
    widget->setItem(row, 3, new QTableWidgetItem(""));
    UserDefineService serviceData;
    if (widgetFlag == 0)
    {
        m_fileInfoToDownload.ServiceBeforeDownload.append(serviceData);
    }
    else
    {
        m_fileInfoToDownload.ServiceAfterDownload.append(serviceData);
    }
}

void FlashingFileConfigDialog::delServiceOnTablewidget(QTableWidget *widget, int widgetFlag)
{
    auto selRows = widget->selectedItems();
    if (selRows.size() < 1) return;
    auto selRow = selRows[0]->row();
    widget->removeRow(selRow);
    if (widgetFlag == 0)
    {
        m_fileInfoToDownload.ServiceBeforeDownload.removeAt(selRow);
    }
    else
    {
        m_fileInfoToDownload.ServiceAfterDownload.removeAt(selRow);
    }
}

void FlashingFileConfigDialog::upperServiceOnTablewidget(QTableWidget *widget, int widgetFlag)
{
    widget->blockSignals(true);
    int currentRow = widget->currentRow();
    if (currentRow < 1 || currentRow >= widget->rowCount()) {
        return;
    }
    int colCount = widget->columnCount();
    for (int col = 0; col < colCount; ++col) {
        QTableWidgetItem *currentItem = widget->takeItem(currentRow, col);
        QTableWidgetItem *prevItem = widget->takeItem(currentRow - 1, col);
        widget->setItem(currentRow, col, prevItem ? prevItem : new QTableWidgetItem(""));
        widget->setItem(currentRow - 1, col, currentItem ? currentItem : new QTableWidgetItem(""));
    }
    widget->setCurrentCell(currentRow - 1, widget->currentColumn());
    if (widgetFlag == 0)
    {
        m_fileInfoToDownload.ServiceBeforeDownload.swapItemsAt(currentRow - 1, currentRow);
    }
    else
    {
        m_fileInfoToDownload.ServiceAfterDownload.swapItemsAt(currentRow - 1, currentRow);
    }
    widget->blockSignals(false);
}

void FlashingFileConfigDialog::initTablewidgetBeforeFlashing()
{
    for (const auto &serviceInfo: m_fileInfoToDownload.ServiceBeforeDownload)
    {
        auto row = ui->tableWidget_beforeflashing->rowCount();
        ui->tableWidget_beforeflashing->setRowCount(row + 1);
        ui->tableWidget_beforeflashing->setItem(row, 0, new QTableWidgetItem(serviceInfo.serviceName));
        ui->tableWidget_beforeflashing->setItem(row, 1, new QTableWidgetItem(QString::number(serviceInfo.serviceId, 16)));
        ui->tableWidget_beforeflashing->setItem(row, 2, new QTableWidgetItem(byteArrayToHexString(serviceInfo.reqdata)));
        ui->tableWidget_beforeflashing->setItem(row, 3, new QTableWidgetItem(byteArrayToHexString(serviceInfo.checkedRespData)));
    }
}

void FlashingFileConfigDialog::initTablewidgetAfterFlashing()
{
    for (const auto &serviceInfo: m_fileInfoToDownload.ServiceAfterDownload)
    {
        auto row = ui->tableWidget_afterflashing->rowCount();
        ui->tableWidget_afterflashing->setRowCount(row + 1);
        ui->tableWidget_afterflashing->setItem(row, 0, new QTableWidgetItem(serviceInfo.serviceName));
        ui->tableWidget_afterflashing->setItem(row, 1, new QTableWidgetItem(QString::number(serviceInfo.serviceId, 16)));
        ui->tableWidget_afterflashing->setItem(row, 2, new QTableWidgetItem(byteArrayToHexString(serviceInfo.reqdata)));
        ui->tableWidget_afterflashing->setItem(row, 3, new QTableWidgetItem(byteArrayToHexString(serviceInfo.checkedRespData)));
    }
}

void FlashingFileConfigDialog::on_tableWidget_beforeflashing_itemChanged(QTableWidgetItem *item)
{
    auto row = item->row();
    auto col = item->column();
    if (row > (m_fileInfoToDownload.ServiceBeforeDownload.size() - 1) || col > 3)
        return;
    switch (col) {
    case 0:
    {
        m_fileInfoToDownload.ServiceBeforeDownload[row].serviceName = item->text();
        break;
    }
    case 1:
    {
        m_fileInfoToDownload.ServiceBeforeDownload[row].serviceId = item->text().toUInt(nullptr, 16);
        break;
    }
    case 2:
    {
        m_fileInfoToDownload.ServiceBeforeDownload[row].reqdata = hexStringToByteArray(item->text());
        break;
    }
    case 3:
    {
        m_fileInfoToDownload.ServiceBeforeDownload[row].checkedRespData = hexStringToByteArray(item->text());
        break;
    }
    }
}

void FlashingFileConfigDialog::on_tableWidget_afterflashing_itemChanged(QTableWidgetItem *item)
{
    auto row = item->row();
    auto col = item->column();
    if (row > (m_fileInfoToDownload.ServiceAfterDownload.size() - 1) || col > 3)
        return;
    switch (col) {
    case 0:
    {
        m_fileInfoToDownload.ServiceAfterDownload[row].serviceName = item->text();
        break;
    }
    case 1:
    {
        m_fileInfoToDownload.ServiceAfterDownload[row].serviceId = item->text().toUInt(nullptr, 16);
        break;
    }
    case 2:
    {
        m_fileInfoToDownload.ServiceAfterDownload[row].reqdata = hexStringToByteArray(item->text());
        break;
    }
    case 3:
    {
        m_fileInfoToDownload.ServiceAfterDownload[row].checkedRespData = hexStringToByteArray(item->text());
        break;
    }
    }
}
