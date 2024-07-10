#include "canstatisticswidget.h"
#include "ui_canstatisticswidget.h"
#include "projectobject.h"
#include "devicelinkmanager.h"
#include "timecurve.h"
#include "appmessagebox.h"
#include "busdataframe.h"
#include "periodicmsgreceiver.h"
#include "wizbus_error.h"
#include "wizbus_can.h"
#include "wizbus_basic_c++.h"
#include <QDebug>
#include <QTimer>
#include <QCheckBox>
#include <QPushButton>
#include <QDateTime>
#include<QMessageBox>

std::atomic<quint64> CanStatisticsData::allSendCounts[64] = {0};

CanStatisticsWidget::CanStatisticsWidget(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::CanStatisticsWidget)
{
    ui->setupUi(this);
    initUi();
    initSignal();
}

CanStatisticsWidget::~CanStatisticsWidget()
{
    for(auto &checkBox : m_startBoxMap)
    {
        const QString vName = checkBox->text();
        stopStatistics(vName);

        //手动释放m_startBoxMap中得checkbox所占用得内存（jyq）
        /// @date: 2024.07.09 change by name
        /// @brief:第105行连接了checkBox的删除信号，导致checkBox被删除时会改变map，在遍历中改变map是不被允许的
        /// 会导致崩溃，所以在删除前先解绑信号
        checkBox->disconnect();
        //------------------------
        delete checkBox;
    }
    m_startBoxMap.clear();
    delete ui;
}

void CanStatisticsWidget::initUi()
{
    QVector<int> colWidthVec = {76,76,87,97,113,103,125,128,95,117,68,94};
    for(int i =0;i<colWidthVec.size();++i)
    {
        ui->tableWidget->setColumnWidth(i,colWidthVec[i]);
    }
}

void CanStatisticsWidget::initSignal()
{
    ProjectObject &obj = AppSingleton<ProjectObject>::instance();
    connect(&obj,&ProjectObject::canNumChange,this,&CanStatisticsWidget::onCanNumChange);

    connect(this,&CanStatisticsWidget::updateBusLoad,this,&CanStatisticsWidget::onUpdateBusLoad,Qt::QueuedConnection);
    connect(this,&CanStatisticsWidget::updateDiscardFrame,this,&CanStatisticsWidget::onUpdateDiscardFrame,Qt::QueuedConnection);

    QTimer *updateTimer = new QTimer(this);
    connect(updateTimer,&QTimer::timeout,this,&CanStatisticsWidget::onUpdateTimerTimeout);
    updateTimer->start(1000);

    connect(&AppSingleton<PeriodicMsgReceiver>::instance(),&PeriodicMsgReceiver::readyRead,this,&CanStatisticsWidget::onDataFrameReadyRead);
    connect(&AppSingleton<DeviceLinkManager>::instance(),&DeviceLinkManager::realChnNumChanged,this,&CanStatisticsWidget::onRealChnNumChange);
    //处理：先连接绑定，后创建该窗口的情况
    int canNum = obj.getChannelNum(Channel::CanChannel);
    onCanNumChange(canNum);
}

//添加一行控件
void CanStatisticsWidget::addRowControl(int row)
{
    const QString vname = QString("CAN-%1").arg(row+1);
    ui->tableWidget->setCellWidget(row,0,createChannelCheckBox(vname));
    const int columnCount = ui->tableWidget->columnCount();
    for(int i =1;i<columnCount-1;++i)
    {
        QString text = "0";
        if(i==1) text="0%";
        else if(i+1==columnCount-1) text = "0/0";
        QTableWidgetItem *item = createTextItem(text);
        ui->tableWidget->setItem(row,i,item);
    }

    QPushButton *resetBtn = new QPushButton(tr("Reset"));
    connect(resetBtn,&QPushButton::clicked,[this,row](){
         m_canDataVec[row] = CanStatisticsData();
         updateRowData(row);
    });
    ui->tableWidget->setCellWidget(row,columnCount-1,resetBtn);
}

