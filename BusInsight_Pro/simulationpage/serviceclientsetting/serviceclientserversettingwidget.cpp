#include "serviceclientserversettingwidget.h"
#include "ui_serviceclientserversettingwidget.h"

ServiceClientServerSettingWidget::ServiceClientServerSettingWidget(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::ServiceClientServerSettingWidget)
{
    ui->setupUi(this);
}

ServiceClientServerSettingWidget::~ServiceClientServerSettingWidget()
{
    delete ui;
}
