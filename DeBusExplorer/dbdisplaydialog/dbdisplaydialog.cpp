#include "dbdisplaydialog.h"
#include "ui_dbdisplaydialog.h"
#include "appmessagebox.h"
#include "projectsavehelper.h"
#include "krecursivefilterproxymodel.h"
#include "databasemanager.h"
#include "projectobject.h"
#include "configvectorsizedialog.h"
#include "etharxmlserviceinfo.h"
#include "utils.h"
#include "bscore.h"
#include "Debus_Someip.h"
#include "someiphelp.h"
#include <QStandardItemModel>
#include "projectsavehelper.h"
#include "mainwindow.h"

#define SOMEIP_ITEMTYPE Qt::UserRole + 5 // 标识SOMEIP信号有关节点类型interface、instance、file
#define RESTORE_ITEMPATH Qt::UserRole + 8
#define RESTORE_INTERFACENAME Qt::UserRole + 7
#define RESTORE_CPPSTRUCT Qt::UserRole + 9 // 标识该节点通过枚举值存储cpp结构体

Q_DECLARE_METATYPE(std::shared_ptr<Cpp>)

enum SOMEIP_ITEMTYPE_ENUM
{
    FILE_ITEM=1, INTERFACE_ITEM, INSTANCE_ITEM, FIELD_ITEM, VECTORSIZE_ITEM
};
DbDisplayDialog::DbDisplayDialog(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::DbDisplayDialog)
    , m_model(nullptr)
    , m_sortModel(nullptr)
{
    ui->setupUi(this);

    setWindowFlag(Qt::Drawer);
    ui->treeView->header()->setSortIndicator(0, Qt::AscendingOrder);
    ui->treeView->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->treeView->setUniformRowHeights(true);

    m_model = new QStandardItemModel(ui->treeView);
    m_model->setHorizontalHeaderLabels(QStringList()<<tr("Name")<<tr("Tx Node")<<tr("Id")<<tr("Comment"));
    m_sortModel = new Utils::KRecursiveFilterProxyModel(this);


    connect(ui->okBtn,&QPushButton::clicked,this,&QDialog::accept);
    connect(ui->cancelBtn,&QPushButton::clicked,this,&QDialog::reject);
    connect(&AppSingleton<DataBaseManager>::instance(),&DataBaseManager::networkDbUpdated,this,&DbDisplayDialog::onDatabaseUpdate);
    connect(&AppSingleton<DataBaseManager>::instance(),&DataBaseManager::networkArxmlUpdated,this,&DbDisplayDialog::onDatabaseUpdate);
    connect(&AppSingleton<ArxmlServiceInfo>::instance(), &ArxmlServiceInfo::arxmlFileUpdate, this, &DbDisplayDialog::onDatabaseUpdate);
    connect(&AppSingleton<BsCore>::instance(),&BsCore::sigSysVarUpdated,this,&DbDisplayDialog::onDatabaseUpdate);
}

DbDisplayDialog::~DbDisplayDialog()
{
    delete ui;
}

void DbDisplayDialog::resetNeedUpdate()
{
    m_needUpdate=true;
}

