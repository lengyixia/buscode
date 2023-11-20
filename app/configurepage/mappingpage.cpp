#include "mappingpage.h"
#include "ui_mappingpage.h"
#include "projectobject.h"
#include "mappingloadrow.h"

MappingPage::MappingPage(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::MappingPage)
{
    ui->setupUi(this);
    setWindowFlags((windowFlags() | Qt::Drawer) & ~Qt::WindowContextHelpButtonHint);

    ProjectObject &obj = AppSingleton<ProjectObject>::instance();
    connect(&obj,&ProjectObject::canNumChange,this,&MappingPage::onCanNumChange);

    //初始化数量
    onCanNumChange(obj.getChannelNum(Channel::CanChannel));
}

MappingPage::~MappingPage()
{
    delete ui;
}

void MappingPage::onCanNumChange(int num)
{
    int count = ui->canLayout->count();
    if(num >= count)
    {
        for(int i =count;i<num;++i)
        {
            Channel chn(Channel::CanChannel,QString("CAN-%1").arg(i+1));
            ui->canLayout->addWidget(new MappingLoadRow(chn,this));
        }
    }
    else
    {
        //删除ui后，数据库位置也要同步删除
        while( (count = ui->canLayout->count()) != num)
        {
            QLayoutItem *item = ui->canLayout->itemAt(count-1);
            ui->canLayout->removeItem(item);
            item->widget()->deleteLater();
        }

        //删除数据未实现
    }
}
