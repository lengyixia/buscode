#include "busyindicator.h"
#include "ui_busyindicator.h"

BusyIndicator::BusyIndicator(const QString &display, QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::BusyIndicator)
{
    ui->setupUi(this);
    ui->indicator->setAnimationDelay(50);
    ui->label->setText(display);
    ui->indicator->startAnimation();
}

BusyIndicator::~BusyIndicator()
{
    ui->indicator->stopAnimation();
    delete ui;
}
