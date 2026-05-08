#include "datawindow.h"
#include "framedata.h"
#include "utils.h"
#include "signaldisplaydialog.h"

#include <QMenu>
#include <QToolBar>
#include <QPushButton>
#include <QApplication>
#include "databasemanager.h"
#include <QLayout>
#include <QTimer>
#include <QHeaderView>
#include "appmessagebox.h"
#include "ethernetarxmlfile.h"
#include "someipmanager.h"
#include "someiphelp.h"
#include "autosararxmllib.h"
#include "AutosarArxmlHandle.h"
#include "etharxmlserviceinfo.h"

#define  ROW_HEIGHT 30

#define RESTORE_FILENAME Qt::UserRole + 1
#define RESTORE_CPPSTRUCT Qt::UserRole + 2
#define RESTORE_FIELDNAME Qt::UserRole + 3
#define RESTORE_SERVICENAME Qt::UserRole + 4

Q_DECLARE_METATYPE(std::shared_ptr<Cpp>)


extern bool isChinese;
Q_GLOBAL_STATIC_WITH_ARGS(QPixmap,grey,(QPixmap(":/resource/images/monitorpage/lamp_grey.png").scaled(ROW_HEIGHT-5,ROW_HEIGHT-5,Qt::IgnoreAspectRatio,Qt::TransformationMode::SmoothTransformation)))
Q_GLOBAL_STATIC_WITH_ARGS(QPixmap,green,(QPixmap(":/resource/images/monitorpage/lamp_green.png").scaled(ROW_HEIGHT-5,ROW_HEIGHT-5,Qt::IgnoreAspectRatio,Qt::TransformationMode::SmoothTransformation)))
Q_GLOBAL_STATIC_WITH_ARGS(QPixmap,red,(QPixmap(":/resource/images/monitorpage/lamp_red.png").scaled(ROW_HEIGHT-5,ROW_HEIGHT-5,Qt::IgnoreAspectRatio,Qt::TransformationMode::SmoothTransformation)))

QString disable = "QProgressBar {\
    border: 2px solid ;\
    border-radius: 4px;\
    text-align: center;\
    color:black;\
}"
    "QProgressBar::chunk{"
    "border-radius: 4px; "
    "background-color:grey;\
}";
QString enable = "QProgressBar {\
    border: 2px solid ;\
    border-radius: 4px;\
    text-align: center;\
    color:black;\
}"
    "QProgressBar::chunk{"
    "border-radius: 4px; "
    "background-color:green;\
}";

//const QStringList DataWindow::headerLabel = {tr("Channel"),tr("Name"), tr("Value"), tr("Unit"), tr("Raw Value"), tr("Value Bar")};
const char *DataWindow::dataWindow = "DataWindow";


DataWindow::DataWindow(QWidget *parent)
    : QWidget(parent)
{
    mainlayout = new QVBoxLayout(this);
    mainlayout->setMargin(0);
    mainlayout->setSpacing(0);
    mainlayout->addWidget(createToolBar());
    mainlayout->addWidget(createCoreWidget());
    /// @date: 2023.03.24 change by laiyh
    /// @brief:窗口初始大小位置调节
    setGeometry(QRect(200, 50, 800, 300));

    menu = new QMenu(this);
    add = menu->addAction(tr("Add Signal"));
    remove = menu->addAction(tr("Delete Signal"));
    connect(add, &QAction::triggered, this, &DataWindow::addSignal);
    connect(remove, &QAction::triggered, this, &DataWindow::deleteSignal);

    checkValidTime=new QTimer(this);
    checkValidTime->callOnTimeout(this,[&](){
        auto iter=delayTimeMap.begin();
        setUpdatesEnabled(false); //批量刷新，先冻结页面显示
        for(;iter != delayTimeMap.end();iter++)
        {
            quint64 curms=QDateTime::currentMSecsSinceEpoch();
            auto & pair=iter.value();
            if(curms-pair.lastFrushTime>2000)
            {
                switch(pair.widgetType)
                {
                case LedWidget:
                {
                   MLabel* lb=qobject_cast<MLabel*>(pair.widget);
                    if(lb)
                    {
                        lb->setState(boost::indeterminate);
                    }
                }
                break;
                case ProgressBarWidget:
                {
                    MProgress* bar=qobject_cast<MProgress*>(pair.widget);
                    if(bar)
                    {
                        bar->setEnable(false);

                    }
                }
                }
            }
        }
        setUpdatesEnabled(true); //最后统一刷新
    });   
    checkValidTime->start(1000);

    refreshTimer.setInterval(100);
    qRegisterMetaType<std::shared_ptr<Cpp>>("std::shared_ptr<Cpp>");
    connect(&refreshTimer,&QTimer::timeout,this,&DataWindow::processData);
    connect(pMsgReciever,&PeriodicMsgReceiver::readyRead,this,&DataWindow::onDataFrameReadyRead);
    refreshTimer.start();

    auto someIpManager{SomeIpManager::Instance()};
    connect(someIpManager, &SomeIpManager::sigRecvFieldValue, this, [this](ServiceId serviceId,MethodId method,const QString& fieldName,const QByteArray&,int status){
        onSigRecvFieldValue(serviceId, method, QString(fieldName), status);
    });

    connect(someIpManager, &SomeIpManager::sigUpDateFieldData, this, [this](ServiceId serviceId,MethodId method,const QString& fieldName,int status){
        onSigRecvFieldValue(serviceId, method, QString(fieldName), status);
    });
}

