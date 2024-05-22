#include "dbdisplaydialog.h"
#include "ui_dbdisplaydialog.h"
#include "appmessagebox.h"
#include "projectsavehelper.h"
#include "krecursivefilterproxymodel.h"
#include "databasemanager.h"
#include "projectobject.h"
#include "utils.h"

#include <QStandardItemModel>

DbDisplayDialog::DbDisplayDialog(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::DbDisplayDialog)
    , m_needUpdate(true)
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
}

DbDisplayDialog::~DbDisplayDialog()
{
    delete ui;
}

int DbDisplayDialog::exec()
{
    if(m_needUpdate)
    {
        m_model->clear();
        m_sortModel->clear();
        ui->lineEdit->clear();
        if(!buildModels())
        {
            ButtonNames list;
            list<<qMakePair(QString("Yes"),ButtonValue::Yes)<<qMakePair(QString("No"),ButtonValue::No);
            ButtonValue ret = AppMessageBox::information(this,tr("Tip"),tr("You should load a database before using this feature.Do you want to load database file?"),list);
            if(ret==ButtonValue::Yes)
            {
                qDebug()<<"Yes";
                AppSingleton<ProjectSaveHelper>::instance().getMainwindow()->quickShowDbWindow();
            }
            qDebug()<<"No";
            return QDialog::Rejected;
        }

        m_sortModel->setSourceModel(m_model);
        m_sortModel->setFilterCaseSensitivity(Qt::CaseInsensitive);
        m_sortModel->setFilterKeyColumn(-1);
        ui->treeView->setModel(m_sortModel);
        QHeaderView *header = ui->treeView->header();
        for(int i =0;i<header->count();++i)
        {
            header->setSectionResizeMode(i,QHeaderView::ResizeToContents);
        }
        for(int i =0;i<m_sortModel->rowCount();++i)
        {
            ui->treeView->expand(m_sortModel->index(i,0));
        }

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
    if(index.column()!=0) return;
    if(index.isValid() && !index.child(0, 0).isValid()) accept();
}

QList<Channel> DbDisplayDialog::getLoadDbChannels(ChannelFlag flag)
{
    QList<Channel> chnList;
    auto &proObj = AppSingleton<ProjectObject>::instance();
    auto &dbObj = AppSingleton<DataBaseManager>::instance();
    if(flag & kCanFlag)
    {
        int canNum = proObj.getChannelNum(Channel::CanChannel);
        for(int i =0;i<canNum;++i) {
            Channel chn(Channel::CanChannel,QString("CAN-%1").arg(i+1));
            if(dbObj.isLoadDatabase(chn)) chnList.append(chn);
        }
    }
    if(flag & kLinFlag)
    {
        int linNum = proObj.getChannelNum(Channel::LinChannel);
        for(int i =0;i<linNum;++i) {
            Channel chn(Channel::LinChannel,QString("LIN-%1").arg(i+1));
            if(dbObj.isLoadDatabase(chn)) chnList.append(chn);
        }
    }
    if(flag & kFxrFlag)
    {
        int fxrNum = proObj.getChannelNum(Channel::FxrChannel);
        for(int i =0;i<fxrNum;++i) {
            Channel chn(Channel::FxrChannel,QString("FlexRay-%1").arg(i+1));
            if(dbObj.isLoadDatabase(chn)) chnList.append(chn);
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
