#include "busloadpage.h"
#include "ui_busloadpage.h"
#include <QDebug>
#include "projectobject.h"
#include "canobject.h"
#include "connobject.h"
#include "busloadrow.h"
#include <QTimer>
#include <QCheckBox>
#include "appmessagebox.h"
#include "busdataframe.h"
#include "timecurve.h"

#include "wizbus_error.h"
#include "wizbus_can.h"
#include "wizbus_basic_c++.h"

BusLoadPage::BusLoadPage(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::BusLoadPage)
{
    ui->setupUi(this);

    ProjectObject &obj = AppSingleton<ProjectObject>::instance();
    connect(&obj,&ProjectObject::canNumChange,this,&BusLoadPage::onCanNumChange);
//    connect(&obj,&ProjectObject::bindNewChannel,this,&BusLoadPage::onBindNewChannel);

    connect(this,&BusLoadPage::updateBusLoad,this,&BusLoadPage::onUpdateBusLoad,Qt::QueuedConnection);
    connect(this,&BusLoadPage::updateDiscardFrame,this,&BusLoadPage::onUpdateDiscardFrame,Qt::QueuedConnection);

    QTimer *updateTimer = new QTimer(this);
    connect(updateTimer,&QTimer::timeout,this,&BusLoadPage::onUpdateTimerTimeout);
    updateTimer->start(1000);

    //处理：先连接绑定，后创建该窗口的情况
    int canNum = obj.getChannelNum(Channel::CanChannel);
    onCanNumChange(canNum);

    connect(&AppSingleton<CanObject>::instance(),&CanObject::readyRead,this,&BusLoadPage::onDataFrameReadyRead);
}

BusLoadPage::~BusLoadPage()
{
    delete ui;
}

//添加一行控件
void BusLoadPage::addRowControl(int row)
{
    const QString vname = QString("CAN-%1").arg(row+1);
    ui->tableWidget->setCellWidget(row,0,createChannelCheckBox(vname));
    for(int i =1;i<ui->tableWidget->columnCount();++i)
    {
        QTableWidgetItem *item = createTextItem("0");
        ui->tableWidget->setItem(row,i,item);
    }
}

QCheckBox *BusLoadPage::createChannelCheckBox(const QString &text)
{
    QCheckBox *box = new QCheckBox(text);
    m_startBoxMap.insert(text,box);
    connect(box,&QCheckBox::destroyed,[this,text](){
        m_startBoxMap.remove(text);
    });
    connect(box,&QCheckBox::toggled,this,&BusLoadPage::onCheckBoxToggled);
    return box;
}

QTableWidgetItem *BusLoadPage::createTextItem(const QString &text)
{
    QTableWidgetItem *item = new QTableWidgetItem(text);
    item->setFlags(item->flags() & ~Qt::ItemIsEditable);
    return item;
}

void BusLoadPage::startStatistics(const QString &vname)
{
    bool flag = true;
    const QString rname = AppSingleton<ConnObject>::instance().getRealName(vname);
    if(rname.isEmpty())
    {
        flag = false;
    }
    flag = flag && setBusLoadCallback(rname);
    flag = flag && setDiscardFrameCallback(rname);
    if(!flag)
    {
        stopStatistics(vname);
        Q_ASSERT(m_startBoxMap.contains(vname));
        m_startBoxMap[vname]->setChecked(false);
        AppMessageBox::critical(this,"Execution Error",QString("Enable statistics for %1 failed,please check the device and try again.").arg(vname));
    }
}

void BusLoadPage::stopStatistics(const QString &vname)
{
    const QString rname = AppSingleton<ConnObject>::instance().getRealName(vname);
    if(rname.isEmpty()) return;

    unsetBusLoadCallback(rname);
    unsetDiscardFrameCallback(rname);
}

QPair<QString, int> BusLoadPage::parseVirtualName(const QString &vname)
{
    QPair<QString,int> res;
    QStringList list = vname.split("-");
    if(list.size()!=2) return res;
    bool ok = false;
    int idx = list[1].toInt(&ok)-1;
    if(!ok || idx >= m_canDataVec.size()) return res;
    res.first = list[0];
    res.second = idx;
    return res;
}