DataWindow::~DataWindow()
{
    qDebug() << __func__;
}

QList<QPair<QString, QString> > DataWindow::getChannelAndSignals()
{
    QList<QPair<QString,QString>> list;
    for(int i =0;i<tableWidget->rowCount();++i)
    {
        const QString chnName{tableWidget->item(i,0)->text()};
        const QString sigName{tableWidget->item(i,1)->text()}; // servicename-instancename.fieldname.item ...
        const QString fileName{tableWidget->item(i,1)->data(RESTORE_FILENAME).toString()};
        const QString fieldName{tableWidget->item(i,1)->data(RESTORE_FIELDNAME).toString()};
        list.append(qMakePair(chnName, sigName + ":" + fileName + ":" + fieldName));
    }
    return list;
}

void DataWindow::addNewSignals(const QList<std::pair<QString, SigInfo> > &sigList, bool status = false)
{
    bool hasRepeat = false;
    for(int i =0;i<sigList.size();++i)
    {
        const QString& chnname = sigList[i].first;
        if (chnname == "Eth")
        {
            const QString& signame = sigList[i].second.m_sigName;
            const QString& servicename = sigList[i].second.m_serviceName;
            // SOME/IP realName就是节点路径
            const QString realname = QString("%1-%2").arg(servicename, signame);
            if(signalRowMap.contains(realname))
            {
                hasRepeat = true;
                continue;
            }
            QString instanceName = sigList[i].second.m_sigName.split('.').at(0);
            if(!SomeIpManager::Instance()->isInstanceExisting( sigList[i].second.m_fileName,instanceName))
            {
                QMessageBox::warning(this,tr("Warning"),tr("The instance that this property is part of hasn't been set up yet. Please set it up first."));
                return;
            }
            addTableWidgetItem(chnname, sigList[i].second);
        }
        else
        {
            const QString& signame = sigList[i].second.m_sigName;
            const QString& fname = sigList[i].second.m_fileName;
            const QString realname = QString("%1:%2").arg(chnname,fname+"-"+signame);
            if(signalRowMap.contains(realname))
            {
                hasRepeat = true;
                continue;
            }
            addTableWidgetItem(chnname,sigList[i].second);
        }

    }
    if(hasRepeat && !status)
    {
        AppMessageBox::information(this,tr("Tip"),tr("There are added signals that have been ignored."));
    }
}

void DataWindow::addselectSignal(const QString &chnname, const QString &frameName, const QString & sigName)
{
    QList<std::pair<QString,SigInfo>> sigList;
    std::pair<QString,SigInfo> pair;
    pair.first = chnname;
    pair.second.m_sigName = sigName;
    pair.second.m_fileName = frameName;
    sigList.append(pair);
    addNewSignals(sigList);
}

void DataWindow::onSigRecvFieldValue(ServiceId serviceId, MethodId method, const QString &fieldName,int)
{
    Q_UNUSED(serviceId);
    Q_UNUSED(method);
    if(!AppSingleton<ProjectObject>::instance().isRunning())
        return;
    auto someIpManager{SomeIpManager::Instance()};
    auto arxmlFilePath{someIpManager->ServiceIdOfFileName[serviceId]};
    auto service{AppSingleton<ArxmlServiceInfo>::instance().getServiceNameByServiceId(serviceId)};
    auto key{service + "." + fieldName};
    m_mutex.lock();
    // 接收到一帧field由于里面包含许多元素，因此通过fileItemMap查询这阵field包含了哪些元素，将元素添加到m_dealingField进行处理
    if (fileItemMap.contains(QString("%1.%2").arg(service.data(), fieldName)))
    {
        auto items = fileItemMap[QString("%1.%2").arg(service.data(), fieldName)];
        for (const auto &item: items)
        {
            m_dealingField.insert(item);
        }
    }
    m_mutex.unlock();
}

