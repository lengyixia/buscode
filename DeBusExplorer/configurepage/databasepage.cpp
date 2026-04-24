#include "databasepage.h"
#include "ui_databasepage.h"
#include "projectobject.h"
#include "databaseloadrow.h"
#include "appmessagebox.h"
#include "arxmlfiledialog.h"
#include "etharxmlserviceinfo.h"
#include "bscore.h"
#include "lasaLog.h"
#include "devicelinkmanager.h"

QStringList DatabasePage::arxmlFileList;
DatabasePage::DatabasePage(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::DatabasePage)
{
    ui->setupUi(this);
    setWindowFlags((windowFlags() | Qt::Drawer) & ~Qt::WindowContextHelpButtonHint);

    //    setWindowFlags(windowFlags()|Qt::WindowStaysOnTopHint);
    ProjectObject &obj = AppSingleton<ProjectObject>::instance();
    connect(&obj,&ProjectObject::canNumChange,this,&DatabasePage::onCanNumChange);
    connect(&obj,&ProjectObject::linNumChange,this,&DatabasePage::onLinNumChange);
    connect(&obj,&ProjectObject::fxrNumChange,this,&DatabasePage::onFxrNumChange);
    connect(&obj, &ProjectObject::a2bNumChange, this, &DatabasePage::onA2BNumChange);
    m_arxmlFileModel = new QStringListModel(this);
    ui->listView->setModel(m_arxmlFileModel);
    ui->listView->setEditTriggers(QAbstractItemView::NoEditTriggers);

    //ethernet暂时不需要绑定数据库
    //    connect(&obj,&ProjectObject::ethNumChange,this,&DatabasePage::onEthNumChange);

    //初始化数量
    onCanNumChange(obj.getChannelNum(CAN));
    onLinNumChange(obj.getChannelNum(LIN));
    onFxrNumChange(obj.getChannelNum(FLEXRAY));
    auto& arxmlInfo=AppSingleton<ArxmlServiceInfo>::instance();
    connect(&arxmlInfo,&ArxmlServiceInfo::arxmlFileUpdate,[this](){
        doUpgradeList(DatabasePage::arxmlFileList);
    });

    QTimer::singleShot(50,this,[&]()
    {
        connect(&AppSingleton<BsCore>::instance(),&BsCore::sigLoadDb,this,&DatabasePage::onLoadOneRowDb);
    });
    auto &deviceLinkManager = AppSingleton<DeviceLinkManager>::instance();
    connect(&deviceLinkManager, &DeviceLinkManager::channelUnloadDataBase, this, [&](const QMap<QString, MappingPara>& para){
        QMap<QString, QString> databaseMapping;
        for (auto &loadRow: m_dbLoadRowList)
        {
            auto namePair = loadRow->getRowData();
            QString vChnName = namePair.first;
            QString databasePath = namePair.second;
            if (para.contains(vChnName))
            {
                auto mappingPara = para[vChnName];
                databaseMapping.insert(mappingPara.newChn, databasePath);
                loadRow->unloadDbFile(mappingPara.oldChn);
            }
        }
        for (auto &loadRow: m_dbLoadRowList)
        {
            auto namePair = loadRow->getRowData();
            QString vChnName = namePair.first;
            QString databasePath = namePair.second;
            if (para.contains(vChnName))
            {
                auto mappingPara = para[vChnName];
                if (databasePath.isEmpty())
                {
                    if (databaseMapping.contains(mappingPara.newChn))
                    {
                        loadRow->loadDbFile(mappingPara.newChn, databaseMapping[mappingPara.newChn]);
                    }
                }
                else
                {
                    loadRow->loadDbFile(mappingPara.newChn, databasePath);
                }
            }
        }
    });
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
            dbRow->loadDbFile(pathMap[vName],true);
        }
    }
}

void DatabasePage::resetArxmlFilePath(const QMap<QString, QString> &pathMap)
{
    for(auto &dbRow:m_dbLoadRowList)
    {
        auto [vName,path]=dbRow->getRowData();
        if(!path.isEmpty())
        {
            dbRow->unloadDbFile();
        }
        if(pathMap.contains(vName))
        {
            if(pathMap[vName].isEmpty())
                continue;
            dbRow->loadDbFile(pathMap[vName],true);
        }
    }
}

void DatabasePage::onLoadOneRowDb(const QString &channelName, const QString dbFullName,bool &result)
{
    for(auto oneRow:m_dbLoadRowList)
    {
        if(nullptr==oneRow)
        {
            continue;
        }
        auto [vName,path] = oneRow->getRowData();
                if(vName==channelName)
        {
            if(path==dbFullName)
            {
                result=true;
                return;
            }
            oneRow->loadDbFile(dbFullName,true);
            result=true;
            return;
        }
    }
    result=false;
    return;
}

//当项目重新设置可用的CAN接口时会调用的槽函数
//界面会重新设置加载CAN数据库控件的行数
void DatabasePage::onCanNumChange(int num)
{
    setControlRowNum(CAN,ui->canLayout,"CAN",num);
}

//当项目重新设置可用的LIN接口时会调用的槽函数
//界面会重新设置加载LIN数据库控件的行数
void DatabasePage::onLinNumChange(int num)
{
    setControlRowNum(LIN,ui->linLayout,"LIN",num);
}

//当项目重新设置可用的FlexRay接口时会调用的槽函数
//界面会重新设置加载FlexRay数据库控件的行数
void DatabasePage::onFxrNumChange(int num)
{
    setControlRowNum(FLEXRAY,ui->flexrayLayout,"FlexRay",num);
}

void DatabasePage::onA2BNumChange(int num)
{
    setControlRowNum(A2B, ui->a2bLayout, "A2B", num);
}

//关闭窗口
void DatabasePage::on_closeBtn_clicked()
{
    close();
}

void DatabasePage::clearAllPathDisp()
{
    for(auto& p:m_dbLoadRowList)
        p->clearPathDisp();
}

void DatabasePage::setArxmlFileList(QStringList &klist)
{
    arxmlFileList=klist;
}

//传入协议类型前缀(如CAN、LIN等)和接口数量
//将加载数据库控件的行数增加或缩减至该数量
void DatabasePage::setControlRowNum(ChannelType type, QVBoxLayout *layout, const QString &prefix, int num)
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

void DatabasePage::on_loadArxmlBt_clicked()
{
    auto &dialog = AppSingleton<ArxmlFileDialog>::instance();
    dialog.exec();
    dialog.raise();
    dialog.activateWindow();
    return;
}

void DatabasePage::doUpgradeList(const QStringList &list)
{
    arxmlFileList=list;
    m_arxmlFileModel->setStringList(arxmlFileList);
}

void DatabasePage::showEvent(QShowEvent *e)
{
    m_arxmlFileModel->setStringList(arxmlFileList);
    return QDialog::showEvent(e);
}