QCheckBox *CanStatisticsWidget::createChannelCheckBox(const QString &text)
{
    QCheckBox *box = new QCheckBox(text);
    m_startBoxMap.insert(text,box);
    connect(box,&QCheckBox::destroyed,[this,text](){
        m_startBoxMap.remove(text);
    });
    connect(box,&QCheckBox::clicked,this,&CanStatisticsWidget::onCheckBoxClicked);
    return box;
}

QTableWidgetItem *CanStatisticsWidget::createTextItem(const QString &text)
{
    QTableWidgetItem *item = new QTableWidgetItem(text);
    item->setFlags(item->flags() & ~Qt::ItemIsEditable);
    return item;
}

void CanStatisticsWidget::startStatistics(const QString &vname)
{
    bool flag = true;
    const QString rname = AppSingleton<DeviceLinkManager>::instance().getRealName(vname);
    if(rname.isEmpty())
    {
        flag = false;
    }
    flag = flag && setBusLoadCallback(rname);
    flag = flag && setDiscardFrameCallback(rname);
    if(flag)
    {
        int idx = parseVirtualName(vname).second;
        CanStatisticsData::allSendCounts[idx] = 0;
    }
    else
    {
        stopStatistics(vname);
        Q_ASSERT(m_startBoxMap.contains(vname));
        m_startBoxMap[vname]->setChecked(false);
        AppMessageBox::critical(this,tr("Execution Error"),QString(tr("Enable statistics for %1 failed,please check the device and try again.")).arg(vname));
    }
}

void CanStatisticsWidget::stopStatistics(const QString &vname)
{
    const QString rname = AppSingleton<DeviceLinkManager>::instance().getRealName(vname);
    if(rname.isEmpty()) return;

    unsetBusLoadCallback(rname);
    unsetDiscardFrameCallback(rname);
}

QPair<QString, int> CanStatisticsWidget::parseVirtualName(const QString &vname)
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

void CanStatisticsWidget::resetTableRowNum(int num)
{
    int count = ui->tableWidget->rowCount();
    ui->tableWidget->setRowCount(num);
    m_canDataVec.resize(num);
    if(num <= count) return;
    for(int i = count;i<num;++i)
    {
        addRowControl(i);
    }
}

void CanStatisticsWidget::resetCurveNum(int num)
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
            tc->setXAxisText(QString(tr("Bus Load : 0.00%")));
            tc->setFixedHeight(150);
            ui->curveLayout->addWidget(tc);
            m_busLoadCurveVec.push_back(tc);
        }
    }
}

void CanStatisticsWidget::updateRowData(int row)
{
    if(row<0 || row>=m_canDataVec.size()) return;
    const CanStatisticsData &data = m_canDataVec[row];
    ui->tableWidget->item(row,1)->setText(QString::number(data.busLoad)+"%");
    ui->tableWidget->item(row,2)->setText(QString::number(data.allSendCount));
    ui->tableWidget->item(row,3)->setText(QString::number(data.allRecvCount));
    ui->tableWidget->item(row,4)->setText(QString::number(data.stdFrameCount));
    ui->tableWidget->item(row,5)->setText(QString::number(data.fdFrmaeCount));
    ui->tableWidget->item(row,6)->setText(QString::number(data.standardFrameCount));
    ui->tableWidget->item(row,7)->setText(QString::number(data.extendedFrameCount));
    ui->tableWidget->item(row,8)->setText(QString::number(data.errorFrameCount));
    ui->tableWidget->item(row,9)->setText(QString::number(data.discardFrameCount));
    ui->tableWidget->item(row,10)->setText(QString("%1/%2").arg(QString::number(data.recCount),QString::number(data.tecCount)));
}