void DataWindow::addSignal()
{
    auto sigInfoList = AppSingleton<SignalDisplayDialog>::instance().getBaseFrameSignalInfo();
    addNewSignals(sigInfoList);
}

void DataWindow::deleteSignal()
{
    int row = tableWidget->currentRow();
    if(row == -1) return;

    QString title = "Delete Signal";
    QString content = "Signal will be deleted.Continue?";
    ButtonNames btnNames;

    if(isChinese)
    {
        title = "删除";
        content = "信号将删除，是否继续？";
        btnNames<<qMakePair(QString("确定"),ButtonValue::Yes)<<qMakePair(QString("取消"),ButtonValue::Cacel);
    }
    else
        btnNames<<qMakePair(QString("Yes"),ButtonValue::Yes)<<qMakePair(QString("Cancel"),ButtonValue::Cacel);

    int ret = AppMessageBox::warning(this,tr("Delete Signal"),content,btnNames);
    if(ret != ButtonValue::Yes) return;

    const QString chnName = tableWidget->item(row,0)->text();
    const QString sigName = tableWidget->item(row,1)->text();
    QString fname=sigName.split("-").at(0);
    const QString realName = chnName + ":" + sigName;
    delayTimeMap.remove(realName);
    tableWidget->removeRow(row);   
    QPair p{chnName,fname};
    auto iter=m_dealingFrame.find(p);
    if(iter!=m_dealingFrame.end())
    {
        const QString sigName = tableWidget->item(row,1)->text();
        QString fname=sigName.split("-").at(0);
        const QString realName = chnName + ":" + sigName;
        tableWidget->removeRow(row);
        delayTimeMap.remove(realName);
        QPair p{chnName,fname};
        auto iter=m_dealingFrame.find(p);
        if(iter!=m_dealingFrame.end())
        {
            iter->sigsAdded.remove(realName);
            if(iter->sigsAdded.isEmpty())
                m_dealingFrame.remove(p);
        }

        //重新建立映射
        signalRowMap.clear();
        for(int i=0;i<tableWidget->rowCount();i++)
        {
            const QString cn = tableWidget->item(i,0)->text();
            const QString sn = tableWidget->item(i,1)->text();
            const QString rn = cn + ":" + sn;
            signalRowMap.insert(rn,i);
        }
    }
    else
    {
        QString fieldName {tableWidget->item(row, 1)->data(RESTORE_FIELDNAME).toString()};
        auto serviceName {tableWidget->item(row, 1)->data(RESTORE_SERVICENAME).toString()};
        QString realName = tableWidget->item(row, 1)->text();
        tableWidget->removeRow(row);
        delayTimeMap.remove(realName);
        fileItemMap[QString("%1.%2").arg(serviceName, fieldName)].remove(realName);
        fieldRowMap.clear();
        for(int i=0;i<tableWidget->rowCount();i++)
        {
            QString itemPath = tableWidget->item(i, 1)->text();
            QString fieldName{tableWidget->item(i,1)->data(RESTORE_FIELDNAME).toString()};
            auto serviceName{tableWidget->item(i,1)->data(RESTORE_SERVICENAME).toString()};
            fieldRowMap[itemPath].push_back(i);
        }
    }
}

void DataWindow::deleteAllsignal()
{
    if(tableWidget->rowCount() == 0)
    {
        return;
    }

    QString title = "Delete Signal";
    QString content = "ALL signal will be deleted.Continue?";
    ButtonNames btnNames;

    if(isChinese)
    {
        title = "删除";
        content = "所有信号将被删除，是否继续？";
        btnNames<<qMakePair(QString("确定"),ButtonValue::Yes)<<qMakePair(QString("取消"),ButtonValue::Cacel);
    }
    else
        btnNames<<qMakePair(QString("Yes"),ButtonValue::Yes)<<qMakePair(QString("Cancel"),ButtonValue::Cacel);

    auto ret = AppMessageBox::warning(this,tr("Delete Signal"),content,btnNames);
    if(ret != ButtonValue::Yes) return;
    // 循环删除所有行
    while (tableWidget->rowCount() > 0)
    {
        const QString chnName = tableWidget->item(0, 0)->text();
        const QString sigName = tableWidget->item(0, 1)->text();
        const QString realName = chnName + ":" + sigName;
        tableWidget->removeRow(0);
        delayTimeMap.remove(realName);
    }
    signalRowMap.clear();
    fieldRowMap.clear();
    m_dealingFrame.clear();
    fileItemMap.clear();
}

