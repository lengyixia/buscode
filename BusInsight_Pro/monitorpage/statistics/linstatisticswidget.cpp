#include "linstatisticswidget.h"
#include "ui_linstatisticswidget.h"
#include "projectobject.h"
#include "devicelinkmanager.h"
#include "appmessagebox.h"
#include "busdataframe.h"
#include "periodicmsgreceiver.h"

#include <QDebug>
#include <QTimer>
#include <QCheckBox>
#include <QPushButton>

#include "wizbus_error.h"
#include "wizbus_lin.h"
#include "wizbus_basic_c++.h"

LinStatisticsWidget::LinStatisticsWidget(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::LinStatisticsWidget)
{
    ui->setupUi(this);
    initUi();
    initSignal();
}

LinStatisticsWidget::~LinStatisticsWidget()
{
    for(auto &checkBox : m_startBoxMap)
    {
        const QString vName = checkBox->text();
        stopStatistics(vName);

        //手动释放m_startBoxMap中得checkbox所占用得内存（jyq）
        delete checkBox;
    }
    m_startBoxMap.clear();
    delete ui;
}

void LinStatisticsWidget::initUi()
{
    QVector<int> colWidthVec = {76,87,97,95,117,94};
    for(int i =0;i<colWidthVec.size();++i)
    {
        ui->tableWidget->setColumnWidth(i,colWidthVec[i]);
    }
}

void LinStatisticsWidget::initSignal()
{
    ProjectObject &obj = AppSingleton<ProjectObject>::instance();
    connect(&obj,&ProjectObject::linNumChange,this,&LinStatisticsWidget::onLinNumChange);

    connect(this,&LinStatisticsWidget::updateDiscardFrame,this,&LinStatisticsWidget::onUpdateDiscardFrame,Qt::QueuedConnection);

    QTimer *updateTimer = new QTimer(this);
    connect(updateTimer,&QTimer::timeout,this,&LinStatisticsWidget::onUpdateTimerTimeout);
    updateTimer->start(1000);

    connect(&AppSingleton<PeriodicMsgReceiver>::instance(),&PeriodicMsgReceiver::readyRead,this,&LinStatisticsWidget::onDataFrameReadyRead);
    connect(&AppSingleton<DeviceLinkManager>::instance(),&DeviceLinkManager::realChnNumChanged,this,&LinStatisticsWidget::onRealChnNumChange);
    //处理：先连接绑定，后创建该窗口的情况
    int linNum = obj.getChannelNum(Channel::LinChannel);
    onLinNumChange(linNum);
}

//添加一行控件
void LinStatisticsWidget::addRowControl(int row)
{
    const QString vname = QString("LIN-%1").arg(row+1);
    ui->tableWidget->setCellWidget(row,0,createChannelCheckBox(vname));
    const int columnCount = ui->tableWidget->columnCount();
    for(int i =1;i<columnCount-1;++i)
    {
        QTableWidgetItem *item = createTextItem("0");
        ui->tableWidget->setItem(row,i,item);
    }

    QPushButton *resetBtn = new QPushButton(tr("Reset"));
    connect(resetBtn,&QPushButton::clicked,[this,row](){
         m_linDataVec[row] = LinStatisticsData();
         updateRowData(row);
    });
    ui->tableWidget->setCellWidget(row,columnCount-1,resetBtn);
}

QCheckBox *LinStatisticsWidget::createChannelCheckBox(const QString &text)
{
    QCheckBox *box = new QCheckBox(text);
    m_startBoxMap.insert(text,box);
    connect(box,&QCheckBox::destroyed,[this,text](){
        m_startBoxMap.remove(text);
    });
    connect(box,&QCheckBox::clicked,this,&LinStatisticsWidget::onCheckBoxClicked);
    return box;
}

QTableWidgetItem *LinStatisticsWidget::createTextItem(const QString &text)
{
    QTableWidgetItem *item = new QTableWidgetItem(text);
    item->setFlags(item->flags() & ~Qt::ItemIsEditable);
    return item;
}

void LinStatisticsWidget::startStatistics(const QString &vname)
{
    bool flag = true;
    const QString rname = AppSingleton<DeviceLinkManager>::instance().getRealName(vname);
    if(rname.isEmpty())
    {
        flag = false;
    }
    flag = flag && setDiscardFrameCallback(rname);
    if(!flag)
    {
        stopStatistics(vname);
        Q_ASSERT(m_startBoxMap.contains(vname));
        m_startBoxMap[vname]->setChecked(false);
        AppMessageBox::critical(this,tr("Execution Error"),QString(tr("Enable statistics for %1 failed,please check the device and try again.")).arg(vname));
    }
}

