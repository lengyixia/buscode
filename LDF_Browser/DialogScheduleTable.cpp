#include "DialogScheduleTable.h"
#include "ui_DialogScheduleTable.h"

DialogScheduleTable::DialogScheduleTable(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::DialogScheduleTable)
{
    ui->setupUi(this);
}

DialogScheduleTable::~DialogScheduleTable()
{
    delete ui;
}
