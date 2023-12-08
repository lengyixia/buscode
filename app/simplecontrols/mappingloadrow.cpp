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
#include "connobject.h"
#include "wizbus_basic.h"
#include "wizbus_error.h"


extern bool isChinese;
QSet<QString> MappingLoadRow::m_curUsedRname;

MappingLoadRow::MappingLoadRow(const Channel &chn,QWidget *parent)
    : QWidget(parent)
    , m_channel(chn)
{
    m_nameLabel = new QLabel(chn.name);
    m_nameLabel->setFixedWidth(66); //为了对齐
    m_rChnLineEdit = new QLineEdit;
    m_rChnLineEdit->setReadOnly(true);
    m_rChnLineEdit->setFixedWidth(200);
    if (isChinese)
    {
        m_bindBtn = new QPushButton("选择");
        m_unbindBtn = new QPushButton("取消选择");
    }
    else
    {
        m_bindBtn = new QPushButton("Select");
        m_unbindBtn = new QPushButton("Deselect");
    }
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
    qDebug() << __func__;
    ConnObject &obj = AppSingleton<ConnObject>::instance();
    obj.unbindChnName(m_channel.name);
}

QPair<QString, QString> MappingLoadRow::getRowData()
{
    return qMakePair(m_channel.name,m_rChnLineEdit->text());
}

void MappingLoadRow::onBindBtnClicked()
{
    QString title = isChinese ? "绑定通道" : "Bind Channel";
    QString labText = isChinese ? QString("请选择真实通道 %1").arg(m_channel.name) : QString("Please select the real channel mapping to %1").arg(m_channel.name);
    ConnObject &obj = AppSingleton<ConnObject>::instance();
    QList<Channel> chnList = obj.getAvilChnList();
    QStringList itemList;
    for(int i =0;i<chnList.size();++i)
    {
        if(m_channel.type != chnList[i].type) continue;
        itemList.push_back(chnList[i].name);
    }
    const QString nochn = isChinese ? "未检测到物理端口" :"No channel have been detected";
    if(itemList.size()==0) itemList << nochn;
    bool ok;
    QString rChnName = AppInputDialog::getItem(this,title,labText,itemList,&ok);
    QString letText = m_rChnLineEdit->text();
    if(!ok || rChnName==nochn || rChnName == letText) return;

    if(m_curUsedRname.contains(rChnName))
    {
        QString name = isChinese ? "绑定失败" : "Mapping Failed";
        QString info = isChinese ? QString("端口%1被占用。").arg(rChnName) : QString("Port %1 is already occupied.").arg(rChnName);
        AppMessageBox::critical(this,"Mapping Failed",QString("Port %1 is already occupied.").arg(rChnName));
        return;
    }
    m_rChnLineEdit->setText(rChnName);
    m_curUsedRname.insert(rChnName);
    m_curUsedRname.remove(letText);
}

void MappingLoadRow::onUnbindBtnClicked()
{
    m_curUsedRname.remove(m_rChnLineEdit->text());
    m_rChnLineEdit->clear();
}

void MappingLoadRow::showEvent(QShowEvent *event)
{
    QString rname = AppSingleton<ConnObject>::instance().getRealName(m_channel.name);
    m_rChnLineEdit->setText(rname);
    return QWidget::showEvent(event);
}