void DataWindow::findSignal()
{
    auto sigInfoList = AppSingleton<SignalDisplayDialog>::instance().getBaseSignalInfo();
    if(sigInfoList.isEmpty()) return;
    const auto &[vName,sigInfo] = sigInfoList.last();
    const QString rName = QString("%1:%2").arg(vName,sigInfo.m_sigName);

    for(int i =0;i<tableWidget->rowCount();++i)
    {
        const QString chnName = tableWidget->item(i,0)->text();
        const QString sigName = tableWidget->item(i,1)->text();
        if(chnName + ":" + sigName == rName)
        {
            QModelIndex modelIdx = tableWidget->model()->index(i,0);
            tableWidget->scrollTo(modelIdx);
            tableWidget->selectRow(i);
            return;
        }
    }
    AppMessageBox::information(this,tr("Find failed"),QString(tr("There is no signal for %1")).arg(rName));
}

QWidget* DataWindow::createToolBar()
{
    const int size = qApp->style()->pixelMetric(QStyle::PM_SmallIconSize);
    QToolBar *toolBar = new QToolBar(this);
    toolBar->setToolButtonStyle(Qt::ToolButtonIconOnly);
    toolBar->setIconSize(QSize(size, size));

    QAction *action = toolBar->addAction(QIcon(":/resource/images/monitorpage/addSignal.png"),tr("Add Signal"));
    connect(action,&QAction::triggered,this,&DataWindow::addSignal);

    action = toolBar->addAction(QIcon(":/resource/images/monitorpage/deleteSignal.png"),tr("Delete Selected Signal"));
    connect(action,&QAction::triggered,this,&DataWindow::deleteSignal);

    action = toolBar->addAction(QIcon(":/resource/images/monitorpage/deleteAllSignal.png"),tr("Delete All Signal"));
    connect(action,&QAction::triggered,this,&DataWindow::deleteAllsignal);

    QAction *findAct = toolBar->addAction(QIcon(":/resource/images/allused/find.png"),tr("Search Signals"));
    connect(findAct,&QAction::triggered,this,&DataWindow::findSignal);

    return toolBar;
}

QWidget* DataWindow::createCoreWidget()
{
    tableWidget = new QTableWidget(this);
    tableWidget->setInputMethodHints(Qt::ImhHiddenText);
    tableWidget->setSelectionBehavior(QAbstractItemView::SelectRows);
    tableWidget->setStyleSheet("selection-background-color:#0078D7");

    if (tableWidget->columnCount() < 6)
        tableWidget->setColumnCount(6);

    for(int i = 0;i < 6; i++) {
        tableWidget->setHorizontalHeaderItem(i, new QTableWidgetItem());
        tableWidget->horizontalHeaderItem(i)->setText(header[i]);
    }

    tableWidget->horizontalHeader()->setSectionResizeMode(0, QHeaderView::ResizeToContents);
    tableWidget->horizontalHeader()->setSectionResizeMode(2, QHeaderView::ResizeToContents);
    tableWidget->horizontalHeader()->setSectionResizeMode(3, QHeaderView::ResizeToContents);
    tableWidget->horizontalHeader()->setSectionResizeMode(4, QHeaderView::ResizeToContents);
    tableWidget->horizontalHeader()->setSectionResizeMode(5, QHeaderView::Stretch);

    tableWidget->setObjectName(QStringLiteral("tableWidget"));
    tableWidget->setContextMenuPolicy(Qt::CustomContextMenu );

    tableWidget->verticalHeader()->setSectionResizeMode(QHeaderView::Fixed);
    tableWidget->verticalHeader()->setDefaultSectionSize(16);
    tableWidget->verticalHeader()->setMinimumWidth(24);
    tableWidget->horizontalHeader()->setStretchLastSection(true);

    connect(tableWidget, SIGNAL(customContextMenuRequested(QPoint)), this, SLOT(customMenuRequested(QPoint)));
    return tableWidget;
}