int DbDisplayDialog::exec()
{
    bool isNeedReFilter=false;
    if(m_needUpdate)
    {
        m_model->clear();
        m_sortModel->invalidate();
        ui->lineEdit->clear();
        auto ret=buildModels();
        if (AppSingleton<ArxmlServiceInfo>::instance().getFileListLoaded().isEmpty())
        {
            if(ret.size()==1)
            {
                auto s=ret.begin().value();
                if(s!=Loaded)
                {
                    if(s==NotLoad&&AppSingleton<BsCore>::instance().m_sysVarList.isEmpty())
                    {
                        ButtonNames list;
                        list<<qMakePair(QString("Yes"),ButtonValue::Yes)<<qMakePair(QString("No"),ButtonValue::No);
                        ButtonValue ret = AppMessageBox::information(this,tr("Tip"),tr("You should load a database before using this feature.Do you want to load database file?"),list);
                        if(ret==ButtonValue::Yes)
                        {
                            AppSingleton<ProjectSaveHelper>::instance().getMainwindow()->quickShowDbWindow();
                        }
                    }
                    else{
                        ButtonNames list;
                        list<<qMakePair(QString("Ok"),ButtonValue::Ok);
                        AppMessageBox::information(this,tr("Tip"),tr("The database is loading,please wait for a few seconds."),list);
                    }
                    return QDialog::Rejected;
                }
            }
            else
            {
                if(ret.size()>1)
                {
                 DataBaseLoadState st=NotLoad;
                 DataBaseLoadState st2=NotLoad;
                 for(auto& sss:ret)
                 {
                     if(sss>st)
                         st=sss;
                     if(sss==IsLoding) //还有数据库在加载
                        st2=IsLoding;
                 }
                 if(st==NotLoad&&AppSingleton<BsCore>::instance().m_sysVarList.isEmpty())
                 {
                     ButtonNames list;
                     list<<qMakePair(QString("Yes"),ButtonValue::Yes)<<qMakePair(QString("No"),ButtonValue::No);
                     ButtonValue ret = AppMessageBox::information(this,tr("Tip"),tr("You should load a database before using this feature.Do you want to load database file?"),list);
                     if(ret==ButtonValue::Yes)
                     {
                         AppSingleton<ProjectSaveHelper>::instance().getMainwindow()->quickShowDbWindow();

                     }
                     return Rejected;
                 }
                  if(st==IsLoding||(st==Loaded&&st2==IsLoding))
                  {
                      ButtonNames list;
                      list<<qMakePair(QString("Ok"),ButtonValue::Ok);
                      AppMessageBox::information(this,tr("Tip"),tr("The database is loading,please wait for a few seconds."),list);
                      return Rejected;
                  }
                }
            }
        }
        m_sortModel->setSourceModel(m_model);
        m_sortModel->setFilterCaseSensitivity(Qt::CaseInsensitive);
        m_sortModel->setFilterKeyColumn(-1);
        ui->treeView->setModel(m_sortModel);
        QHeaderView *header = ui->treeView->header();
        header->setSectionResizeMode(0, QHeaderView::Fixed);
        header->resizeSection(0, 300);
        for(int i =1;i<header->count();++i)
        {
            header->setSectionResizeMode(i,QHeaderView::ResizeToContents);
        }
        for(int i =0;i<m_sortModel->rowCount();++i)
        {
            ui->treeView->expand(m_sortModel->index(i,0));
        }
        ui->treeView->expandAll();
        m_needUpdate = false;
        isNeedReFilter=true;
    }
    showEsPanelSiganelDisDialog(isNeedReFilter,currentUsedType);
    return QDialog::exec();
}

void DbDisplayDialog::onDatabaseUpdate()
{
    m_needUpdate = true;
}

void DbDisplayDialog::on_lineEdit_textChanged(const QString &text)
{
   m_sortModel->setFilterFixedString(text);
    qDebug()<<"222222222222";
   ui->treeView->expandAll();
}

void DbDisplayDialog::on_treeView_doubleClicked(const QModelIndex &index)
{
    QModelIndex sourceIndex{m_sortModel->mapToSource(index)};
    if (!sourceIndex.isValid()) return;
    QStandardItem *sourceItem{static_cast<QStandardItem*>(m_model->itemFromIndex(sourceIndex))};
    auto itemtype{sourceItem->data(SOMEIP_ITEMTYPE).toUInt()};
    if(itemtype==VECTORSIZE_ITEM)
    {
        ConfigVectorSizeDialog dialog;
        int vectorSize=dialog.getSpinBoxValue();
        if(vectorSize!=-1)
        {
            qRegisterMetaType<std::shared_ptr<Cpp>>("std::shared_ptr<Cpp>");
            auto cppStruct{sourceItem->data(RESTORE_CPPSTRUCT).value<std::shared_ptr<Cpp>>()};
            if (!cppStruct) return;
            auto templateCpp{cppStruct->elementTemplate};
            while (vectorSize > cppStruct->subElements->size())
            {
                auto newEleCpp{std::make_shared<Cpp>(*templateCpp)};
                cppStruct->subElements->push_back(newEleCpp);
            }
            if (vectorSize < cppStruct->subElements->size())
            {
                cppStruct->subElements->resize(vectorSize);
            }
            auto fieldItem{findFieldItem(sourceItem)};
            clearFieldItemChilds(fieldItem);
            expandSomeIpFieldItem(fieldItem);
            updateItemVisable();
            qDebug()<<"333333333333";
            ui->treeView->expandAll();
            return;
        }
    }
    if(sourceIndex.column()!=0) return;
    if(!(sourceIndex.flags()&Qt::ItemIsEnabled))
        return;
    if(!sourceItem->hasChildren()) accept();
}

