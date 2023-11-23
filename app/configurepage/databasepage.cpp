#include "databasepage.h"
#include "ui_databasepage.h"
#include "projectobject.h"
#include "databaseloadrow.h"
#include "databasemanager.h"
#include <QMessageBox>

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
            DatabaseLoadRow *r = new DatabaseLoadRow(Channel(Channel::CanChannel,QString("CAN-%1").arg(i+1)),this);
            ui->canLayout->addWidget(r);
            m_dbLoadRowList.append(r);
        }
    }
    else
    {
        while( (count = ui->canLayout->count()) != num)
        {
            QLayoutItem *item = ui->canLayout->itemAt(count-1);
            ui->canLayout->removeItem(item);

            DatabaseLoadRow *r = static_cast<DatabaseLoadRow*>(item->widget());
            m_dbLoadRowList.removeOne(r);
            delete r;
        }
    }
}

void DatabasePage::onLinNumChange(int num)
{

}

void DatabasePage::on_buttonBox_accepted()
{
    DataBaseManager &dbManager = AppSingleton<DataBaseManager>::instance();
    bool flag = true;
    for(int i =0;i<m_dbLoadRowList.size();++i)
    {
        QPair<QString,QString> rd = m_dbLoadRowList[i]->getRowData();
        const QString chnName = rd.first;
        const QString path = rd.second;
        if(chnName.contains("CAN"))
        {
            if(dbManager.getDbFilePath(chnName)==path) continue;
            flag = flag && dbManager.loadDatabase(Channel(Channel::CanChannel,chnName),path);
        }
    }
    close();

    if(!flag)
    {
        QMessageBox::critical(this,"Critical","An error occurred while loading database");
    }
}

void DatabasePage::on_buttonBox_rejected()
{
    close();
}