void BusLoadPage::resetCurveNum(int num)
{
    int count = m_busLoadCurveVec.size();
    if(num == count) return;
    if(num < count)
    {
        while(m_busLoadCurveVec.size()!=num)
        {
            m_busLoadCurveVec.last()->deleteLater();
            m_busLoadCurveVec.pop_back();
        }
    }
    else
    {
        while(m_busLoadCurveVec.size()!=num)
        {
            TimeCurve *tc = new TimeCurve;
            tc->setYAxisText(QString("CAN-%1").arg(m_busLoadCurveVec.size()+1));
            tc->setXAxisText(QString("Bus Load : 0.00%"));
            tc->setFixedHeight(150);
            ui->curveLayout->addWidget(tc);
            m_busLoadCurveVec.push_back(tc);
        }
    }
}

bool BusLoadPage::setBusLoadCallback(const QString &rname)
{
    QByteArray tmp = rname.toLatin1();
    const wb_int8_t *chnName = tmp.data();
    int ret = 0;
    ret = wbSetCanBusloadCalOption(chnName,1);
    qDebug() << __func__ << __LINE__ << ret << rname;
    if(ret!=WIZBUS_NO_ERROR) return false;
    ret = wbSetCanRecvBusloadCallBackObj(chnName,std::bind(&BusLoadPage::busLoadCbHelp,this,std::placeholders::_1,
                                                                                            std::placeholders::_2,
                                                                                            std::placeholders::_3));
    qDebug() << __func__ << __LINE__ << ret;
    if(ret!=WIZBUS_NO_ERROR) return false;
    return true;
}

bool BusLoadPage::setDiscardFrameCallback(const QString &rname)
{
    QByteArray tmp = rname.toLatin1();
    const wb_int8_t *chnName = tmp.data();
    int ret = 0;
    ret = wbSetCanErrorCallBackObj(chnName,std::bind(&BusLoadPage::discardFrameCbHelp,this,std::placeholders::_1,
                                                                                           std::placeholders::_2,
                                                                                           std::placeholders::_3,
                                                                                           std::placeholders::_4,
                                                                                           std::placeholders::_5));
    qDebug() << __func__ << __LINE__ << ret;
    if(ret!=WIZBUS_NO_ERROR) return false;
    return true;
}

void BusLoadPage::unsetBusLoadCallback(const QString &rname)
{
    QByteArray tmp = rname.toLatin1();
    const wb_int8_t *chnName = tmp.data();
    wbSetCanBusloadCalOption(chnName,0);
    wbSetCanRecvBusloadCallBackObj(chnName,nullptr);
}

void BusLoadPage::unsetDiscardFrameCallback(const QString &rname)
{
    QByteArray tmp = rname.toLatin1();
    const wb_int8_t *chnName = tmp.data();
    wbSetCanErrorCallBackObj(chnName,nullptr);
}

//回调函数，仅用于在sdk线程中发出信号给ui线程
void BusLoadPage::busLoadCbHelp(float rate, wizbus::TIMESTAMP timestamp, char *portname)
{
    QDateTime dt = QDateTime::fromSecsSinceEpoch(timestamp.stamp.time_t);
    QTime time = dt.time();
    //qDebug() << timestamp.stamp.time_t << time << dt;
    int t = time.hour()*3600 + time.minute()*60 + time.second();
    double r = static_cast<double>(rate);
    emit updateBusLoad(QString(portname),t,r);
}

void BusLoadPage::discardFrameCbHelp(quint8 rxnum, quint8 txnum, quint32 lostNum,wizbus::TIMESTAMP time, char *portname)
{
    emit updateDiscardFrame(QString(portname),lostNum);
}

void BusLoadPage::onCheckBoxToggled(bool checked)
{
    QCheckBox *box = static_cast<QCheckBox*>(sender());
    const QString vname = box->text();
    if(checked)
    {
        startStatistics(vname);
    }
    else
    {
        stopStatistics(vname);
    }
}