QList<Channel> DbDisplayDialog::getProtocolChannels(ChannelFlag flag)
{
    QList<Channel> chnList;
    auto &proObj = AppSingleton<ProjectObject>::instance();
    if(flag & kCanFlag)
    {
        int canNum = proObj.getChannelNum(CAN);
        for(int i =0;i<canNum;++i) {
            Channel chn(CAN,QString("CAN-%1").arg(i+1));
            chnList.append(chn);
        }
    }
    if(flag & kLinFlag)
    {
        int linNum = proObj.getChannelNum(LIN);
        for(int i =0;i<linNum;++i) {
            Channel chn(LIN,QString("LIN-%1").arg(i+1));
            chnList.append(chn);
        }
    }
    if(flag & kFxrFlag)
    {
        int fxrNum = proObj.getChannelNum(FLEXRAY);
        for(int i =0;i<fxrNum;++i) {
            Channel chn(FLEXRAY,QString("FlexRay-%1").arg(i+1));
            chnList.append(chn);
        }
    }
    if(flag & kEthFlag)
    {
        int ethNum = proObj.getChannelNum(ETHERNET);
        for(int i =0;i<ethNum;++i) {
            Channel chn(ETHERNET,QString("Ethernet-%1").arg(i+1));
            chnList.append(chn);
        }
    }
    return chnList;
}

void DbDisplayDialog::resetChnList(const QList<Channel> &chnList)
{
    bool listUpdate = false;
    if(m_chnList.size()!=chnList.size())
    {
        listUpdate = true;
    }
    else
    {
        for(int i=0;i<m_chnList.size();++i)
        {
            if(m_chnList[i]!=chnList[i])
            {
                listUpdate = true;
                break;
            }
        }
    }

    if(listUpdate) m_needUpdate = true;
    m_chnList = chnList;
}

QStandardItem *DbDisplayDialog::findFieldItem(QStandardItem *item)
{
    if (!item)
        return nullptr;

    if (item->data(SOMEIP_ITEMTYPE).toUInt() == FIELD_ITEM)
        return item;
    while (item->parent() != nullptr)
    {
        auto itemparent{item->parent()};
        if (itemparent->data(SOMEIP_ITEMTYPE).toUInt() == FIELD_ITEM)
            return itemparent;
        item = item->parent();
    }
    return nullptr;
}

QStandardItem *DbDisplayDialog::findFileItem(QStandardItem *item)
{
    if (!item)
        return nullptr;

    if (item->data(SOMEIP_ITEMTYPE).toUInt() == FILE_ITEM)
        return item;
    while (item->parent() != nullptr)
    {
        auto itemparent{item->parent()};
        if (itemparent->data(SOMEIP_ITEMTYPE).toUInt() == FILE_ITEM)
            return itemparent;
        item = item->parent();
    }
    return nullptr;
}

QStandardItem *DbDisplayDialog::findInstanceItem(QStandardItem *item)
{
    if (!item)
        return nullptr;

    if (item->data(SOMEIP_ITEMTYPE).toUInt() == INSTANCE_ITEM)
        return item;
    while (item->parent() != nullptr)
    {
        auto itemparent{item->parent()};
        if (itemparent->data(SOMEIP_ITEMTYPE).toUInt() == INSTANCE_ITEM)
            return itemparent;
        item = item->parent();
    }
    return nullptr;
}

QStandardItem *DbDisplayDialog::createNodeItemAndSetParamit(const QString &text, QList<UserRolePair> userRoles, bool setToolTips)
{
    QStandardItem *displayItem = new QStandardItem(text);
    if(!userRoles.isEmpty())
    {
        for(const auto &userrole : userRoles)
        {
            displayItem->setData(userrole.second, userrole.first);
        }
    }
    if(setToolTips)
    {
        displayItem->setToolTip(text);
    }
    return displayItem;
}

void DbDisplayDialog::showEsPanelSiganelDisDialog(bool update, SelectType type)
{
    return;
}

void DbDisplayDialog::clearFieldItemChilds(QStandardItem *item)
{
    if (!item)
        return;
    item->removeRow(0);
}

void DbDisplayDialog::expandSomeIpFieldItem(QStandardItem *fieldItem)
{
    Q_UNUSED(fieldItem);
}

void DbDisplayDialog::updateItemVisable()
{

}
