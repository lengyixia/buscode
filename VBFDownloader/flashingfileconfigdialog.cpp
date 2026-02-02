#include "flashingfileconfigdialog.h"
#include "ui_flashingfileconfigdialog.h"

// 手动将16进制字符串转为QByteArray
QByteArray hexStringToByteArray(const QString &hexStr)
{
    QByteArray byteArray;
    QString cleanHex = hexStr.trimmed(); // 去除空格，统一转大写

    if (cleanHex.length() % 2 != 0) {;
        cleanHex.push_front('0');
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
    m_fileInfoToDownload(&fileToDownLoadInfo)
{
    ui->setupUi(this);
    initTablewidgetBeforeFlashing();
    initTablewidgetAfterFlashing();
    setWindowTitle(m_fileInfoToDownload->fileName);
}

FlashingFileConfigDialog::FlashingFileConfigDialog(ServiceBeforeAndAfterFlush &serviceBeforeAndAfterFlush, QWidget *parent):
    QDialog(parent),
    ui(new Ui::FlashingFileConfigDialog),
    m_serviceBeforeAndAfterFlush(&serviceBeforeAndAfterFlush)
{
    ui->setupUi(this);
    initTablewidgetBeforeFlashing();
    initTablewidgetAfterFlashing();
}

int FlashingFileConfigDialog::getFlashingConfig()
{
    if (exec() == QDialog::Accepted)
    {
        if (m_fileInfoToDownload)
        {
            m_fileInfoToDownload->ServiceAfterDownload.clear();
            m_fileInfoToDownload->ServiceBeforeDownload.clear();
            int rowCount = ui->tableWidget_afterflashing->rowCount();
            for (int i = 0; i < rowCount; i++)
            {
                auto widget1 = ui->tableWidget_afterflashing->item(i, 0);
                auto widget2 = ui->tableWidget_afterflashing->item(i, 1);
                auto widget3 = ui->tableWidget_afterflashing->item(i, 2);
                auto widget4 = ui->tableWidget_afterflashing->item(i, 3);
                UserDefineService userService;
                userService.serviceName = widget1->text().toStdString();
                userService.serviceId = widget2->text().toUInt(nullptr, 16);
                QByteArray tmpArray = hexStringToByteArray(widget3->text());
                userService.reqdata = vector<char>(tmpArray.begin(), tmpArray.end());
                tmpArray = hexStringToByteArray(widget4->text());
                userService.checkedRespData = vector<char>(tmpArray.begin(), tmpArray.end());
                m_fileInfoToDownload->ServiceAfterDownload.append(userService);
            }

            rowCount = ui->tableWidget_beforeflashing->rowCount();
            for (int i = 0; i < rowCount; i++)
            {
                auto widget1 = ui->tableWidget_beforeflashing->item(i, 0);
                auto widget2 = ui->tableWidget_beforeflashing->item(i, 1);
                auto widget3 = ui->tableWidget_beforeflashing->item(i, 2);
                auto widget4 = ui->tableWidget_beforeflashing->item(i, 3);
                UserDefineService userService;
                userService.serviceName = widget1->text().toStdString();
                userService.serviceId = widget2->text().toUInt(nullptr, 16);
                QByteArray tmpArray = hexStringToByteArray(widget3->text());
                userService.reqdata = vector<char>(tmpArray.begin(), tmpArray.end());
                tmpArray = hexStringToByteArray(widget4->text());
                userService.checkedRespData = vector<char>(tmpArray.begin(), tmpArray.end());
                m_fileInfoToDownload->ServiceBeforeDownload.append(userService);
            }
        }
        if (m_serviceBeforeAndAfterFlush)
        {
            m_serviceBeforeAndAfterFlush->ServiceAfterDownload.clear();
            m_serviceBeforeAndAfterFlush->ServiceBeforeDownload.clear();
            int rowCount = ui->tableWidget_afterflashing->rowCount();
            for (int i = 0; i < rowCount; i++)
            {
                auto widget1 = ui->tableWidget_afterflashing->item(i, 0);
                auto widget2 = ui->tableWidget_afterflashing->item(i, 1);
                auto widget3 = ui->tableWidget_afterflashing->item(i, 2);
                auto widget4 = ui->tableWidget_afterflashing->item(i, 3);
                UserDefineService userService;
                userService.serviceName = widget1->text().toStdString();
                userService.serviceId = widget2->text().toUInt(nullptr, 16);
                QByteArray tmpArray = hexStringToByteArray(widget3->text());
                userService.reqdata = vector<char>(tmpArray.begin(), tmpArray.end());
                tmpArray = hexStringToByteArray(widget4->text());
                userService.checkedRespData = vector<char>(tmpArray.begin(), tmpArray.end());
                m_serviceBeforeAndAfterFlush->ServiceAfterDownload.append(userService);
            }

            rowCount = ui->tableWidget_beforeflashing->rowCount();
            for (int i = 0; i < rowCount; i++)
            {
                auto widget1 = ui->tableWidget_beforeflashing->item(i, 0);
                auto widget2 = ui->tableWidget_beforeflashing->item(i, 1);
                auto widget3 = ui->tableWidget_beforeflashing->item(i, 2);
                auto widget4 = ui->tableWidget_beforeflashing->item(i, 3);
                UserDefineService userService;
                userService.serviceName = widget1->text().toStdString();
                userService.serviceId = widget2->text().toUInt(nullptr, 16);
                QByteArray tmpArray = hexStringToByteArray(widget3->text());
                userService.reqdata = vector<char>(tmpArray.begin(), tmpArray.end());
                tmpArray = hexStringToByteArray(widget4->text());
                userService.checkedRespData = vector<char>(tmpArray.begin(), tmpArray.end());
                m_serviceBeforeAndAfterFlush->ServiceBeforeDownload.append(userService);
            }
        }
    }
    return 0;
}

FlashingFileConfigDialog::~FlashingFileConfigDialog()
{
    delete ui;
}

void FlashingFileConfigDialog::on_toolButton_bAddServiec_clicked()
{
    addServiceOnTablewidget(ui->tableWidget_beforeflashing);
}

void FlashingFileConfigDialog::on_toolButton_bDeleteService_clicked()
{
    delServiceOnTablewidget(ui->tableWidget_beforeflashing);
}

void FlashingFileConfigDialog::on_toolButton_bUpperService_clicked()
{
    upperServiceOnTablewidget(ui->tableWidget_beforeflashing);
}

void FlashingFileConfigDialog::on_toolButton_aAddService_clicked()
{
    addServiceOnTablewidget(ui->tableWidget_afterflashing);
}

void FlashingFileConfigDialog::on_toolButton_aDeleteService_clicked()
{
    delServiceOnTablewidget(ui->tableWidget_afterflashing);
}

void FlashingFileConfigDialog::on_toolButton_aUpperService_clicked()
{
    upperServiceOnTablewidget(ui->tableWidget_beforeflashing);
}

void FlashingFileConfigDialog::addServiceOnTablewidget(QTableWidget *widget)
{
    auto row = widget->rowCount();
    widget->setRowCount(row + 1);
    widget->setItem(row, 0, new QTableWidgetItem(""));
    widget->setItem(row, 1, new QTableWidgetItem(""));
    widget->setItem(row, 2, new QTableWidgetItem(""));
    widget->setItem(row, 3, new QTableWidgetItem(""));
}

void FlashingFileConfigDialog::delServiceOnTablewidget(QTableWidget *widget)
{
    auto selRows = widget->selectedItems();
    if (selRows.size() < 1) return;
    auto selRow = selRows[0]->row();
    widget->removeRow(selRow);
}

void FlashingFileConfigDialog::upperServiceOnTablewidget(QTableWidget *widget)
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
    widget->blockSignals(false);
}

void FlashingFileConfigDialog::initTablewidgetBeforeFlashing()
{
    if (m_fileInfoToDownload)
    {
        for (const auto &serviceInfo: m_fileInfoToDownload->ServiceBeforeDownload)
        {
            auto row = ui->tableWidget_beforeflashing->rowCount();
            ui->tableWidget_beforeflashing->setRowCount(row + 1);
            ui->tableWidget_beforeflashing->setItem(row, 0, new QTableWidgetItem(serviceInfo.serviceName.data()));
            ui->tableWidget_beforeflashing->setItem(row, 1, new QTableWidgetItem(QString::number(serviceInfo.serviceId, 16)));
            ui->tableWidget_beforeflashing->setItem(row, 2, new QTableWidgetItem(byteArrayToHexString(QByteArray(serviceInfo.reqdata.data(), serviceInfo.reqdata.size()))));
            ui->tableWidget_beforeflashing->setItem(row, 3, new QTableWidgetItem(byteArrayToHexString(QByteArray(serviceInfo.checkedRespData.data(), serviceInfo.checkedRespData.size()))));
        }
    }
    if (m_serviceBeforeAndAfterFlush)
    {
        for (const auto &serviceInfo: m_serviceBeforeAndAfterFlush->ServiceBeforeDownload)
        {
            auto row = ui->tableWidget_beforeflashing->rowCount();
            ui->tableWidget_beforeflashing->setRowCount(row + 1);
            ui->tableWidget_beforeflashing->setItem(row, 0, new QTableWidgetItem(serviceInfo.serviceName.data()));
            ui->tableWidget_beforeflashing->setItem(row, 1, new QTableWidgetItem(QString::number(serviceInfo.serviceId, 16)));
            ui->tableWidget_beforeflashing->setItem(row, 2, new QTableWidgetItem(byteArrayToHexString(QByteArray(serviceInfo.reqdata.data(), serviceInfo.reqdata.size()))));
            ui->tableWidget_beforeflashing->setItem(row, 3, new QTableWidgetItem(byteArrayToHexString(QByteArray(serviceInfo.checkedRespData.data(), serviceInfo.checkedRespData.size()))));
        }
    }
}

void FlashingFileConfigDialog::initTablewidgetAfterFlashing()
{
    if (m_fileInfoToDownload)
    {
        for (const auto &serviceInfo: m_fileInfoToDownload->ServiceAfterDownload)
        {
            auto row = ui->tableWidget_afterflashing->rowCount();
            ui->tableWidget_afterflashing->setRowCount(row + 1);
            ui->tableWidget_afterflashing->setItem(row, 0, new QTableWidgetItem(serviceInfo.serviceName.data()));
            ui->tableWidget_afterflashing->setItem(row, 1, new QTableWidgetItem(QString::number(serviceInfo.serviceId, 16)));
            ui->tableWidget_afterflashing->setItem(row, 2, new QTableWidgetItem(byteArrayToHexString(QByteArray(serviceInfo.reqdata.data(), serviceInfo.reqdata.size()))));
            ui->tableWidget_afterflashing->setItem(row, 3, new QTableWidgetItem(byteArrayToHexString(QByteArray(serviceInfo.checkedRespData.data(), serviceInfo.checkedRespData.size()))));
        }
    }
    if (m_serviceBeforeAndAfterFlush)
    {
        for (const auto &serviceInfo: m_serviceBeforeAndAfterFlush->ServiceAfterDownload)
        {
            auto row = ui->tableWidget_afterflashing->rowCount();
            ui->tableWidget_afterflashing->setRowCount(row + 1);
            ui->tableWidget_afterflashing->setItem(row, 0, new QTableWidgetItem(serviceInfo.serviceName.data()));
            ui->tableWidget_afterflashing->setItem(row, 1, new QTableWidgetItem(QString::number(serviceInfo.serviceId, 16)));
            ui->tableWidget_afterflashing->setItem(row, 2, new QTableWidgetItem(byteArrayToHexString(QByteArray(serviceInfo.reqdata.data(), serviceInfo.reqdata.size()))));
            ui->tableWidget_afterflashing->setItem(row, 3, new QTableWidgetItem(byteArrayToHexString(QByteArray(serviceInfo.checkedRespData.data(), serviceInfo.checkedRespData.size()))));
        }
    }
}