bool CanStatisticsWidget::setBusLoadCallback(const QString &rname)
{
    QByteArray tmp = rname.toLatin1();
    const wb_int8_t *chnName = tmp.data();
    int ret = 0;
    ret = wbEnableCanBusloadCal(chnName,1);
    if(ret==DEVICE_NOT_SUPORT)
    {
        QMessageBox::information(this,tr("Statistics Information"),tr("Your WizBus not support Statistics."));
        return false;
    }
    if(ret!=SUCCESS)
    {
        //QString log = QString("wbEnableCanBusloadCal(%1,%2) = %3").arg(chnName).arg(1).arg(ret);
        //ui->plainTextEdit->appendPlainText(log);
        return false;
    }
    ret = wbSetRecvBusLoadCallBackObj(chnName,std::bind(&CanStatisticsWidget::busLoadCbHelp,this,std::placeholders::_1,
                                                                                                 std::placeholders::_2,
                                                                                                 std::placeholders::_3));
    if(ret!=SUCCESS)
    {
        //QString log = QString("wbSetCanRecvBusloadCallBackObj(%1,...) = %2").arg(chnName).arg(ret);
        //ui->plainTextEdit->appendPlainText(log);
        return false;
    }
    return true;
}

bool CanStatisticsWidget::setDiscardFrameCallback(const QString &rname)
{
    QByteArray tmp = rname.toLatin1();
    const wb_int8_t *chnName = tmp.data();
    int ret = 0;
    ret = wbSetCanErrorCallBackObj(chnName,std::bind(&CanStatisticsWidget::discardFrameCbHelp,this,std::placeholders::_1,
                                                                                                   std::placeholders::_2,
                                                                                                   std::placeholders::_3,
                                                                                                   std::placeholders::_4,
                                                                                                   std::placeholders::_5));
    if(ret!=SUCCESS)
    {
        //QString log = QString("wbSetCanRecvBusloadCallBackObj(%1,...) = %2").arg(chnName).arg(ret);
        //ui->plainTextEdit->appendPlainText(log);
        return false;
    }
    return true;
}

void CanStatisticsWidget::unsetBusLoadCallback(const QString &rname)
{
    QByteArray tmp = rname.toLatin1();
    const wb_int8_t *chnName = tmp.data();
    int ret = 0;
    ret = wbEnableCanBusloadCal(chnName,0);
    qDebug() << __LINE__ << QString("wbEnableCanBusloadCal(%1,0) = %2").arg(chnName).arg(ret);
    ret = wbClearCanBusloadCallback(chnName);
    qDebug() << __LINE__ << QString("wbClearCanBusloadCallback(%1) = %2").arg(chnName).arg(ret);
}

void CanStatisticsWidget::unsetDiscardFrameCallback(const QString &rname)
{
    QByteArray tmp = rname.toLatin1();
    const wb_int8_t *chnName = tmp.data();
    int ret = 0;
    ret = wbClearCanErrorCallback(chnName);
    qDebug() << __LINE__ << QString("wbClearCanErrorCallback(%1) = %2").arg(chnName).arg(ret);
}

//回调函数，仅用于在sdk线程中发出信号给ui线程
void CanStatisticsWidget::busLoadCbHelp(float rate, wizbus::TIMESTAMP timestamp, char *portname)
{
    QDateTime dt = QDateTime::fromSecsSinceEpoch(timestamp.stamp.time_t);
    QTime time = dt.time();
    //qDebug() << timestamp.stamp.time_t << time << dt;
    int t = time.hour()*3600 + time.minute()*60 + time.second();
    double r = static_cast<double>(rate);
    emit updateBusLoad(QString(portname),t,r);
}

void CanStatisticsWidget::discardFrameCbHelp(quint8 rxnum, quint8 txnum, quint32 lostNum,wizbus::TIMESTAMP time, char *portname)
{
    Q_UNUSED(time)
    emit updateDiscardFrame(QString(portname),rxnum,txnum,lostNum);
}