void DataWindow::addTableWidgetItem(const QString &vname, const SigInfo &siginfo)
{
    const QString signame=siginfo.m_sigName;

    QString realname{vname == "Eth"? (QString("%1-%2").arg(siginfo.m_serviceName, siginfo.m_sigName)): QString("%1:%2").arg(vname,siginfo.m_fileName+"-"+signame)};
    int row = tableWidget->rowCount();

    if(!siginfo.m_isField)
    {
        std::tuple<bool,double,double,QString,double,char,double> sigInfo;
        ChannelType type = Channel::getTypeByStr(vname);
        if(type == CAN) sigInfo = getCanSignalInfo(vname,signame);
        else if(type == LIN) sigInfo = getLinSignalInfo(vname,signame);
        else if(type == FLEXRAY) sigInfo = getFxrSignalInfo(vname,signame);
        else Q_ASSERT(false);

        /// @date: 2026.05.06 change by mahg
        /// @brief:不需要的变量用占位符忽略
        auto &[flag,min,max,unit,rawvalue,_,phyvalue] = sigInfo;
        if(!flag) return;

        tableWidget->insertRow(row);
        signalRowMap.insert(realname,row);
        tableWidget->setRowHeight(row,ROW_HEIGHT);
        tableWidget->setItem(row,0,new QTableWidgetItem(vname));
        tableWidget->setItem(row,1,new QTableWidgetItem(siginfo.m_fileName+"-"+signame));
        tableWidget->setItem(row,2,new QTableWidgetItem(""));
        tableWidget->setItem(row,3,new QTableWidgetItem(unit.isEmpty()?"-":unit));
        tableWidget->setItem(row,4,new QTableWidgetItem(QString::number(rawvalue,'f',6)));
        QPair p(vname,siginfo.m_fileName);
        m_dealingFrame[p].sigsAdded.insert(realname);
        if(min==0 && max==1)
        {
            MLabel* light=new MLabel;
            light->setAlignment(Qt::AlignCenter);
            tableWidget->setCellWidget(row,5,light);
            delayTimeMap.insert(realname,Witem{light,LedWidget});
        }
        else
        {
            MProgress* bar=new MProgress;
            bar->setMinimum(0);
            bar->setMaximum(100);
            unsigned int percentage=MProgress::calculatePercentage((unsigned long long)phyvalue,(unsigned long long)min,(unsigned long long)max);
            bar->setValue(percentage);
            bar->setEnable(false);
            tableWidget->setCellWidget(row,5,bar);
            delayTimeMap.insert(realname,Witem{bar,ProgressBarWidget});
        }
    }
    else
    {
        QString instanceName=siginfo.m_sigName.split('.').at(0);

        std::tuple<bool, double, double, QMap<int, QString> > description;
        bool flag=getSomeipPropertyDescription(siginfo.m_cpp,description);
        if(!flag)
            return;
        double lowerLimit=std::get<1>(description);
        double upperLimit=std::get<2>(description);
        QMap<int,QString> textTable=std::get<3>(description);
        tableWidget->insertRow(row);
        fieldRowMap[realname].push_back(row);
        fileItemMap[QString("%1.%2").arg(siginfo.m_serviceName, siginfo.m_fieldName)].insert(realname);
        tableWidget->setRowHeight(row,ROW_HEIGHT);
        tableWidget->setItem(row,0,new QTableWidgetItem(vname));
        tableWidget->setItem(row,1,new QTableWidgetItem(realname));
        tableWidget->item(row,1)->setData(RESTORE_FILENAME,siginfo.m_fileName);
        tableWidget->item(row,1)->setData(RESTORE_CPPSTRUCT,QVariant::fromValue(siginfo.m_cpp));
        tableWidget->item(row,1)->setData(RESTORE_FIELDNAME,QVariant::fromValue(siginfo.m_fieldName));
        auto interfacePtr{AppSingleton<ArxmlServiceInfo>::instance().getInterfaceInformationByIName(siginfo.m_fileName, siginfo.m_serviceName)};
        if (!interfacePtr) return;
        tableWidget->item(row,1)->setData(RESTORE_SERVICENAME,interfacePtr->shortName.data());
        tableWidget->setItem(row,2,new QTableWidgetItem(""));
        tableWidget->setItem(row,3,new QTableWidgetItem("-"));
        tableWidget->setItem(row,4,new QTableWidgetItem(QString::number(lowerLimit)));

        if(lowerLimit==0&&upperLimit==1)
        {
            MLabel* light=new MLabel;
            light->setAlignment(Qt::AlignCenter);
            tableWidget->setCellWidget(row,5,light);
            delayTimeMap.insert(realname,Witem{light,LedWidget});
        }
        else
        {
            MProgress* bar=new MProgress;
            bar->setMinimum(0);
            bar->setMaximum(100);
            unsigned int percentage=MProgress::calculatePercentage((unsigned long long)lowerLimit,(unsigned long long)lowerLimit,(unsigned long long)upperLimit);
            bar->setValue(percentage);
            bar->setEnable(false);
            tableWidget->setCellWidget(row,5,bar);
            delayTimeMap.insert(realname,Witem{bar,ProgressBarWidget});
        }
    }
}

