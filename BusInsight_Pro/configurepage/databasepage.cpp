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

/// @date: 2024.04.26 change by whm
/// @brief:加载项目时才会调用，传入项目文件中保存的数据库加载情况
/// 卸载当前所有的数据库，并加载项目文件中的数据库
void DatabasePage::resetDbFilePath(const QMap<QString, QString> &pathMap)
{
    // bool flag = true;
    // for(auto &dbRow : m_dbLoadRowList)
    // {
    //     auto [vName,path] = dbRow->getRowData();
    //     if(!path.isEmpty())
    //     {
    //         dbRow->unloadDbFile();
    //     }
    //     if(pathMap.contains(vName))
    //     {
    //         if(pathMap[vName].isEmpty())
    //         {
    //             flag = false;
    //             continue;
    //         }
    //         flag = dbRow->loadDbFile(pathMap[vName]) && flag;
    //     }
    // }

    // if(!flag)
    // {
    //     AppMessageBox::critical(nullptr,tr("Database Load Error"),tr("An error occurred while loading database."));
    // }
    //mahg 改为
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
                    continue;
                }
                dbRow->loadDbFile(pathMap[vName]);
            }
        }
}

//当项目重新设置可用的CAN接口时会调用的槽函数
//界面会重新设置加载CAN数据库控件的行数
void DatabasePage::onCanNumChange(int num)
{
    setControlRowNum(Channel::CanChannel,ui->canLayout,"CAN",num);
}

//当项目重新设置可用的LIN接口时会调用的槽函数
//界面会重新设置加载LIN数据库控件的行数
void DatabasePage::onLinNumChange(int num)
{
    setControlRowNum(Channel::LinChannel,ui->linLayout,"LIN",num);
}

//当项目重新设置可用的FlexRay接口时会调用的槽函数
//界面会重新设置加载FlexRay数据库控件的行数
void DatabasePage::onFxrNumChange(int num)
{
    setControlRowNum(Channel::FxrChannel,ui->flexrayLayout,"FlexRay",num);
}

//当项目重新设置可用的Ethernet接口时会调用的槽函数
//界面会重新设置加载Ethernet数据库控件的行数
void DatabasePage::onEthNumChange(int num)
{
    setControlRowNum(Channel::EthChannel,ui->ethernetLayout,"Ethernet",num);
}

//关闭窗口
void DatabasePage::on_closeBtn_clicked()
{
    close();
}

//传入协议类型前缀(如CAN、LIN等)和接口数量
//将加载数据库控件的行数增加或缩减至该数量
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
