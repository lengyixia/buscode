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
#include"bscore.h"
#include "SDeviceSomeip.h"
#include "someiphelp.h"
#include <QStandardItemModel>
#include "projectsavehelper.h"
#include "mainwindow.h"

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
    m_sortModel = new Utils::KRecursiveFilterProxyModel(this);

    connect(ui->okBtn,&QPushButton::clicked,this,&QDialog::accept);
    connect(ui->cancelBtn,&QPushButton::clicked,this,&QDialog::reject);
    connect(&AppSingleton<DataBaseManager>::instance(),&DataBaseManager::networkDbUpdated,this,&DbDisplayDialog::onDatabaseUpdate);
    connect(&AppSingleton<DataBaseManager>::instance(),&DataBaseManager::networkArxmlUpdated,this,&DbDisplayDialog::onDatabaseUpdate);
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
    if(m_needUpdate)
    {
        m_model->clear();
        m_sortModel->clear();
        ui->lineEdit->clear();
        auto ret=buildModels();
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
    }
    return QDialog::exec();
}

void DbDisplayDialog::onDatabaseUpdate()
{
    m_needUpdate = true;
}

void DbDisplayDialog::on_lineEdit_textChanged(const QString &text)
{
   m_sortModel->setFilterFixedString(text);
   ui->treeView->expandAll();
}

void DbDisplayDialog::on_treeView_doubleClicked(const QModelIndex &index)
{
    QModelIndex sourceIndex = m_sortModel->mapToSource(index);
    if (!sourceIndex.isValid()) return;
    QStandardItem *sourceItem=static_cast<QStandardItem*>(m_model->itemFromIndex(sourceIndex));
    QString itemInfo=sourceItem->data(Qt::UserRole+10).toString();
    if(itemInfo=="VECTOR_SIZE")
    {
        ConfigVectorSizeDialog dialog;
        int vectorSize=dialog.getSpinBoxValue();
        if(vectorSize!=-1)
        {
            auto fileName=getFileItem(sourceItem)->text();
            auto instanceName = getInstanceItem(sourceItem)->data(Qt::UserRole + 4).toString();
            auto vectorItemInfo = sourceItem->data(Qt::UserRole + 5).toString();
            QStringList vectorItemInfList = vectorItemInfo.split('.');
            vectorItemInfList[0] = instanceName;
            vectorItemInfo = vectorItemInfList.join('.');
            auto arxml = AppSingleton<ArxmlServiceInfo>::instance().getArxmlFileByFName(fileName);
            setServiceValueVectorSize(arxml, vectorItemInfo.toLatin1().data(), vectorSize);
            auto fieldItem = getFieldItem(sourceItem);
            clearFieldItemChilds(fieldItem);
            expandSomeIpFieldItem(fieldItem);
            updateItemVisable();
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
        int canNum = proObj.getChannelNum(Channel::CanChannel);
        for(int i =0;i<canNum;++i) {
            Channel chn(Channel::CanChannel,QString("CAN-%1").arg(i+1));
            chnList.append(chn);
        }
    }
    if(flag & kLinFlag)
    {
        int linNum = proObj.getChannelNum(Channel::LinChannel);
        for(int i =0;i<linNum;++i) {
            Channel chn(Channel::LinChannel,QString("LIN-%1").arg(i+1));
            chnList.append(chn);
        }
    }
    if(flag & kFxrFlag)
    {
        int fxrNum = proObj.getChannelNum(Channel::FxrChannel);
        for(int i =0;i<fxrNum;++i) {
            Channel chn(Channel::FxrChannel,QString("FlexRay-%1").arg(i+1));
            chnList.append(chn);
        }
    }
    if(flag & kEthFlag)
    {
        int ethNum = proObj.getChannelNum(Channel::EthChannel);
        for(int i =0;i<ethNum;++i) {
            Channel chn(Channel::EthChannel,QString("Ethernet-%1").arg(i+1));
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

QStandardItem *DbDisplayDialog::getFieldItem(QStandardItem *item)
{
    if(item->data(SIGNALDIALOG_ITEMROLE).toString()=="Field")
    {
        return item;
    }
    QStandardItem *parentItem=nullptr;
    while(item->parent()!=nullptr)
    {
        parentItem=item->parent();
        auto fieldItemInfo=parentItem->data(SIGNALDIALOG_ITEMROLE).toString(); // 用于获得fieldItem节点，在改变vectorSize后对其进行重新展开
        if(!fieldItemInfo.isEmpty()&&fieldItemInfo=="Field") break;
        item=item->parent();
    }
    return parentItem;
}

QStandardItem *DbDisplayDialog::getFileItem(QStandardItem *item)
{
    QStandardItem *parentItem=nullptr;
    while(item->parent()!=nullptr)
    {
        parentItem=item->parent();
        auto fieldItemInfo=parentItem->data(SIGNALDIALOG_ITEMROLE).toString(); // 用于获得fieldItem节点，在改变vectorSize后对其进行重新展开
        if(!fieldItemInfo.isEmpty()&&fieldItemInfo=="File") break;
        item=item->parent();
    }
    return parentItem;
}

QStandardItem *DbDisplayDialog::getInstanceItem(QStandardItem *item)
{
    QStandardItem *parentItem=nullptr;
    while(item->parent()!=nullptr)
    {
        parentItem=item->parent();
        auto fieldItemInfo=parentItem->data(SIGNALDIALOG_ITEMROLE).toString(); // 用于获得fieldItem节点，在改变vectorSize后对其进行重新展开
        if(!fieldItemInfo.isEmpty()&&fieldItemInfo=="Instance") break;
        item=item->parent();
    }
    return parentItem;
}

void DbDisplayDialog::clearFieldItemChilds(QStandardItem *item)
{
    if(item == nullptr) return;
    item->removeRow(0);
}

void DbDisplayDialog::expandSomeIpFieldItem(QStandardItem *fieldItem)
{
    Q_UNUSED(fieldItem);
}

void DbDisplayDialog::updateItemVisable()
{

}
