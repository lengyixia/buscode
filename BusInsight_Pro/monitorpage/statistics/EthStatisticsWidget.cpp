#include "EthStatisticsWidget.h"
#include "ui_EthStatisticsWidget.h"

EthStatisticsWidget::EthStatisticsWidget(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::EthStatisticsWidget)
{
    ui->setupUi(this);
}

EthStatisticsWidget::~EthStatisticsWidget()
{
    delete ui;
}