void DataWindow::customMenuRequested(QPoint pos)
{
    (tableWidget->indexAt(pos).isValid() == true) ? remove->setEnabled(true) : remove->setEnabled(false);
    menu->popup(tableWidget->mapToGlobal(pos));
}

void DataWindow::onDataFrameReadyRead(const PDataFrames &dataframes)
{
    for(const auto &dataframe: *dataframes)
    {
        QPair key(dataframe->vChnName,dataframe->getFrameName());
        if(m_dealingFrame.contains(key))
        {
            m_dealingFrame[key].framedata=dataframe;
        }
    }
}

void DataWindow::processData()
{
    setUpdatesEnabled(false);
    for(auto& dealingFrame: m_dealingFrame)
    {
        if (!dealingFrame.framedata)
            continue;
        auto& mp{dealingFrame.framedata->getSigMap()};
        for(auto it = mp.begin();it!=mp.end();++it)
        {
            appendOneSignal(QString("%1:%2-%3").arg(dealingFrame.framedata->vChnName,dealingFrame.framedata->getFrameName(),it.key()),it.value());
        }
        dealingFrame.framedata.reset();
    }

    m_mutex.lock();
    auto dealingFields{m_dealingField};
    m_dealingField.clear();
    m_mutex.unlock();
    for (const auto &dealingField: dealingFields)
    {
        auto valueRows{fieldRowMap[dealingField]};
        for (const auto &row: valueRows)
        {
            auto chnItem=tableWidget->item(row,0);
            if (chnItem->text() != "Eth")
                continue;
            auto sigItem=tableWidget->item(row,1);
            QString chnName=chnItem->text();
            QString sigPath=sigItem->text();

            QWidget* cell=tableWidget->cellWidget(row,5);
            MLabel *label=qobject_cast<MLabel*>(cell);

            auto iter=delayTimeMap.find(dealingField);
            if(iter!=delayTimeMap.end())
                iter.value().lastFrushTime=QDateTime::currentMSecsSinceEpoch();

            auto cpp=sigItem->data(RESTORE_CPPSTRUCT).value<std::shared_ptr<Cpp>>();
            if(!cpp)
                return;
            auto phyvalue=cpp->getPhyValue().getValueNum();
            tableWidget->item(row,2)->setText(QString::number(cpp->getPhyValue().getValueNum()));
            tableWidget->item(row,4)->setText(QString::fromStdString(cpp->getRawValueNum()));
            if(label)
            {
                label->setState((int)phyvalue==1?true:false);
            }
            else
            {
                MProgress* bar=qobject_cast<MProgress*>(cell);
                if(bar)
                {

                    unsigned int barValue=MProgress::calculatePercentage(phyvalue,cpp->dataConstrs->lowerLimit,cpp->dataConstrs->upperLimit);
                    bar->setValue(barValue);
                    bar->setEnable(true);
                }
            }
        }
    }
    setUpdatesEnabled(true);

}

