#include "databaseloadrow.h"
#include <QDebug>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QHBoxLayout>
#include <QFileDialog>
#include <QSpacerItem>

#include "appmessagebox.h"
#include "databasemanager.h"
#include "appsingleton.h"
#include "arxmlfiledialog.h"
#include "lasaLog.h"
#include "devicelinkmanager.h"

extern bool isChinese;
static QString lastPath = "./";

DatabaseLoadRow::DatabaseLoadRow(const Channel &chn, QWidget *parent)
    : QWidget(parent)
    , m_channel(chn)
{
    if(chn.type != ETHERNET)
    {
        m_nameLabel = new QLabel(chn.name);
        m_nameLabel->setFixedWidth(66); //为了对齐
        m_pathLineEdit = new QLineEdit;
        m_pathLineEdit->setReadOnly(true);
        if (isChinese)
        {
            m_loadBtn = new QPushButton("加载");
            m_unloadBtn = new QPushButton("卸载");
        }
        else
        {
            m_loadBtn = new QPushButton("Load");
            m_unloadBtn = new QPushButton("Unload");
        }

        QHBoxLayout *mainLayout = new QHBoxLayout(this);
        mainLayout->setContentsMargins(0,0,0,0);
        mainLayout->addWidget(m_nameLabel);
        mainLayout->addWidget(m_pathLineEdit);
        mainLayout->addWidget(m_loadBtn);
        mainLayout->addWidget(m_unloadBtn);

        connect(m_loadBtn,&QPushButton::clicked,this,&DatabaseLoadRow::onLoadBtnClicked);
        connect(m_unloadBtn,&QPushButton::clicked,this,&DatabaseLoadRow::onUnloadBtnClicked);
    }
    else
    {
        m_nameLabel = new QLabel(chn.name);
        m_nameLabel->setFixedWidth(66); //为了对齐
        QSpacerItem *spacerItem = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::MinimumExpanding);
        if(chn.name.back() == "1")
        {
            if (isChinese)
            {
                m_loadBtn = new QPushButton("设置");
                m_unloadBtn = nullptr;
            }
            else
            {
                m_loadBtn = new QPushButton("Setting");
                m_unloadBtn = nullptr;
            }
        }
        QHBoxLayout *mainLayout = new QHBoxLayout(this);
        mainLayout->setContentsMargins(0,0,0,0);
        mainLayout->addWidget(m_nameLabel);
        mainLayout->addSpacerItem(spacerItem);
        if(m_loadBtn != nullptr)
        {
            mainLayout->addWidget(m_loadBtn);
            connect(m_loadBtn,&QPushButton::clicked,this,&DatabaseLoadRow::onLoadBtnClicked);
        }
    }

}

DatabaseLoadRow::~DatabaseLoadRow()
{
    DataBaseManager &obj = AppSingleton<DataBaseManager>::instance();
    obj.unLoadDatabase(m_channel);
}

QPair<QString, QString> DatabaseLoadRow::getRowData()
{
    return qMakePair(m_channel.name,m_pathLineEdit->text());
}

void DatabaseLoadRow::loadDbFile(const QString &fileName,bool isSync)
{
    using namespace std::placeholders;
    m_pathLineEdit->setText(fileName);
    auto result=std::bind(&DatabaseLoadRow::loadDataBaseResult,this,_1);
    AppSingleton<DataBaseManager>::instance().loadDatabase(m_channel,fileName,result,isSync);
    return ;
}

void DatabaseLoadRow::unloadDbFile()
{
    if(AppSingleton<DataBaseManager>::instance().getDataBaseLoadState(m_channel)==Loaded)
    {
        auto bt=AppMessageBox::question(this,tr("Confirm"),QString("You will unload database in channel %1,continue?").arg(m_channel.name));
        if(bt!=ButtonValue::Yes)
            return;
    }

    AppSingleton<DataBaseManager>::instance().unLoadDatabase(m_channel);
    m_pathLineEdit->clear();
}

bool DatabaseLoadRow::unloadDbFile(const QString &rChnName)
{
    if (AppSingleton<DataBaseManager>::instance().unLoadDatabase(m_channel, rChnName))
    {
        m_pathLineEdit->clear();
        return true;
    }
    return false;
}

bool DatabaseLoadRow::loadDbFile(const QString &rChnName, const QString &filePath)
{
    if (AppSingleton<DataBaseManager>::instance().loadDatabase(m_channel, rChnName, filePath))
    {
        m_pathLineEdit->setText(filePath);
        return true;
    }
    m_pathLineEdit->clear();
    return false;
}

void DatabaseLoadRow::clearPathDisp()
{
   m_pathLineEdit->clear();
}

void DatabaseLoadRow::onLoadBtnClicked()
{
    QString caption;
    QString filter;
    QString realChn=AppSingleton<DeviceLinkManager>::instance().getRealName(m_channel.name);
    if(realChn.isEmpty())
    {
        AppMessageBox::critical(this,tr("Error"),QString("Please bind a real port to channel %1 first.").
                                                                 arg(m_channel.name));
        return;
    }

    if(m_channel.type == CAN)
    {
        caption = tr("Open DBC File");
        filter = tr("Database files (*.dbc *.arxml)");
    }
    else if(m_channel.type == LIN)
    {
        caption = tr("Open LDF File");
        filter = tr("Database files (*.ldf *.arxml)");
    }
    else if(m_channel.type == FLEXRAY)
    {
        caption = tr("Open FIBEX File");
        filter = tr("Database files(*.xml *.arxml)");
    }
    else if(m_channel.type == A2B)
    {
        return;
    }
    else
    {
        Q_ASSERT(false);
    }

    QString filepath = QFileDialog::getOpenFileName(this,caption,lastPath,filter);
    if(filepath.isEmpty())
        return;
    lastPath = QFileInfo(filepath).path();
    loadDbFile(filepath,false);
    m_loadBtn->setEnabled(false);
    m_unloadBtn->setEnabled(false);

}

void DatabaseLoadRow::onUnloadBtnClicked()
{
    unloadDbFile();
}

void DatabaseLoadRow::loadDataBaseResult(int ret)
{
  m_loadBtn->setEnabled(true);
  m_unloadBtn->setEnabled(true);
  if(!ret)
  {
      qDebug()<<"load ret:"<<ret;
    AppMessageBox::critical(this,tr("Database Load Error"),QString("An error occurred while loading database on channel %1.").
                                                               arg(m_channel.name));
    m_pathLineEdit->clear();  //mahg:加载错误时不显示路径了
  }
}
