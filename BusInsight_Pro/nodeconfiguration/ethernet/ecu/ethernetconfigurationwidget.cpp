#include "ethernetconfigurationwidget.h"
#include "ui_ethernetconfigurationwidget.h"

EthernetConfigurationWidget::EthernetConfigurationWidget(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::EthernetConfigurationWidget)
{
    ui->setupUi(this);
}

EthernetConfigurationWidget::~EthernetConfigurationWidget()
{
    delete ui;
}
