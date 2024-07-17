#include "thermometer.h"
#include "ui_thermometer.h"

Thermometer::Thermometer(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::Thermometer)
{
    ui->setupUi(this);
}

Thermometer::~Thermometer()
{
    delete ui;
}
