#include "ParameterWidget.h"
#include "ui_ParameterWidget.h"

ParameterWidget::ParameterWidget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::ParameterWidget)
{
    ui->setupUi(this);
    ui->tableWidget_eventSetting->horizontalHeader()->setSectionResizeMode(QHeaderView::ResizeToContents);
    ui->tableWidget_daqInformation->horizontalHeader()->setSectionResizeMode(QHeaderView::ResizeToContents);
    ui->tableWidget_commandList->horizontalHeader()->setSectionResizeMode(QHeaderView::ResizeToContents);
}

ParameterWidget::~ParameterWidget()
{
    delete ui;
}
