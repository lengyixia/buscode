#include "databasepage.h"
#include "ui_databasepage.h"
#include "projectobject.h"
#include "databaseloadrow.h"
#include "databasemanager.h"
#include "appmessagebox.h"

DatabasePage::DatabasePage(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::DatabasePage)
{
    ui->setupUi(this);
    setWindowFlags((windowFlags() | Qt::Drawer) & ~Qt::WindowContextHelpButtonHint);

    ProjectObject &obj = AppSingleton<ProjectObject>::instance();
    connect(&obj,&ProjectObject::canNumChange,this,&DatabasePage::onCanNumChange);
    connect(&obj,&ProjectObject::linNumChange,this,&DatabasePage::onLinNumChange);
    connect(&obj,&ProjectObject::fxrNumChange,this,&DatabasePage::onFxrNumChange);
    connect(&obj,&ProjectObject::ethNumChange,this,&DatabasePage::onEthNumChange);

    //初始化数量
    onCanNumChange(obj.getChannelNum(Channel::CanChannel));
    onLinNumChange(obj.getChannelNum(Channel::LinChannel));
    onFxrNumChange(obj.getChannelNum(Channel::FxrChannel));
    onEthNumChange(obj.getChannelNum(Channel::EthChannel));
}

DatabasePage::~DatabasePage()
{
    delete ui;
}

void DatabasePage::resetDbFilePath(const QMap<QString, QString> &pathMap)
{
    bool flag = true;
    for(auto &dbRow : m_dbLoadRowList)
    {
        auto [vName,path] = dbRow->getRowData();
        if(!path.isEmpty())
        {
            dbRow->unloadDbFile();
        }
        if(pathMap.contains(vName))
        {
            if(pathMap[vName].isEmpty())
            {
                flag = false;
                continue;
            }
            flag = dbRow->loadDbFile(pathMap[vName]) && flag;
        }
    }

    if(!flag)
    {
        AppMessageBox::critical(nullptr,tr("Database Load Error"),tr("An error occurred while loading database."));
    }
}

void DatabasePage::onCanNumChange(int num)
{
    setControlRowNum(Channel::CanChannel,ui->canLayout,"CAN",num);
}

void DatabasePage::onLinNumChange(int num)
{
    setControlRowNum(Channel::LinChannel,ui->linLayout,"LIN",num);
}

void DatabasePage::onFxrNumChange(int num)
{
    setControlRowNum(Channel::FxrChannel,ui->flexrayLayout,"FlexRay",num);
}

void DatabasePage::onEthNumChange(int num)
{
    setControlRowNum(Channel::EthChannel,ui->ethernetLayout,"Ethernet",num);
}

//void DatabasePage::on_ok_clicked()
//{
//    DataBaseManager &dbManager = AppSingleton<DataBaseManager>::instance();
//    bool flag = true;
//    for(int i =0;i<m_dbLoadRowList.size();++i)
//    {
//        QPair<QString,QString> rd = m_dbLoadRowList[i]->getRowData();
//        const QString &chnName = rd.first;
//        const QString &path = rd.second;

//        if(dbManager.getDbFilePath(chnName)==path) continue;
//        Channel::ChannelType type = Channel::getTypeByStr(chnName);
//        if(!dbManager.loadDatabase(Channel(type,chnName),path))
//        {
//            flag = false;
//        }
//    }
//    close();

//    if(!flag)
//    {
//        AppMessageBox::critical(this,tr("Database Load Error"),tr("An error occurred while loading database."));
//    }
//}

void DatabasePage::on_closeBtn_clicked()
{
    close();
}

void DatabasePage::setControlRowNum(Channel::ChannelType type, QVBoxLayout *layout, const QString &prefix, int num)
{
    int count = layout->count();
    if(num >= count)
    {
        for(int i =count;i<num;++i)
        {
            const QString chnName = QString("%1-%2").arg(prefix).arg(i+1);
            DatabaseLoadRow *r = new DatabaseLoadRow(Channel(type,chnName),this);
            layout->addWidget(r);
            m_dbLoadRowList.append(r);
        }
    }
    else
    {
        while( (count = layout->count()) != num)
        {
            QLayoutItem *item = layout->itemAt(count-1);
            layout->removeItem(item);

            DatabaseLoadRow *r = static_cast<DatabaseLoadRow*>(item->widget());
            m_dbLoadRowList.removeOne(r);
            delete r;
        }
    }
}
