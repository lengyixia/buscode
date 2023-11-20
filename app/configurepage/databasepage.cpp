#include "databasepage.h"
#include "ui_databasepage.h"
#include "projectobject.h"
#include "databaseloadrow.h"

DatabasePage::DatabasePage(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::DatabasePage)
{
    ui->setupUi(this);
    setWindowFlags((windowFlags() | Qt::Drawer) & ~Qt::WindowContextHelpButtonHint);

    ProjectObject &obj = AppSingleton<ProjectObject>::instance();
    connect(&obj,&ProjectObject::canNumChange,this,&DatabasePage::onCanNumChange);
    connect(&obj,&ProjectObject::linNumChange,this,&DatabasePage::onLinNumChange);

    //初始化数量
    onCanNumChange(obj.getChannelNum(Channel::CanChannel));
}

DatabasePage::~DatabasePage()
{
    delete ui;
}

void DatabasePage::onCanNumChange(int num)
{
    int count = ui->canLayout->count();
    if(num >= count)
    {
        for(int i =count;i<num;++i)
        {
            ui->canLayout->addWidget(new DatabaseLoadRow(Channel(Channel::CanChannel,QString("CAN-%1").arg(i+1)),this));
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

void DatabasePage::onLinNumChange(int num)
{

}