// #include <QDateTime>
void CanStatisticsWidget::onCheckBoxClicked(bool checked)
{
    // qDebug() <<"tx cmd time:"<<QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss.zzz");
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
    // qDebug()<<"Function over time:"<<QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss.zzz");
}

void CanStatisticsWidget::onCanNumChange(int num)
{
    //如果num较小，就会删除行，删除前要全部关闭统计的回调
    int curRow = ui->tableWidget->rowCount();
    for(int i = curRow;i>num;--i)
    {
        QString vName = QString("CAN-%1").arg(i);
        stopStatistics(vName);
    }

    //处理帧统计
    resetTableRowNum(num);

    //处理负载率图表
    resetCurveNum(num);
}

void CanStatisticsWidget::onUpdateTimerTimeout()
{
    for(int i =0;i<m_canDataVec.size();++i)
    {
        updateRowData(i);
    }
}

void CanStatisticsWidget::onUpdateBusLoad(const QString &rname,int time,double value)
{
    auto pair = parseVirtualName(AppSingleton<DeviceLinkManager>::instance().getVirualName(rname));
    if(pair.first.isEmpty()) return;

    int idx = pair.second;
    m_canDataVec[idx].busLoad = value;

    //添加至曲线
    m_busLoadCurveVec[idx]->addData(time,m_canDataVec[idx].busLoad);
    m_busLoadCurveVec[idx]->setXAxisText(QString("Bus Load:%1%").arg(QString::number(m_canDataVec[idx].busLoad,'f',2)));
}

void CanStatisticsWidget::onUpdateDiscardFrame(const QString &rname,quint8 rxNum,quint8 txNum,int discardNum)
{
    auto [vName,idx] = parseVirtualName(AppSingleton<DeviceLinkManager>::instance().getVirualName(rname));
    if(vName.isEmpty()) return;

    m_canDataVec[idx].recCount = rxNum;
    m_canDataVec[idx].tecCount = txNum;
    m_canDataVec[idx].discardFrameCount += discardNum;
}

void CanStatisticsWidget::onDataFrameReadyRead(const std::vector<std::shared_ptr<BusDataFrame>> &dataframes)
{
    for(const auto &frame : dataframes)
    {
        if(!m_startBoxMap.contains(frame->vChnName) || !m_startBoxMap[frame->vChnName]->isChecked()) continue;
        auto pair = parseVirtualName(frame->vChnName);
        if(pair.first == "CAN")
        {
            CanStatisticsData &d = m_canDataVec[pair.second];
            d.allSendCount += CanStatisticsData::allSendCounts[pair.second].exchange(0);
            if(!frame->rxMsg->isTx) ++d.allRecvCount;
            frame->rxMsg->option.CanOption.option & 0x80 ? ++d.fdFrmaeCount : ++d.stdFrameCount;
            (frame->rxMsg->m_Id.canId & 0x1FFFF800U) ? ++d.extendedFrameCount : ++d.standardFrameCount;
            if(frame->rxMsg->m_errCode.errCode != WB_SUCCESS) ++d.errorFrameCount;
        }
    }
}

void CanStatisticsWidget::onRealChnNumChange()
{
    QList<Channel> realChnList = AppSingleton<DeviceLinkManager>::instance().getValidChnList();
    for(auto it = m_startBoxMap.begin();it!=m_startBoxMap.end();++it)
    {
        QString vName = it.key();
        QCheckBox *box = it.value();

        if(box->isChecked())
        {
            QString rName = AppSingleton<DeviceLinkManager>::instance().getRealName(vName);
            bool isConnect = false;
            for(int i =0; i<realChnList.size();++i)
            {
                if(Channel(Channel::CanChannel,rName) == realChnList[i])
                {
                    isConnect = true;
                    break;
                }
            }

            //处理选中但设备被拔的情况
            if(!isConnect)
            {
                box->setChecked(false);
                emit box->clicked(false);
            }
        }
    }
}
