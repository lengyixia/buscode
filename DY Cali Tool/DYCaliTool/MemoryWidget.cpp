#include "MemoryWidget.h"
#include "ui_MemoryWidget.h"

MemoryWidget::MemoryWidget(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::MemoryWidget)
{
    ui->setupUi(this);
}

MemoryWidget::~MemoryWidget()
{
    delete ui;
}
