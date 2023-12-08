#include "databaseloadrow.h"
#include <QDebug>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QHBoxLayout>
#include <QFileDialog>
#include "databasemanager.h"
#include "appsingleton.h"

extern bool isChinese;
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
    qDebug() << __func__;
    DataBaseManager &obj = AppSingleton<DataBaseManager>::instance();
    obj.unLoadDatabase(m_channel);
}

QPair<QString, QString> DatabaseLoadRow::getRowData()
{
    return qMakePair(m_channel.name,m_pathLineEdit->text());
}

void DatabaseLoadRow::onLoadBtnClicked()
{
    if(m_channel.type == Channel::CanChannel)
    {
        QString caption = "Open DBC file";
        QString dir = "./";
        QString filter = "Database files (*.dbc);;Database files (*.arxml);;All files(*.*)";
        QString filepath = QFileDialog::getOpenFileName(this,caption,dir,filter);
        if(!filepath.isEmpty()) m_pathLineEdit->setText(filepath);
    }
    return;
}

void DatabaseLoadRow::onUnloadBtnClicked()
{
    //AppSingleton<DataBaseManager>::instance().unLoadDatabase(m_channel);
    m_pathLineEdit->clear();
}

void DatabaseLoadRow::showEvent(QShowEvent *event)
{
    QString path = AppSingleton<DataBaseManager>::instance().getDbFilePath(m_channel.name);
    m_pathLineEdit->setText(path);
    return QWidget::showEvent(event);
}