void DataWindow::appendOneSignal(const QString &sigName, const SigValueInfo &sigInfo)
{
    int index=signalRowMap.value(sigName,-1);
    if(index<0) return;

    tableWidget->item(index,2)->setText(sigInfo.valueString);
    tableWidget->item(index,4)->setText(QString::number(sigInfo.rawValue));
    QWidget* cell=tableWidget->cellWidget(index,5);
    MLabel *label=qobject_cast<MLabel*>(cell);

    auto iter=delayTimeMap.find(sigName);
    if(iter!=delayTimeMap.end())
        iter.value().lastFrushTime=QDateTime::currentMSecsSinceEpoch();
    if(label)
    {
        label->setState(sigInfo.rawValue==1?true:false);
    }
    else
    {
        MProgress* bar=qobject_cast<MProgress*>(cell);
        if(bar)
        {
            ChannelType type = Channel::getTypeByStr(sigName);
            QStringList sigNameList=sigName.split(":");
            if(sigNameList.size()<1)
                return;
            QString realChnName=sigNameList.at(0);
            sigNameList.removeFirst();
            QString realSigName=sigNameList.join("");
            sigNameList=realSigName.split("-");
            sigNameList.removeFirst();
            realSigName=sigNameList.join("");
            std::tuple<bool,double,double,QString,double,char,double> sigTuple;
            if(type == CAN) sigTuple = getCanSignalInfo(realChnName,realSigName);
            else if(type == LIN) sigTuple = getLinSignalInfo(realChnName,realSigName);
            else if(type == FLEXRAY) sigTuple = getFxrSignalInfo(realChnName,realSigName);
            else Q_ASSERT(false);
            auto &[flag,min,max,unit,rawvalue,symbolFlag,phyvalue] = sigTuple;
            if(!flag) return;
            unsigned int barValue=MProgress::calculatePercentage(sigInfo.phyValue,min,max);
            bar->setValue(barValue);
            bar->setEnable(true);
        }
    }
}

MLabel::MLabel(QWidget *parent):QLabel(parent),value(boost::indeterminate)
{
   setPixmap(*grey());
}

void MLabel::setState(boost::logic::tribool tribool)
{
   if(tribool.value!=value.value)
   {
      value=tribool;
      setPixmap(boost::logic::indeterminate(value)?(*grey):(value==true?(*green):(*red)));
   }
}

MProgress::MProgress(QWidget *parent):QProgressBar(parent)
{
   setEnabled(false);
}


void MProgress::setEnable(bool isenable)
{
   if(isEnable!=isenable)
   {
      isEnable=isenable;
      setStyleSheet(isEnable?enable:disable);
   }
}

void MProgress::setMinimum(int min)
{
   m_min=min;
   range=m_max-m_min;
   QProgressBar::setMinimum(0);
}

void MProgress::setMaximum(int max)
{
   m_max=max;
   range=m_max-m_min;
   QProgressBar::setMaximum(100);
}

void MProgress::setValue(unsigned int toValue)
{
      QProgressBar::setValue(toValue);
}

unsigned int MProgress::calculatePercentage(double current,double min,double max)
{
    if(max==min)
        return (current==min)?100:0;
    if(current<=min)
        return 0;
    if(current>=max)
        return 100;
    const double percentage=((current-min)*100+(max-min)/2)/(max-min);
    return static_cast<unsigned int>(std::round(std::clamp(percentage,0.0,100.0)));
}

std::tuple<bool, double, double, QString, double,char,double> DataWindow::getCanSignalInfo(const QString &chnName,const QString &sigName)
{
    auto sigInfo = std::make_tuple<bool,double,double,QString,double,char,double>(false,-1,-1,QString(),-1,0,-1);
    auto &[flag,min,max,unit,rawvalue,symbolFlag,phyvalue] = sigInfo;
    auto isArxml=AppSingleton<DataBaseManager>::instance().isLoadArxml(Channel(CAN,chnName));
    if(isArxml)
    {
        auto AutosarArxmlHandle=AppSingleton<DataBaseManager>::instance().getCanAutosarArxmlHandle(chnName);
        if(!AutosarArxmlHandle)
            return sigInfo;
        auto signal=AutosarArxmlHandle->getCanSignalByName(sigName.toUtf8().data());
        if(!signal)
            return sigInfo;
        flag=true;
        min=signal->minimumPhyValue();
        max=signal->maximumPhyValue();
        unit=signal->getUnit().data();
        rawvalue=signal->getInitValue();
        phyvalue=signal->convertRawToPhysical(rawvalue);
    }
    else
    {
        auto network = AppSingleton<DataBaseManager>::instance().getDbcNetwork(chnName);
        if(!network) return sigInfo;
        auto sig = network->findSignalByName(sigName);
        if(!sig) return sigInfo;

        flag = true;
        min = sig->minimumPhyValue();
        max = sig->maximumPhyValue();
        unit = sig->unit;
        rawvalue = sig->m_rawValue;
        symbolFlag=(char)sig->valueType;
        phyvalue=sig->rawToPhysicalValue(sig->m_rawValue);
    }
    return sigInfo;
}

