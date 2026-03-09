#include "analogoutparmo.h"
#include "ui_analogoutparmo.h"

AnalogoutParmo::AnalogoutParmo(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::AnalogoutParmo)
{
    ui->setupUi(this);
}

AnalogoutParmo::~AnalogoutParmo()
{
    delete ui;
}

void AnalogoutParmo::on_cb_ch0mode_currentIndexChanged(int index)
{
    ui->stackedWidget->setCurrentIndex(index);
}

void AnalogoutParmo::on_cb_ch1mode_currentIndexChanged(int index)
{
    ui->stackedWidget_2->setCurrentIndex(index);
}
