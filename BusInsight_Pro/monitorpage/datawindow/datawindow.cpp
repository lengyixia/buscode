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
#include "recvhandle.h"
#define  ROW_HEIGHT 30


extern bool isChinese;
Q_GLOBAL_STATIC_WITH_ARGS(QPixmap,grey,(QPixmap(":/resource/monitorpage/lamp_grey.png").scaled(ROW_HEIGHT-5,ROW_HEIGHT-5)));
Q_GLOBAL_STATIC_WITH_ARGS(QPixmap,green,(QPixmap(":/resource/monitorpage/lamp_green.png").scaled(ROW_HEIGHT-5,ROW_HEIGHT-5)));
Q_GLOBAL_STATIC_WITH_ARGS(QPixmap,red,(QPixmap(":/resource/monitorpage/lamp_red.png").scaled(ROW_HEIGHT-5,ROW_HEIGHT-5)));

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
IndexAllocater DataWindow::m_indexAllocater;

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
    connect(remove, &QAction::triggered, this, &DataWindow::removeSignal);

    time=new QTimer(this);
    time->callOnTimeout(this,[&](){
        auto iter=delayTimeMap.begin();
        for(;iter != delayTimeMap.end();iter++)
        {
            auto & pair=iter.value();
            if(pair.first->isValid()&&pair.first->elapsed()>2000)
            {
                pair.first->invalidate();
                MLabel* lb=qobject_cast<MLabel*>(pair.second);
                if(lb)
                {
                    lb->setState(boost::indeterminate);
                }
                else
                {
                    MProgress* bar=qobject_cast<MProgress*>(pair.second);
                    if(bar)
                    {
                        bar->setEnable(false);

                    }
                }
            }
        }
    });
    time->start(1000);

    connect(&AppSingleton<RecvHandle>::instance(),&RecvHandle::readyRead,this,&DataWindow::onDataFrameReadyRead);
}

DataWindow::~DataWindow()
{

}

QList<QPair<QString, QString> > DataWindow::getChannelAndSignals()
{
    QList<QPair<QString,QString>> list;
    for(int i =0;i<tableWidget->rowCount();++i)
    {
        const QString chnName = tableWidget->item(i,0)->text();
        const QString sigName = tableWidget->item(i,1)->text();
        list.append(qMakePair(chnName,sigName));
    }
    return list;
}

void DataWindow::addNewSignals(const QList<std::pair<QString, QString> > &sigList)
{
     bool hasRepeat = false;
    for(int i =0;i<sigList.size();++i)
    {
        const QString chnname = sigList[i].first;
        const QString signame = sigList[i].second;
        const QString realname = QString("%1:%2").arg(chnname).arg(signame);
        if(signalRowMap.contains(realname))
        {
            hasRepeat = true;
            continue;
        }
        addTableWidgetItem(chnname,signame);
    }
    if(hasRepeat)
    {
        AppMessageBox::information(this,tr("Tip"),tr("There are added signals that have been ignored."));
    }
}

void DataWindow::addselectSignal(QString chnname, QString signalName)
{
    QList<std::pair<QString,QString>> sigList;
    std::pair<QString,QString> pair;
    pair.first = chnname;
    pair.second = signalName;
    sigList.append(pair);
    addNewSignals(sigList);
}

void DataWindow::addSignal()
{
    auto sigInfoList = AppSingleton<SignalDisplayDialog>::instance().getBaseSignalInfo();
    addNewSignals(sigInfoList);
}

