#include "servicegroupsetting.h"
#include "ui_servicegroupsetting.h"

ServiceGroupSetting::ServiceGroupSetting(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::ServiceGroupSetting)
{
    ui->setupUi(this);
}

ServiceGroupSetting::~ServiceGroupSetting()
{
    delete ui;
}
