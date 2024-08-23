#include "MCWidget.h"
#include "ui_MCWidget.h"
#include"lasaLog.h"
#include<QDragEnterEvent>

MCWidget::MCWidget(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::MCWidget)
{
    ui->setupUi(this);
    setAcceptDrops(true);
    ui->tabWidget->setAcceptDrops(true);
    ui->tab->setAcceptDrops(true);
    ui->tab_2->setAcceptDrops(true);
}

MCWidget::~MCWidget()
{
    delete ui;
}

