#include "signallayoutsettings.h"
#include "ui_signallayoutsettings.h"

SignalLayoutSettings::SignalLayoutSettings(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::SignalLayoutSettings)
{
    ui->setupUi(this);
    setWindowTitle("Signal Layout Settings");
    initUI();
}

SignalLayoutSettings::~SignalLayoutSettings()
{
    delete ui;
}

void SignalLayoutSettings::initUI()
{
    ui->tableWidget->setRowCount(8);
    ui->tableWidget->setColumnCount(8);

    QStringList horizontalLabels;
    for (int i = 0; i < 8; ++i) {
        horizontalLabels << QString::number(i);
    }
    ui->tableWidget->setHorizontalHeaderLabels(horizontalLabels);

    QStringList verticalLabels;
    for (int i = 0; i < 8; ++i) {
        verticalLabels << QString::number(i);
    }
    ui->tableWidget->setVerticalHeaderLabels(verticalLabels);

    ui->tableWidget->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    ui->tableWidget->verticalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    ui->tableWidget->setEditTriggers(QAbstractItemView::NoEditTriggers);

    int index = 0;
    for (int row = 0; row < 8; ++row)
    {
        for (int col = 7; col >= 0; --col) {
            QTableWidgetItem* item = new QTableWidgetItem(QString::number(index++));
            item->setTextAlignment(Qt::AlignCenter);
            ui->tableWidget->setItem(row, col, item);
        }
    }
}