void DataWindow::deleteSignal()
{
    QString title = "Delete Signal";
    QString content = "Signal will be deleted.Continue?";
    QStringList btnNames = {"Yes","Cancel"};
    if(isChinese)
    {
        title = "删除";
        content = "信号将删除，是否继续？";
        btnNames = (QStringList() << "确定" << "取消");
    }

    QString ret = AppMessageBox::warning(this,tr("Delete Signal"),content,btnNames);
    if(ret != btnNames[0]) return;

    int row = tableWidget->currentRow();
    const QString chnName = tableWidget->item(row,0)->text();
    const QString sigName = tableWidget->item(row,1)->text();
    const QString realName = chnName + ":" + sigName;
    tableWidget->removeRow(row);
    delayTimeMap.remove(realName);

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

void DataWindow::deleteAllsignal()
{
    QString title = "Delete Signal";
    QString content = "ALL signal will be deleted.Continue?";
    QStringList btnNames = {"Yes","Cancel"};
    if(isChinese)
    {
        title = "删除";
        content = "所有信号将被删除，是否继续？";
        btnNames = (QStringList() << "确定" << "取消");
    }

    QString ret = AppMessageBox::warning(this,tr("Delete Signal"),content,btnNames);
    if(ret != btnNames[0]) return;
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
}

void DataWindow::removeSignal()
{
    QString title = "Delete Signal";
    QString content = "Signal will be deleted.Continue?";
    QStringList btnNames = {"Yes","Cancel"};
    if(isChinese)
    {
        title = "删除";
        content = "信号将删除，是否继续？";
        btnNames = (QStringList() << "确定" << "取消");
    }

    QString ret = AppMessageBox::warning(this,tr("Delete Signal"),content,btnNames);
    if(ret != btnNames[0]) return;

    int row = tableWidget->currentRow();
    const QString chnName = tableWidget->item(row,0)->text();
    const QString sigName = tableWidget->item(row,1)->text();
    const QString realName = chnName + ":" + sigName;
    tableWidget->removeRow(row);
    delayTimeMap.remove(realName);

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

void DataWindow::findSignal()
{
    auto sigInfoList = AppSingleton<SignalDisplayDialog>::instance().getBaseSignalInfo();
    if(sigInfoList.isEmpty()) return;
    const auto &[vName,sigName] = sigInfoList.last();
    const QString rName = QString("%1:%2").arg(vName).arg(sigName);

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

    QAction *action = toolBar->addAction(QIcon(":/resource/monitorpage/addSignal.png"),tr("Add Signal"));
    connect(action,&QAction::triggered,this,&DataWindow::addSignal);

    action = toolBar->addAction(QIcon(":/resource/monitorpage/deleteSignal.png"),tr("Delete Selected Signal"));
    connect(action,&QAction::triggered,this,&DataWindow::deleteSignal);

    action = toolBar->addAction(QIcon(":/resource/monitorpage/deleteAllSignal.png"),tr("Delete All Signal"));
    connect(action,&QAction::triggered,this,&DataWindow::deleteAllsignal);

    QAction *findAct = toolBar->addAction(QIcon(":/resource/monitorpage/find.png"),tr("Search Signals"));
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
    tableWidget->horizontalHeader()->setSectionResizeMode(1, QHeaderView::ResizeToContents);
    tableWidget->horizontalHeader()->setSectionResizeMode(2, QHeaderView::ResizeToContents);
    tableWidget->horizontalHeader()->setSectionResizeMode(3, QHeaderView::ResizeToContents);
    tableWidget->horizontalHeader()->setSectionResizeMode(4, QHeaderView::ResizeToContents);
    tableWidget->horizontalHeader()->setSectionResizeMode(5, QHeaderView::Stretch);

    tableWidget->setObjectName(QStringLiteral("tableWidget"));
    tableWidget->setContextMenuPolicy(Qt::CustomContextMenu );
    connect(tableWidget, SIGNAL(customContextMenuRequested(QPoint)), this, SLOT(customMenuRequested(QPoint)));
    return tableWidget;
}

void DataWindow::addTableWidgetItem(const QString &vname, const QString &signame)
{
    const QString realname = QString("%1:%2").arg(vname,signame);
    int row = tableWidget->rowCount();

    std::tuple<bool,double,double,QString,double> sigInfo;
    Channel::ChannelType type = Channel::getTypeByStr(vname);
    if(type == Channel::CanChannel) sigInfo = getCanSignalInfo(vname,signame);
    else if(type == Channel::LinChannel) sigInfo = getLinSignalInfo(vname,signame);
    else if(type == Channel::FxrChannel) sigInfo = getFxrSignalInfo(vname,signame);
    else Q_ASSERT(false);

    auto &[flag,min,max,unit,rawValue] = sigInfo;
    if(!flag) return;
    tableWidget->insertRow(row);
    signalRowMap.insert(realname,row);
    tableWidget->setRowHeight(row,ROW_HEIGHT);
    tableWidget->setItem(row,0,new QTableWidgetItem(vname));
    tableWidget->setItem(row, 1, new QTableWidgetItem(signame));
    tableWidget->setItem(row,2,new QTableWidgetItem(""));
    tableWidget->setItem(row,3,new QTableWidgetItem(unit.isEmpty()?"-":unit));
    tableWidget->setItem(row,4,new QTableWidgetItem(""));
    if(rawValue<0) return;

    if(min==0 && max==1)
    {
        MLabel* light=new MLabel;
        light->setAlignment(Qt::AlignCenter);
        tableWidget->setCellWidget(row,5,light);
        QSTime time(new QElapsedTimer);
        delayTimeMap.insert(realname,qMakePair(time,light));
    }
    else
    {
        MProgress* bar=new MProgress;
        bar->setMinimum(min);
        bar->setMaximum(max);
        bar->setValue(rawValue);
        bar->setEnable(false);
        tableWidget->setCellWidget(row,5,bar);
        QSTime time(new QElapsedTimer);
        delayTimeMap.insert(realname,qMakePair(time,bar));
    }
}

void DataWindow::customMenuRequested(QPoint pos)
{
    (tableWidget->indexAt(pos).isValid() == true) ? remove->setEnabled(true) : remove->setEnabled(false);
    menu->popup(tableWidget->mapToGlobal(pos));
}

void DataWindow::onDataFrameReadyRead(const std::vector<std::shared_ptr<BusDataFrame> > &dataframes)
{
    for(int i =0;i<dataframes.size();++i)
    {
        for(auto it = dataframes[i]->sigMap.begin();it!=dataframes[i]->sigMap.end();++it)
        {
            appendOneSignal(QString("%1:%2").arg(dataframes[i]->vChnName,it.key()),it.value());
        }
    }
}

void DataWindow::appendOneSignal(const QString &sigName, const SigValueInfo &sigInfo)
{
    int index=signalRowMap.value(sigName,-1);
    if(index<0) return;

    tableWidget->item(index,2)->setText(sigInfo.valueString);
    tableWidget->item(index,4)->setText(QString::number(sigInfo.rawValue));
    QWidget* cell=tableWidget->cellWidget(index,5);
    MLabel *label=qobject_cast<MLabel*>(cell);

    QSTime tm=delayTimeMap.value(sigName).first;
    if(!tm.isNull())
    {
        if(!tm.data()->isValid())
            tm->start();
        else
            tm->restart();
    }
    if(label)
    {
        label->setState(sigInfo.rawValue==1?true:false);
    }
    else
    {
        MProgress* bar=qobject_cast<MProgress*>(cell);
        if(bar)
        {
            bar->setValue(sigInfo.rawValue);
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
      setPixmap(boost::logic::indeterminate(value)?(*grey()):(value==true?(*green()):(*red())));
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

void MProgress::setValue(int toValue)
{
   if(currentVlaue!=toValue)
   {
      currentVlaue=toValue;
      QProgressBar::setValue(float(currentVlaue-m_min)/float(range)*100);
   }
}

std::tuple<bool, double, double, QString, double> DataWindow::getCanSignalInfo(const QString &chnName,const QString &sigName)
{
    auto sigInfo = std::make_tuple<bool,double,double,QString,double>(false,-1,-1,QString(),-1);
    auto &[flag,min,max,unit,rawValue] = sigInfo;

    auto network = AppSingleton<DataBaseManager>::instance().getDbcNetwork(chnName);
    if(!network) return sigInfo;
    auto sig = network->findSignalByName(sigName);
    if(!sig) return sigInfo;

    flag = true;
    min = sig->minimumRawValue();
    max = sig->maximumRawValue();
    unit = sig->unit;
    rawValue = sig->m_rawValue;
    return sigInfo;
}

std::tuple<bool, double, double, QString, double> DataWindow::getLinSignalInfo(const QString &chnName,const QString &sigName)
{
    auto sigInfo = std::make_tuple<bool,double,double,QString,double>(false,-1,-1,QString(),-1);
    auto &[flag,min,max,unit,rawValue] = sigInfo;
    {}
    auto network = AppSingleton<DataBaseManager>::instance().getLdfNetwork(chnName);
    if(!network) return sigInfo;
    auto sig = network->getSignalByName(sigName);
    if(!sig) return sigInfo;

    flag = true;
    min = sig->minimumRawValue();
    max = sig->maximumRawValue();
    unit = sig->getUnit();
    rawValue = min;
    return sigInfo;
}

std::tuple<bool, double, double, QString, double> DataWindow::getFxrSignalInfo(const QString &chnName,const QString &sigName)
{
    auto sigInfo = std::make_tuple<bool,double,double,QString,double>(false,-1,-1,QString(),-1);
    auto &[flag,min,max,unit,rawValue] = sigInfo;

    auto network = AppSingleton<DataBaseManager>::instance().getFibexNetwork(chnName);
    if(!network) return sigInfo;
    auto sig = network->m_signalNameMap.value(sigName); //auto sig = network->findSignalByName(sigName);
    if(!sig) return sigInfo;

    flag = true;
    min = sig->minimumRawValue();
    max = sig->maximumRawValue();
    unit = sig->m_unit;
    sig->getSigCurRawValue(rawValue);
    return sigInfo;
}

