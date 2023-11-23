#include "mappingpage.h"
#include "ui_mappingpage.h"
#include "projectobject.h"
#include "mappingloadrow.h"
#include "connobject.h"
#include <QMessageBox>
#include <QSet>

MappingPage::MappingPage(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::MappingPage)
{
    ui->setupUi(this);
    setWindowFlags((windowFlags() | Qt::Drawer) & ~Qt::WindowContextHelpButtonHint);

    ProjectObject &obj = AppSingleton<ProjectObject>::instance();
    connect(&obj,&ProjectObject::canNumChange,this,&MappingPage::onCanNumChange);

    //初始化数量
    onCanNumChange(obj.getChannelNum(Channel::CanChannel));
}

MappingPage::~MappingPage()
{
    delete ui;
}

void MappingPage::onCanNumChange(int num)
{
    int count = ui->canLayout->count();
    if(num >= count)
    {
        for(int i =count;i<num;++i)
        {
            MappingLoadRow *m = new MappingLoadRow(Channel(Channel::CanChannel,QString("CAN-%1").arg(i+1)),this);
            ui->canLayout->addWidget(m);
            m_mappingLoadRowList.append(m);
        }
    }
    else
    {
        while( (count = ui->canLayout->count()) != num)
        {
            QLayoutItem *item = ui->canLayout->itemAt(count-1);
            ui->canLayout->removeItem(item);

            MappingLoadRow *m = static_cast<MappingLoadRow*>(item->widget());
            m_mappingLoadRowList.removeOne(m);
            delete m;
        }
    }
}

void MappingPage::on_buttonBox_accepted()
{
    ConnObject &obj = AppSingleton<ConnObject>::instance();
    QList<QPair<QString,QString>> pairList;
    for(int i =0;i<m_mappingLoadRowList.size();++i)
    {
        pairList.append(m_mappingLoadRowList[i]->getRowData());
    }
    bool flag = obj.bindChannels(pairList);
    close();

    if(!flag)
    {
        QMessageBox::critical(this,"Critical","An error occurred while binding hardware");
    }
}

void MappingPage::on_buttonBox_rejected()
{
    close();
}

void MappingPage::showEvent(QShowEvent *)
{
    QMap<QString,QString> m = AppSingleton<ConnObject>::instance().getRToVMap();
    MappingLoadRow::m_curUsedRname.clear();
    for(auto it = m.cbegin();it!=m.cend();++it)
    {
        MappingLoadRow::m_curUsedRname.insert(it.key());
    }
}