void LinStatisticsWidget::stopStatistics(const QString &vname)
{
    const QString rname = AppSingleton<DeviceLinkManager>::instance().getRealName(vname);
    if(rname.isEmpty()) return;

    unsetDiscardFrameCallback(rname);
}

QPair<QString, int> LinStatisticsWidget::parseVirtualName(const QString &vname)
{
    QPair<QString,int> res;
    QStringList list = vname.split("-");
    if(list.size()!=2) return res;
    bool ok = false;
    int idx = list[1].toInt(&ok)-1;
    if(!ok || idx >= m_linDataVec.size()) return res;
    res.first = list[0];
    res.second = idx;
    return res;
}

void LinStatisticsWidget::updateRowData(int row)
{
    if(row<0 || row>=m_linDataVec.size()) return;
    ui->tableWidget->item(row,1)->setText(QString::number(m_linDataVec[row].allSendCount));
    ui->tableWidget->item(row,2)->setText(QString::number(m_linDataVec[row].allRecvCount));
    ui->tableWidget->item(row,3)->setText(QString::number(m_linDataVec[row].errorFrameCount));
    ui->tableWidget->item(row,4)->setText(QString::number(m_linDataVec[row].discardFrameCount));
}

bool LinStatisticsWidget::setDiscardFrameCallback(const QString &rname)
{
//    QByteArray tmp = rname.toLatin1();
//    const wb_int8_t *chnName = tmp.data();
//    int ret = 0;
//    ret = wbSetCanErrorCallBackObj(chnName,std::bind(&LinStatisticsWidget::discardFrameCbHelp,this,std::placeholders::_1,
//                                                                                                   std::placeholders::_2,
//                                                                                                   std::placeholders::_3,
//                                                                                                   std::placeholders::_4,
//                                                                                                   std::placeholders::_5));
//    if(ret!=SUCCESS)
//    {
//        //QString log = QString("wbSetCanRecvBusloadCallBackObj(%1,...) = %2").arg(chnName).arg(ret);
//        //ui->plainTextEdit->appendPlainText(log);
//        return false;
//    }
    return true;
}

void LinStatisticsWidget::unsetDiscardFrameCallback(const QString &rname)
{
//    QByteArray tmp = rname.toLatin1();
//    const wb_int8_t *chnName = tmp.data();
//    int ret = 0;
//    ret = wbClearCanErrorCallback(chnName);
//    qDebug() << __LINE__ << QString("wbClearCanErrorCallback(%1) = %2").arg(chnName).arg(ret);
}

void LinStatisticsWidget::discardFrameCbHelp(quint8 rxnum, quint8 txnum, quint32 lostNum,wizbus::TIMESTAMP time, char *portname)
{
    emit updateDiscardFrame(QString(portname),lostNum);
}

void LinStatisticsWidget::onCheckBoxClicked(bool checked)
{
    qDebug() << __func__ << checked;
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

void LinStatisticsWidget::onLinNumChange(int num)
{
    //处理帧统计
    int count = ui->tableWidget->rowCount();
    ui->tableWidget->setRowCount(num);
    m_linDataVec.resize(num);
    if(num <= count) return;
    for(int i = count;i<num;++i)
    {
        addRowControl(i);
    }
}

void LinStatisticsWidget::onUpdateTimerTimeout()
{
    for(int i =0;i<m_linDataVec.size();++i)
    {
        updateRowData(i);
    }
}

void LinStatisticsWidget::onUpdateDiscardFrame(const QString &rname, int discardNum)
{
    auto pair = parseVirtualName(AppSingleton<DeviceLinkManager>::instance().getVirualName(rname));
    if(pair.first.isEmpty()) return;

    m_linDataVec[pair.second].discardFrameCount += discardNum;
}

void LinStatisticsWidget::onDataFrameReadyRead(const std::vector<std::shared_ptr<BusDataFrame>> &dataframes)
{
    for(const auto &frame : dataframes)
    {
        if(!m_startBoxMap.contains(frame->vChnName) || !m_startBoxMap[frame->vChnName]->isChecked()) continue;
        auto pair = parseVirtualName(frame->vChnName);
        if(pair.first == "LIN")
        {
            LinStatisticsData &d = m_linDataVec[pair.second];
            frame->rxMsg->isTx ? ++d.allSendCount : ++d.allRecvCount;
            if(frame->rxMsg->m_errCode.errCode != WB_SUCCESS) ++d.errorFrameCount;
        }
    }
}

void LinStatisticsWidget::onRealChnNumChange()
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
                if(Channel(Channel::LinChannel,rName) == realChnList[i])
                {
                    isConnect = true;
                    break;
                }
            }

            //处理选中但设备被拔的情况
            if(!isConnect)
            {
                box->setChecked(false);
                onCheckBoxClicked(false);
            }
        }
    }
}
