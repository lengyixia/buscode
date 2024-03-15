#include "Service_24.h"
#include "ui_service_24.h"

Service_24::Service_24(ModelItem *item, QWidget *parent)
    : ServiceBase(item,parent)
    , ui(new Ui::Service_24)
{
    ui->setupUi(this);
    ui->leDataIdentifier0x24->setText(item->userDefineData.toHex(' '));

    //初始化用户数据

    connect(ui->launch,&QPushButton::clicked,this,&ServiceBase::launch);
    ui->serviceName->setText(item->Name);
    connect(ui->serviceName,&QLineEdit::editingFinished,this,&ServiceBase::setName);

    ui->isFunctionalRequest->setChecked(item->isFunctionalRequest);
    connect(ui->isFunctionalRequest,&QRadioButton::toggled,this,&ServiceBase::setIsFunctional);
}

Service_24::~Service_24()
{
    delete ui;
}

void Service_24::on_leDataIdentifier0x24_editingFinished()
{
    QByteArray data=QByteArray::fromHex(ui->leDataIdentifier0x24->text().trimmed().toLatin1());
    if(data.size()<2)
        data.prepend((char)0x00);
    setUserDefineDataArray(data.left(2));
}

