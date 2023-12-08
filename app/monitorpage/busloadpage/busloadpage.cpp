#include "busloadpage.h"
#include "ui_busloadpage.h"
#include <QDebug>
#include "projectobject.h"
#include "connobject.h"
#include "busloadrow.h"
#include <QTimer>

#include "wizbus_can.h"
#include "wizbus_basic_c++.h"

BusLoadPage::BusLoadPage(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::BusLoadPage)
{
    ui->setupUi(this);

    ProjectObject &obj = AppSingleton<ProjectObject>::instance();
    connect(&obj,&ProjectObject::canNumChange,this,&BusLoadPage::onCanNumChange);
    connect(&obj,&ProjectObject::bindNewChannel,this,&BusLoadPage::onBindNewChannel);
    connect(this,&BusLoadPage::updateBusLoad,this,&BusLoadPage::onUpdateBusLoad,Qt::QueuedConnection);

    QTimer *updateTimer = new QTimer(this);
    connect(updateTimer,&QTimer::timeout,this,&BusLoadPage::onUpdateTimerTimeout);
    updateTimer->start(1000);

    //处理：先连接绑定，后创建该窗口的情况
    int canNum = obj.getChannelNum(Channel::CanChannel);
    onCanNumChange(canNum);
    for(int i =0;i<canNum;++i)
    {
        QString vname = QString("CAN-%1").arg(i+1);
        QString rname = AppSingleton<ConnObject>::instance().getRealName(vname);
        if(!rname.isEmpty())
        {
            onBindNewChannel(rname,vname);
        }
    }
}

BusLoadPage::~BusLoadPage()
{
    delete ui;
}

//回调函数，仅用于在sdk线程中发出信号给ui线程
void BusLoadPage::busLoadCbHelp(float rate, double time, char *portname)
{
    double r = static_cast<double>(rate);
    QString p(portname);
    emit updateBusLoad(p,r);
}

void BusLoadPage::onCanNumChange(int num)
{
    int count = ui->canLayout->count();
    if(num >= count)
    {
        for(int i =count;i<num;++i)
        {
            const QString name = QString("CAN-%1").arg(i+1);
            BusLoadRow *r = new BusLoadRow(name,this);
            m_busLoadRowMap[name] = qMakePair(r,0);
            ui->canLayout->addWidget(r);
        }
    }
    else
    {
        //删除ui后，数据库位置也要同步删除
        while( (count = ui->canLayout->count()) > num)
        {
            const QString name = QString("CAN-%1").arg(count);
            auto &pair = m_busLoadRowMap[name];
            m_busLoadRowMap.remove(name);
            ui->canLayout->removeWidget(pair.first);
            pair.first->deleteLater();
        }
        //删除数据未实现
    }
}

void BusLoadPage::onUpdateTimerTimeout()
{
    for(auto it = m_busLoadRowMap.begin();it!=m_busLoadRowMap.end();++it)
    {
        auto &pair = it.value();
        int nowValue = pair.second;
        qDebug() << pair.first->getValue() << "," << pair.second;
        if(pair.first->getValue() == pair.second)
        {
            pair.second *= -1;
        }
        else if(pair.second <= 0)
        {
            nowValue = pair.second * -1;
            pair.second = 0;
        }
        pair.first->setValue(nowValue);
    }
}

void BusLoadPage::onBindNewChannel(const QString &rname, const QString &vname)
{
    QByteArray tmp = rname.toLatin1();
    const wb_int8_t *chnName = tmp.data();
    qDebug() << "addchannel : " << wbSetCanBusloadCalOption(chnName,1);
//    qDebug() << "set callback : "<< wbSetCanRecvBusloadCallBackObj(chnName,std::bind(&BusLoadPage::busLoadCbHelp,this,std::placeholders::_1,
//                                                                                                                      std::placeholders::_2,
//                                                                                                                      std::placeholders::_3));
}

void BusLoadPage::onUpdateBusLoad(const QString &rname, double value)
{
    QString vname = AppSingleton<ConnObject>::instance().getVirualName(rname);
    if(!m_busLoadRowMap.contains(vname)) return;
    auto &pair = m_busLoadRowMap[vname];
    pair.second = value*100;
}
