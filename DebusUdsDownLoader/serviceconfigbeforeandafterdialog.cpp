#include "serviceconfigbeforeandafterdialog.h"
#include "ui_serviceconfigbeforeandafterdialog.h"
#include "debusudsdownloaderlib.h"
#include "udsdownloaderdefine.h"

// 手动将16进制字符串转为QByteArray
QByteArray hexStringToByteArray(const QString &hexStr);
QString byteArrayToHexString(const QByteArray &byteArray, bool uppercase = true, const QString &separator = "");

ServiceConfigBeforeAndAfterdialog::ServiceConfigBeforeAndAfterdialog(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::ServiceConfigBeforeAndAfterdialog)
{
    ui->setupUi(this);
    setWindowTitle("FlushConfig");
    initTablewidget();
}

ServiceConfigBeforeAndAfterdialog::~ServiceConfigBeforeAndAfterdialog()
{
    delete ui;
}

void ServiceConfigBeforeAndAfterdialog::on_toolButton_bAddServiec_clicked()
{
    addServiceOnTablewidget(ui->tableWidget_beforeflashing);
}

void ServiceConfigBeforeAndAfterdialog::on_toolButton_bDeleteService_clicked()
{
    delServiceOnTablewidget(ui->tableWidget_beforeflashing);
}

void ServiceConfigBeforeAndAfterdialog::on_toolButton_bUpperService_clicked()
{
    upperServiceOnTablewidget(ui->tableWidget_beforeflashing);
}

void ServiceConfigBeforeAndAfterdialog::on_toolButton_aAddService_clicked()
{
    addServiceOnTablewidget(ui->tableWidget_afterflashing);
}

void ServiceConfigBeforeAndAfterdialog::on_toolButton_aDeleteService_clicked()
{
    delServiceOnTablewidget(ui->tableWidget_afterflashing);
}

void ServiceConfigBeforeAndAfterdialog::on_toolButton_aUpperService_clicked()
{
    upperServiceOnTablewidget(ui->tableWidget_afterflashing);
}

void ServiceConfigBeforeAndAfterdialog::addServiceOnTablewidget(QTableWidget *widget)
{
    auto row = widget->rowCount();
    widget->setRowCount(row + 1);
    widget->setItem(row, 0, new QTableWidgetItem(""));
    widget->setItem(row, 1, new QTableWidgetItem(""));
    widget->setItem(row, 2, new QTableWidgetItem(""));
    widget->setItem(row, 3, new QTableWidgetItem(""));
}

void ServiceConfigBeforeAndAfterdialog::delServiceOnTablewidget(QTableWidget *widget)
{
    auto selRows = widget->selectedItems();
    if (selRows.size() < 1) return;
    auto selRow = selRows[0]->row();
    widget->removeRow(selRow);
}

void ServiceConfigBeforeAndAfterdialog::upperServiceOnTablewidget(QTableWidget *widget)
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

void ServiceConfigBeforeAndAfterdialog::initTablewidget()
{
    DyUdsDownloadLib::UserDefinedServiceInfo serviceFlush[32];
    int realLength;
    if (!getServiceRunAfterProgramming(serviceFlush, 32, &realLength))
    {
        for (int i = 0; i < realLength; i++)
        {
            auto row = ui->tableWidget_afterflashing->rowCount();
            ui->tableWidget_afterflashing->setRowCount(row + 1);
            ui->tableWidget_afterflashing->setItem(row, 0, new QTableWidgetItem(serviceFlush[i].name));
            ui->tableWidget_afterflashing->setItem(row, 1, new QTableWidgetItem(QString::number(serviceFlush[i].serviceId, 16)));
            ui->tableWidget_afterflashing->setItem(row, 2, new QTableWidgetItem(byteArrayToHexString(QByteArray(serviceFlush[i].reqData, serviceFlush[i].reqDataLen))));
            ui->tableWidget_afterflashing->setItem(row, 3, new QTableWidgetItem(byteArrayToHexString(QByteArray(serviceFlush[i].checkedRespData, serviceFlush[i].checkedRespDataLen))));
        }
    }
    if (!getServiceRunBeforeProgramming(serviceFlush, 32, &realLength))
    {
        for (int i = 0; i < realLength; i++)
        {
            auto row = ui->tableWidget_beforeflashing->rowCount();
            ui->tableWidget_beforeflashing->setRowCount(row + 1);
            ui->tableWidget_beforeflashing->setItem(row, 0, new QTableWidgetItem(serviceFlush[i].name));
            ui->tableWidget_beforeflashing->setItem(row, 1, new QTableWidgetItem(QString::number(serviceFlush[i].serviceId, 16)));
            ui->tableWidget_beforeflashing->setItem(row, 2, new QTableWidgetItem(byteArrayToHexString(QByteArray(serviceFlush[i].reqData, serviceFlush[i].reqDataLen))));
            ui->tableWidget_beforeflashing->setItem(row, 3, new QTableWidgetItem(byteArrayToHexString(QByteArray(serviceFlush[i].checkedRespData, serviceFlush[i].checkedRespDataLen))));
        }
    }
}
