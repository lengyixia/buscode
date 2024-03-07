#include "customsevice.h"
#include "ui_customsevice.h"

CustomSevice::CustomSevice(ModelItem *info, QWidget *parent)
    : QWidget(parent),ServiceBase(info)
    , ui(new Ui::CustomSevice)
{
    ui->setupUi(this);
}

CustomSevice::~CustomSevice()
{
    delete ui;
}
