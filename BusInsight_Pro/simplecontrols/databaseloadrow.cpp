#include "databaseloadrow.h"
#include <QDebug>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QHBoxLayout>
#include <QFileDialog>

#include "appmessagebox.h"
#include "databasemanager.h"
#include "appsingleton.h"

extern bool isChinese;
static QString lastPath = "./";

DatabaseLoadRow::DatabaseLoadRow(const Channel &chn, QWidget *parent)
    : QWidget(parent)
    , m_channel(chn)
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

DatabaseLoadRow::~DatabaseLoadRow()
{
    DataBaseManager &obj = AppSingleton<DataBaseManager>::instance();
    obj.unLoadDatabase(m_channel);
}

QPair<QString, QString> DatabaseLoadRow::getRowData()
{
    return qMakePair(m_channel.name,m_pathLineEdit->text());
}

void DatabaseLoadRow::loadDbFile(const QString &fileName)
{
    using namespace std::placeholders;
    m_pathLineEdit->setText(fileName);
    auto result=std::bind(&DatabaseLoadRow::loadDataBaseResult,this,_1);
    AppSingleton<DataBaseManager>::instance().loadDatabase(m_channel,fileName,result);
    return ;
}

void DatabaseLoadRow::unloadDbFile()
{
    AppSingleton<DataBaseManager>::instance().unLoadDatabase(m_channel);
    m_pathLineEdit->clear();
}

void DatabaseLoadRow::onLoadBtnClicked()
{
    QString caption;
    QString filter;

    if(m_channel.type == Channel::CanChannel)
    {
        caption = tr("Open DBC File");
        filter = tr("Database files (*.dbc)");
    }
    else if(m_channel.type == Channel::LinChannel)
    {
        caption = tr("Open LDF File");
        filter = tr("Database files (*.ldf)");
    }
    else if(m_channel.type == Channel::FxrChannel)
    {
        caption = tr("Open FIBEX File");
        filter = tr("Database files(*.xml)");
    }
    else
    {
        Q_ASSERT(false);
    }

    QString filepath = QFileDialog::getOpenFileName(this,caption,lastPath,filter);
    if(!filepath.isEmpty())
    {
        lastPath = QFileInfo(filepath).path();
    }
    loadDbFile(filepath);
    m_loadBtn->setEnabled(false);
    m_unloadBtn->setEnabled(false);

    // if(!loadDbFile(filepath))
    // {
    //     AppMessageBox::critical(this,tr("Database Load Error"),tr("An error occurred while loading database."));
    // }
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
    AppMessageBox::critical(this,tr("Database Load Error"),QString("An error occurred while loading database on channel %1.").
                                                               arg(m_channel.name));
  }
}