std::tuple<bool, double, double, QString, double,char,double> DataWindow::getLinSignalInfo(const QString &chnName,const QString &sigName)
{
    auto sigInfo = std::make_tuple<bool,double,double,QString,double,char,double>(false,-1,-1,QString(),-1,0,-1);
    auto &[flag,min,max,unit,rawvalue,symbolFlag,phyvalue] = sigInfo;

    auto isArxml=AppSingleton<DataBaseManager>::instance().isLoadArxml(Channel(LIN,chnName));
    if(isArxml)
    {
        auto AutosarArxmlHandle=AppSingleton<DataBaseManager>::instance().getLinAutosarArxmlHandle(chnName);
        if(!AutosarArxmlHandle)
            return sigInfo;
        auto signal=AutosarArxmlHandle->getLinSignalByName(sigName.toUtf8().data());
        if(!signal)
            return sigInfo;
        flag=true;
        min=signal->minimumRawValue();
        max=signal->maximumRawValue();
        unit=signal->getUnit().data();
        rawvalue=signal->getInitValue();
        phyvalue=signal->convertRawToPhysical(rawvalue);
    }
    else
    {
        auto network = AppSingleton<DataBaseManager>::instance().getLdfNetwork(chnName);
        if(!network) return sigInfo;
        auto sig = network->getSignalByName(sigName);
        if(!sig) return sigInfo;

        flag = true;
        min = sig->minimumRawValue();
        max = sig->maximumRawValue();
        unit = sig->getUnit();
        rawvalue = sig->rawValue;
        symbolFlag='+';
        phyvalue=sig->rawToPhysicalValue(sig->rawValue);
    }
    return sigInfo;
}

std::tuple<bool, double, double, QString, double,char,double> DataWindow::getFxrSignalInfo(const QString &chnName,const QString &sigName)
{
    auto sigInfo = std::make_tuple<bool,double,double,QString,double,char,double>(false,-1,-1,QString(),-1,0,-1);
    auto &[flag,min,max,unit,rawvalue,symbolFlag,phyvalue] = sigInfo;

    auto isArxml=AppSingleton<DataBaseManager>::instance().isLoadArxml(Channel(FLEXRAY,chnName));
    if(isArxml)
    {
        auto AutosarArxmlHandle=AppSingleton<DataBaseManager>::instance().getFlexrayAutosarArxmlHandle(chnName);
        if(!AutosarArxmlHandle)
            return sigInfo;
        auto signal=AutosarArxmlHandle->getFlexraySignalByName(sigName.toUtf8().data());
        if(!signal)
            return sigInfo;
        flag=true;
        min=signal->minimumRawValue();
        max=signal->maximumRawValue();
        unit=signal->getUnit().data();
        rawvalue=signal->getInitValue();
        phyvalue=signal->convertRawToPhysical(rawvalue);
    }
    else
    {
        auto network = AppSingleton<DataBaseManager>::instance().getFibexNetwork(chnName);
        if(!network) return sigInfo;
        auto sig = network->findSignalByName(sigName);
        if(!sig) return sigInfo;

        flag = true;
        min = sig->minimumRawValue();
        max = sig->maximumRawValue();
        unit = sig->m_unit;
        sig->getSigCurRawValue(rawvalue);
        phyvalue=sig->getSigCurPhyValue();
    }
    return sigInfo;
}

bool DataWindow::getSomeipPropertyDescription(const std::shared_ptr<Cpp> cppStruct, std::tuple<bool, double, double, QMap<int, QString> > &description)
{
    auto compuMethod=cppStruct->computhed;
    auto dataConstrs=cppStruct->dataConstrs;
    auto minValue=dataConstrs->lowerLimit;
    auto maxValue=dataConstrs->upperLimit;
    if(compuMethod->category==Linear_Type||compuMethod->category==Identical_Type)
    {
        description={false,minValue,maxValue,QMap<int, QString>()};
        return true;
    }
    else if(compuMethod->category==TextTable_Type)
    {
        QMap<int,QString> textMap;
        for(int i=minValue;i<=maxValue;i++)
        {
            QString valueText=compuMethod->table->getTextFromValue(i).data();
            if(valueText.isEmpty())
                continue;
            textMap.insert(i,valueText);
        }
        description={true,minValue,maxValue,textMap};
        return true;
    }
    return false;
}

