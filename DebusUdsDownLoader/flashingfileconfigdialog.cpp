#include "flashingfileconfigdialog.h"
#include "ui_flashingfileconfigdialog.h"

#include "debusudsdownloaderlib.h"
#include "udsdownloaderdefine.h"
#include "mainwindow.h"
#include <QDebug>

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

FlashingFileConfigDialog::FlashingFileConfigDialog(FlushConfigWidgetType widgetType, const DyUdsDownloadLib::ProgrammingFileHandle &handle, QWidget *parent) :
    QDialog(parent),
    ui(new Ui::FlashingFileConfigDialog),
    m_widgetType(widgetType), m_handle(handle)
{
    ui->setupUi(this);
    if (widgetType == FlushConfigWidgetType::FlushConfigDialog)
    {
        setWindowTitle("FlushConfig");
    }
    else if (widgetType == FlushConfigWidgetType::FileFlushConfigDialog)
    {
        setWindowTitle("FileFlushConfig");
    }
    initTablewidget();
}

int FlashingFileConfigDialog::getFlashingConfig()
{
    if (exec() == QDialog::Accepted)
    {
        if (m_widgetType == FlushConfigWidgetType::FlushConfigDialog)
        {
            clearServiceRunBeforeProgramming();
            clearServiceRunAfterProgramming();
            int rowCount = ui->tableWidget_afterflashing->rowCount();
            for (int i = 0; i < rowCount; i++)
            {
                auto widget1 = ui->tableWidget_afterflashing->item(i, 0);
                auto widget2 = ui->tableWidget_afterflashing->item(i, 1);
                auto widget3 = ui->tableWidget_afterflashing->item(i, 2);
                auto widget4 = ui->tableWidget_afterflashing->item(i, 3);
                QByteArray tmpArray = hexStringToByteArray(widget3->text());
                QByteArray tmpArray1 = hexStringToByteArray(widget4->text());
                addServiceRunAfterProgramming(widget1->text().toUtf8().data(), widget2->text().toUInt(nullptr, 16), tmpArray.data(), tmpArray.size(), tmpArray1.data(), tmpArray1.size());
            }

            rowCount = ui->tableWidget_beforeflashing->rowCount();
            for (int i = 0; i < rowCount; i++)
            {
                auto widget1 = ui->tableWidget_beforeflashing->item(i, 0);
                auto widget2 = ui->tableWidget_beforeflashing->item(i, 1);
                auto widget3 = ui->tableWidget_beforeflashing->item(i, 2);
                auto widget4 = ui->tableWidget_beforeflashing->item(i, 3);
                QByteArray tmpArray = hexStringToByteArray(widget3->text());
                QByteArray tmpArray1 = hexStringToByteArray(widget4->text());
                addServiceRunBeforeProgramming(widget1->text().toUtf8().data(), widget2->text().toUInt(nullptr, 16), tmpArray.data(), tmpArray.size(), tmpArray1.data(), tmpArray1.size());
            }
        }
        else
        {
            clearServiceRunAfterThisFile(m_handle);
            clearServiceRunBeforeThisFile(m_handle);
            int rowCount = ui->tableWidget_afterflashing->rowCount();
            for (int i = 0; i < rowCount; i++)
            {
                auto widget1 = ui->tableWidget_afterflashing->item(i, 0);
                auto widget2 = ui->tableWidget_afterflashing->item(i, 1);
                auto widget3 = ui->tableWidget_afterflashing->item(i, 2);
                auto widget4 = ui->tableWidget_afterflashing->item(i, 3);
                QByteArray tmpArray = hexStringToByteArray(widget3->text());
                QByteArray tmpArray1 = hexStringToByteArray(widget4->text());
                addServiceRunAfterThisFile(m_handle, widget1->text().toUtf8().data(), widget2->text().toUInt(nullptr, 16), tmpArray.data(), tmpArray.size(), tmpArray1.data(), tmpArray1.size());
            }

            rowCount = ui->tableWidget_beforeflashing->rowCount();
            for (int i = 0; i < rowCount; i++)
            {
                auto widget1 = ui->tableWidget_beforeflashing->item(i, 0);
                auto widget2 = ui->tableWidget_beforeflashing->item(i, 1);
                auto widget3 = ui->tableWidget_beforeflashing->item(i, 2);
                auto widget4 = ui->tableWidget_beforeflashing->item(i, 3);
                QByteArray tmpArray = hexStringToByteArray(widget3->text());
                QByteArray tmpArray1 = hexStringToByteArray(widget4->text());
                qDebug() << addServiceRunBeforeThisFile(m_handle, widget1->text().toUtf8().data(), widget2->text().toUInt(nullptr, 16), tmpArray.data(), tmpArray.size(), tmpArray1.data(), tmpArray1.size());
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

void FlashingFileConfigDialog::initTablewidget()
{
    UserDefineService serviceFlush[32];
    int realLength;
    if (m_widgetType == FlushConfigWidgetType::FlushConfigDialog)
    {
        if (!getServiceRunAfterProgramming(serviceFlush, 32, &realLength))
        {
            for (int i = 0; i < realLength; i++)
            {
                auto row = ui->tableWidget_afterflashing->rowCount();
                ui->tableWidget_afterflashing->setRowCount(row + 1);
                ui->tableWidget_afterflashing->setItem(row, 0, new QTableWidgetItem(serviceFlush[i].serviceName.data()));
                ui->tableWidget_afterflashing->setItem(row, 1, new QTableWidgetItem(QString::number(serviceFlush[i].serviceId, 16)));
                ui->tableWidget_afterflashing->setItem(row, 2, new QTableWidgetItem(byteArrayToHexString(QByteArray(serviceFlush[i].reqdata.data(), serviceFlush[i].reqdata.size()))));
                ui->tableWidget_afterflashing->setItem(row, 3, new QTableWidgetItem(byteArrayToHexString(QByteArray(serviceFlush[i].checkedRespData.data(), serviceFlush[i].checkedRespData.size()))));
            }
        }
        if (!getServiceRunBeforeProgramming(serviceFlush, 32, &realLength))
        {
            for (int i = 0; i < realLength; i++)
            {
                auto row = ui->tableWidget_beforeflashing->rowCount();
                ui->tableWidget_beforeflashing->setRowCount(row + 1);
                ui->tableWidget_beforeflashing->setItem(row, 0, new QTableWidgetItem(serviceFlush[i].serviceName.data()));
                ui->tableWidget_beforeflashing->setItem(row, 1, new QTableWidgetItem(QString::number(serviceFlush[i].serviceId, 16)));
                ui->tableWidget_beforeflashing->setItem(row, 2, new QTableWidgetItem(byteArrayToHexString(QByteArray(serviceFlush[i].reqdata.data(), serviceFlush[i].reqdata.size()))));
                ui->tableWidget_beforeflashing->setItem(row, 3, new QTableWidgetItem(byteArrayToHexString(QByteArray(serviceFlush[i].checkedRespData.data(), serviceFlush[i].checkedRespData.size()))));
            }
        }
    }
    else
    {
        if (!getServiceRunAfterThisFile(m_handle, serviceFlush, 32, &realLength))
        {
            for (int i = 0; i < realLength; i++)
            {
                auto row = ui->tableWidget_afterflashing->rowCount();
                ui->tableWidget_afterflashing->setRowCount(row + 1);
                ui->tableWidget_afterflashing->setItem(row, 0, new QTableWidgetItem(serviceFlush[i].serviceName.data()));
                ui->tableWidget_afterflashing->setItem(row, 1, new QTableWidgetItem(QString::number(serviceFlush[i].serviceId, 16)));
                ui->tableWidget_afterflashing->setItem(row, 2, new QTableWidgetItem(byteArrayToHexString(QByteArray(serviceFlush[i].reqdata.data(), serviceFlush[i].reqdata.size()))));
                ui->tableWidget_afterflashing->setItem(row, 3, new QTableWidgetItem(byteArrayToHexString(QByteArray(serviceFlush[i].checkedRespData.data(), serviceFlush[i].checkedRespData.size()))));
            }
        }
        if (!getServiceRunBeforeThisFile(m_handle, serviceFlush, 32, &realLength))
        {
            for (int i = 0; i < realLength; i++)
            {
                auto row = ui->tableWidget_beforeflashing->rowCount();
                ui->tableWidget_beforeflashing->setRowCount(row + 1);
                ui->tableWidget_beforeflashing->setItem(row, 0, new QTableWidgetItem(serviceFlush[i].serviceName.data()));
                ui->tableWidget_beforeflashing->setItem(row, 1, new QTableWidgetItem(QString::number(serviceFlush[i].serviceId, 16)));
                ui->tableWidget_beforeflashing->setItem(row, 2, new QTableWidgetItem(byteArrayToHexString(QByteArray(serviceFlush[i].reqdata.data(), serviceFlush[i].reqdata.size()))));
                ui->tableWidget_beforeflashing->setItem(row, 3, new QTableWidgetItem(byteArrayToHexString(QByteArray(serviceFlush[i].checkedRespData.data(), serviceFlush[i].checkedRespData.size()))));
            }
        }
    }
}