void BusLoadPage::onCanNumChange(int num)
{
    //处理负载率图表
    resetCurveNum(num);

    //处理帧统计
    int count = ui->tableWidget->rowCount();
    ui->tableWidget->setRowCount(num);
    m_canDataVec.resize(num);
    if(num <= count) return;
    for(int i = count;i<num;++i)
    {
        addRowControl(i);
    }
}

void BusLoadPage::onUpdateTimerTimeout()
{
    for(int i =0;i<m_canDataVec.size();++i)
    {
        ui->tableWidget->item(i,1)->setText(QString::number(m_canDataVec[i].busLoad));
        ui->tableWidget->item(i,2)->setText(QString::number(m_canDataVec[i].allSendCount));
        ui->tableWidget->item(i,3)->setText(QString::number(m_canDataVec[i].allRecvCount));
        ui->tableWidget->item(i,4)->setText(QString::number(m_canDataVec[i].stdFrameCount));
        ui->tableWidget->item(i,5)->setText(QString::number(m_canDataVec[i].fdFrmaeCount));
        ui->tableWidget->item(i,6)->setText(QString::number(m_canDataVec[i].standardFrameCount));
        ui->tableWidget->item(i,7)->setText(QString::number(m_canDataVec[i].extendedFrameCount));
        ui->tableWidget->item(i,8)->setText(QString::number(m_canDataVec[i].errorFrameCount));
        ui->tableWidget->item(i,9)->setText(QString::number(m_canDataVec[i].discardFrameCount));
    }
}

//<<<<<<< HEAD
//void BusLoadPage::onBindNewChannel(const QString &rname, const QString &vname)
//{
//    QByteArray tmp = rname.toLatin1();
//    const wb_int8_t *chnName = tmp.data();
//    qDebug() << "addchannel : " << wbSetCanBusloadCalOption(chnName,1);
////    qDebug() << "set callback : "<< wbSetCanRecvBusloadCallBackObj(chnName,std::bind(&BusLoadPage::busLoadCbHelp,this,std::placeholders::_1,
////                                                                                                                      std::placeholders::_2,
////                                                                                                                      std::placeholders::_3));
//=======
void BusLoadPage::onUpdateBusLoad(const QString &rname,int time,double value)
{   
    auto pair = parseVirtualName(AppSingleton<ConnObject>::instance().getVirualName(rname));
    if(pair.first.isEmpty()) return;

    int idx = pair.second;
    m_canDataVec[idx].busLoad = value;

    //添加至曲线
    m_busLoadCurveVec[idx]->addData(time,m_canDataVec[idx].busLoad);
    m_busLoadCurveVec[idx]->setXAxisText(QString("Bus Load:%1%").arg(QString::number(m_canDataVec[idx].busLoad,'f',2)));
}

void BusLoadPage::onUpdateDiscardFrame(const QString &rname, int discardNum)
{
    auto pair = parseVirtualName(AppSingleton<ConnObject>::instance().getVirualName(rname));
    if(pair.first.isEmpty()) return;

    m_canDataVec[pair.second].discardFrameCount += discardNum;
}

void BusLoadPage::onDataFrameReadyRead(const std::vector<std::shared_ptr<BusDataFrame>> &dataframes)
{
    for(const auto &frame : dataframes)
    {
        if(!m_startBoxMap.contains(frame->vname) || !m_startBoxMap[frame->vname]->isChecked()) continue;
        auto pair = parseVirtualName(frame->vname);
        if(pair.first == "CAN")
        {
            CanStatisticsData & d = m_canDataVec[pair.second];
            frame->istx ? ++d.allSendCount : ++d.allRecvCount;
            frame->iscanfd ? ++d.fdFrmaeCount : ++d.stdFrameCount;
            (frame->id & 0x1FFFF800U) ? ++d.extendedFrameCount : ++d.standardFrameCount;
            if(frame->info != "Success") ++d.errorFrameCount;
        }
    }
}
