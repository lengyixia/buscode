#include "mappingloadrow.h"
#include <QDebug>
#include <QLabel>
#include <QLineEdit>
#include <QComboBox>
#include <QPushButton>
#include <QHBoxLayout>
#include <QSpacerItem>
#include "appinputdialog.h"
#include "appmessagebox.h"
#include "devicelinkmanager.h"

#include "wizbus_basic.h"
#include "wizbus_error.h"

MappingLoadRow::MappingLoadRow(const Channel &chn,QWidget *parent)
    : QWidget(parent)
    , m_channel(chn)
{
    m_nameLabel = new QLabel(chn.name);
    m_nameLabel->setFixedWidth(66); //为了对齐
    m_rChnLineEdit = new QLineEdit;
    m_rChnLineEdit->setReadOnly(true);
    m_rChnLineEdit->setFixedWidth(200);
    m_bindBtn = new QPushButton(tr("Select"));
    m_unbindBtn = new QPushButton(tr("Deselect"));
    QHBoxLayout *mainLayout = new QHBoxLayout(this);
    mainLayout->setContentsMargins(0,0,0,0);
    mainLayout->addWidget(m_nameLabel);
    mainLayout->addWidget(m_rChnLineEdit);
    mainLayout->addWidget(m_bindBtn);
    mainLayout->addWidget(m_unbindBtn);
    mainLayout->addItem(new QSpacerItem(20, 20, QSizePolicy::Expanding, QSizePolicy::Minimum));

    connect(m_bindBtn,&QPushButton::clicked,this,&MappingLoadRow::onBindBtnClicked);
    connect(m_unbindBtn,&QPushButton::clicked,this,&MappingLoadRow::onUnbindBtnClicked);
}

MappingLoadRow::~MappingLoadRow()
{
    AppSingleton<DeviceLinkManager>::instance().unbindChannel(m_channel.name);
}

QString MappingLoadRow::getVName()
{
    return m_nameLabel->text();
}

QString MappingLoadRow::getRName()
{
    return m_rChnLineEdit->text();
}

void MappingLoadRow::setRName(const QString &rName)
{
    m_rChnLineEdit->setText(rName);
}

//bool MappingLoadRow::bind(const QString &rChnName,bool needTip)
//{
//    unbind();
//    QString vChnName = m_nameLabel->text();

//    DeviceLinkManager &dlManager = AppSingleton<DeviceLinkManager>::instance();
//    if(!dlManager.getVirualName(rChnName).isEmpty())
//    {
//        if(needTip)
//        {
//            QString title = tr("Bind Failed");
//            QString content = tr("Port %1 is already occupied.").arg(rChnName);
//            AppMessageBox::critical(this,title,content);
//        }
//        return false;
//    }
//    if(!dlManager.bindChannel(vChnName,rChnName))
//    {
//        if(needTip)
//        {
//            QString title = tr("Bind Failed");
//            QString content = tr("An error occurred while binding port %1.").arg(rChnName);
//            AppMessageBox::critical(this,title,content);
//        }
//        return false;
//    }
//    m_rChnLineEdit->setText(rChnName);
//    return true;
//}

void MappingLoadRow::onBindBtnClicked()
{
    QList<Channel> chnList = AppSingleton<DeviceLinkManager>::instance().getValidChnList();
    QStringList itemList;
    for(int i =0;i<chnList.size();++i)
    {
        if(m_channel.type != chnList[i].type) continue;
        itemList.push_back(chnList[i].name);
    }
    const QString nochn = tr("No channel have been detected");
    if(itemList.size()==0) itemList << nochn;

    QString title = tr("Bind Channel");
    QString labText = tr("Please select the real channel mapping to %1").arg(m_channel.name);
    bool ok;
    QString rChnName = AppInputDialog::getItem(this,title,labText,itemList,&ok);
    QString letText = m_rChnLineEdit->text();
    if(!ok || rChnName==nochn || rChnName == letText) return;

    m_rChnLineEdit->setText(rChnName);
}

void MappingLoadRow::onUnbindBtnClicked()
{
    m_rChnLineEdit->clear();
}
