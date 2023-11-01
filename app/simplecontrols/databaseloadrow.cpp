#include "databaseloadrow.h"
#include <QDebug>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QHBoxLayout>
#include <QFileDialog>
#include "databasemanager.h"
#include <QMessageBox>
#include "appsingleton.h"

DatabaseLoadRow::DatabaseLoadRow(const Channel &chn, QWidget *parent)
    : QWidget(parent)
    , m_channel(chn)
{
    m_nameLabel = new QLabel(chn.name + "：");
    m_nameLabel->setFixedWidth(66); //为了对齐
    m_pathLineEdit = new QLineEdit;
    m_pathLineEdit->setReadOnly(true);
    m_loadBtn = new QPushButton("加载");
    m_unloadBtn = new QPushButton("卸载");

    QHBoxLayout *mainLayout = new QHBoxLayout(this);
    mainLayout->setContentsMargins(0,0,0,0);
    //mainLayout->setSpacing(0);
    mainLayout->addWidget(m_nameLabel);
    mainLayout->addWidget(m_pathLineEdit);
    mainLayout->addWidget(m_loadBtn);
    mainLayout->addWidget(m_unloadBtn);

    connect(m_loadBtn,&QPushButton::clicked,this,&DatabaseLoadRow::onLoadBtnClicked);
    connect(m_unloadBtn,&QPushButton::clicked,this,&DatabaseLoadRow::onUnloadBtnClicked);
}

void DatabaseLoadRow::onLoadBtnClicked()
{
    if(m_channel.type == Channel::CanChannel)
    {
        QString caption = "Open DBC file";
        QString dir = "./";
        QString filter = "Database files (*.dbc);;Database files (*.arxml);;All files(*.*)";
        QString filepath = QFileDialog::getOpenFileName(this,caption,dir,filter);
        if(filepath.isEmpty()) return;
        bool ret = AppSingleton<DataBaseManager>::instance().loadDatabase(m_channel,filepath);
        qDebug() << ret;
        if(ret)
        {
            m_pathLineEdit->setText(filepath);
        }
        else
        {
            QMessageBox::critical(this,"错误","加载数据库失败");
        }
    }
    return;
}

void DatabaseLoadRow::onUnloadBtnClicked()
{
    AppSingleton<DataBaseManager>::instance().unLoadDatabase(m_channel);
    m_pathLineEdit->clear();
}
