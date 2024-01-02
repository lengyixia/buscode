#include "datawindow.h"
#include "framedata.h"
#include "dbobjselectdialog.h"
#include "utils.h"

#include <QMenu>
#include <QPushButton>
#include <QApplication>
#include "databasemanager.h"
#include <QLayout>
#include <QTimer>
#include <QHeaderView>
#include "appmessagebox.h"
#include "canobject.h"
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

const QStringList DataWindow::headerLabel = {"Channel","Name", "Value", "Unit", "Raw Value", "Value Bar"};
const char *DataWindow::dataWindow = "DataWindow";
IndexAllocater DataWindow::m_indexAllocater;

DataWindow::DataWindow(QWidget *parent)
    : QWidget(parent)
{
    setStyleSheet("/**/");
    mainlayout = new QVBoxLayout(this);
    mainlayout->setMargin(0);
    mainlayout->setSpacing(0);
    mainlayout->addWidget(createTopWidget());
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

    connect(&AppSingleton<CanObject>::instance(),&CanObject::readyRead,this,&DataWindow::onDataFrameReadyRead);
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
        AppMessageBox::information(this,"Tip","There are added signals that have been ignored.");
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
    if(!m_sigSelectDialog)
    {
        m_sigSelectDialog = new AllDbcSignalSelectDialog(this);
    }
    if(!m_sigSelectDialog->customExec()) return;

    QList<std::pair<QString,QString>> sigList;
    if(!m_sigSelectDialog->getSelectSignal(sigList)) return;

    addNewSignals(sigList);
//    //Vector::DBC::Network *pNetwork = pro->getDbcNetwork(busId);
//    if(IS_BUS_FLEXRAY(m_bus))
//    {
//        if (pro->m_fibexSignalSelectDialog->exec()) {
//            QVariant var = pro->m_fibexSignalSelectDialog->getSelectedObject();
//            if (var.isValid()) {
//                addSignalName(var.toString(), true);
//                m_mdiSectionConfig[var.toString()]="1";
//            }
//        }
//    }
//    else if(IS_BUS_CAN(m_bus))
//    {
//        if (pro->m_dbcsignalSelectDialog->exec()) {
//            QVariant var = pro->m_dbcsignalSelectDialog->getSelectedObject();
//            if (var.isValid()) {
//                addSignalName(var.toString(), true);
//                m_mdiSectionConfig[var.toString()]="1";
//            }
//        }
//    }
//    else if(pro->m_ldfSignalSelectDialog->exec()) //LIN
//    {
//        auto var =pro->m_ldfSignalSelectDialog->getSelectedObject();
//        if(var.isValid())
//        {
//            addSignalName(var.toString(), true);
//            m_mdiSectionConfig[var.toString()]="1";
//        }
//    }
}

void DataWindow::removeSignal()
{
    QString curresult;
    if (isChinese)
    {
        curresult = AppMessageBox::warning(this,"删除","信号将删除，是否继续？",{"确定","取消"});
    }
    else
    {
        curresult = AppMessageBox::warning(this,"Delete Signal","Signal will be deleted.Continue?",{"Yes","Cancel"});
    }
    if (curresult == "取消" || curresult == "Cancel")
    {
        return;
    }
    else
    {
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
}

void DataWindow::findSignal()
{
    const QString rName = AllDbcSignalSelectDialog::getRealSigName();
    if(rName.isEmpty()) return;

    for(int i =0;i<tableWidget->rowCount();++i)
    {
        const QString chnName = tableWidget->item(i,0)->text();
        const QString sigName = tableWidget->item(i,1)->text();
        if(chnName + ":" + sigName == rName)
        {
            QModelIndex modelIdx = tableWidget->model()->index(i,0);
            tableWidget->scrollTo(modelIdx);
            tableWidget->setCurrentIndex(modelIdx);
            break;
        }
    }
}

//void DataWindow::addSignalName(QString str, bool CheckState, QString sigFamily)
//{
//    Q_UNUSED(sigFamily);
//	int row = tableWidget->rowCount();

//	for(int i = 0; i < row; i++) {
//        if(str == tableWidget->item(i, 0)->text())
//        {
//            QMessageBox::information(this,"提示",QString("%1信号已经存在!").arg(str));
//            return;
//        }
//	}

//	tableWidget->insertRow(row);
//    tableWidget->setRowHeight(row,ROW_HEIGHT);
//	tableWidget->setItem(row, 0, new QTableWidgetItem(str));

//    qInfo()<<"insert:"<<str<<row;
//    signalRowMap.insert(str,row);

//    if(IS_BUS_CAN(m_bus))
//    {
//        auto ptr=DataBaseManager::Instance()->getDbcNetwork(m_bus);
//        if(!ptr)
//            return;
//        auto signal=ptr->findSignalByName(str);
//        if(!signal)
//        {
//            tableWidget->setItem(row,2,new QTableWidgetItem("-"));
//            tableWidget->setItem(row,1,new QTableWidgetItem(""));
//            tableWidget->setItem(row,3,new QTableWidgetItem(""));
//            return;
//        }
//        quint32 min=signal->minimumRawValue();
//        quint32 max=signal->maximumRawValue();
//        QString unit=signal->unit;

//        tableWidget->setItem(row,2,new QTableWidgetItem(unit.isEmpty()?"-":unit));
//        tableWidget->setItem(row,1,new QTableWidgetItem(signal->m_phyValue));
//        tableWidget->setItem(row,3,new QTableWidgetItem(signal->m_rawValue));

//        if(min==0 && max==1) //bool
//        {

//            MLabel* light=new MLabel;
//            light->setAlignment(Qt::AlignCenter);
//            tableWidget->setCellWidget(row,4,light);
//            QSTime time(new QElapsedTimer);
//            delayTimeMap.insert(str,qMakePair(time,light));
//        }
//        else
//        {

//            MProgress* bar=new MProgress;
//            bar->setMinimum(min);
//            bar->setMaximum(max);
//            bar->setValue(signal->m_rawValue);
//            bar->setEnable(false);
//            tableWidget->setCellWidget(row,4,bar);
//            QSTime time(new QElapsedTimer);
//            delayTimeMap.insert(str,qMakePair(time,bar));

//        }
//    }
//    else if(IS_BUS_FLEXRAY(m_bus)) //flexray
//    {
//        auto ptr=DataBaseManager::Instance()->getFibexNetwork(m_bus);
//        if(!ptr)
//            return;
//        auto signal=ptr->m_signalNameMap.value(str);

//        if(!signal) //数据库中没找到该信号定义，比如 _UB信号
//        {

//            MLabel* light=new MLabel;
//            light->setAlignment(Qt::AlignCenter);
//            tableWidget->setCellWidget(row,4,light);
//            tableWidget->setItem(row,2,new QTableWidgetItem("-"));
//            tableWidget->setItem(row,1,new QTableWidgetItem(""));
//            tableWidget->setItem(row,3,new QTableWidgetItem(""));
//            light->setState(true);
//            return;
//        }
//        quint32 min=signal->minimumRawValue();
//        quint32 max=signal->maximumRawValue();
//         QString unit=signal->m_unit;
//        tableWidget->setItem(row,2,new QTableWidgetItem(unit.isEmpty()?"-":unit));
//        tableWidget->setItem(row,1,new QTableWidgetItem(signal->m_phyValue));
//        tableWidget->setItem(row,3,new QTableWidgetItem(signal->m_rawValue));
//        qInfo()<<"mix:"<<min<<max;
//        if(min==0 && max==1) //bool
//        {

//            MLabel* light=new MLabel;
//            light->setAlignment(Qt::AlignCenter);
//            tableWidget->setCellWidget(row,4,light);
//            light->setState(boost::indeterminate);
//            QSTime time(new QElapsedTimer);
//            delayTimeMap.insert(str,qMakePair(time,light));
//        }
//        else
//        {

//            MProgress* bar=new MProgress;
//            bar->setMinimum(min);
//            bar->setMaximum(max);
//            bar->setValue(signal->m_rawValue);
//            bar->setEnable(false);
//            tableWidget->setCellWidget(row,4,bar);
//            QSTime time(new QElapsedTimer);
//            delayTimeMap.insert(str,qMakePair(time,bar));

//        }
//    }
//    else if(IS_BUS_LIN(m_bus))  //lin
//    {
//        qInfo()<<"lin insert signal";
//        auto lin = DataBaseManager::Instance()->getLdfNetwork(m_bus);
//        if(!lin)
//            return;
//        auto linsignal=lin->getSignalByName(str);
//        if(!linsignal)
//        {
//            tableWidget->setItem(row,2,new QTableWidgetItem("-"));
//            tableWidget->setItem(row,1,new QTableWidgetItem(""));
//            tableWidget->setItem(row,3,new QTableWidgetItem(""));
//            return;
//        }
//        quint32 min=linsignal->minimumRawValue();
//        quint32 max=linsignal->maximumRawValue();
//        QString unit=linsignal->getUnit();
//        tableWidget->setItem(row,2,new QTableWidgetItem(unit.isEmpty()?"-":unit));
//        tableWidget->setItem(row,1,new QTableWidgetItem(""));
//        tableWidget->setItem(row,3,new QTableWidgetItem(""));
//        if(min==0 && max==1) //bool
//        {

//            MLabel* light=new MLabel;
//            light->setAlignment(Qt::AlignCenter);
//            tableWidget->setCellWidget(row,4,light);
//            light->setState(boost::indeterminate);
//            QSTime time(new QElapsedTimer);
//            delayTimeMap.insert(str,qMakePair(time,light));
//        }
//        else
//        {

//            MProgress* bar=new MProgress;
//            qInfo()<<min<<max;
//            bar->setMinimum(min);
//            bar->setMaximum(max);
//            bar->setValue(min);

//            bar->setEnable(false);
//            tableWidget->setCellWidget(row,4,bar);
//            QSTime time(new QElapsedTimer);
//            delayTimeMap.insert(str,qMakePair(time,bar));

//        }
//    }
//}

QWidget* DataWindow::createTopWidget()
{
//    const int size = qApp->style()->pixelMetric(QStyle::PM_SmallIconSize);
//    QToolBar *toolbar = new QToolBar(this);
//    toolbar->setToolButtonStyle(Qt::ToolButtonIconOnly);
//    toolbar->setIconSize(QSize(size, size));
    QWidget *topWidget = new QWidget(this);
    topWidget->setFixedHeight(35);

    QHBoxLayout *hLayout = new QHBoxLayout(topWidget);
    hLayout->setSpacing(0);
    hLayout->setMargin(0);

    QPushButton *addBtn = new QPushButton(topWidget);
    addBtn->setIcon(QIcon(":/resource/trace/add.png"));
    addBtn->setIconSize(QSize(16,16));
    addBtn->setToolTip("Add Signal");
    connect(addBtn,&QPushButton::clicked,this,&DataWindow::addSignal);

    QPushButton *findBtn = new QPushButton(topWidget);
    addBtn->setToolTip("Search Signals");
    connect(findBtn,&QPushButton::clicked,this,&DataWindow::findSignal);

    hLayout->addWidget(addBtn);
    hLayout->addWidget(findBtn);
    hLayout->addItem(new QSpacerItem(20, 20, QSizePolicy::Expanding, QSizePolicy::Minimum));
    return topWidget;
}

QWidget* DataWindow::createCoreWidget()
{
    tableWidget = new QTableWidget(this);
    tableWidget->setInputMethodHints(Qt::ImhHiddenText);
    tableWidget->setSelectionBehavior(QAbstractItemView::SelectRows);

    if (tableWidget->columnCount() < 6)
        tableWidget->setColumnCount(6);

    for(int i = 0;i < 6; i++) {
        tableWidget->setHorizontalHeaderItem(i, new QTableWidgetItem());
        tableWidget->horizontalHeaderItem(i)->setText(headerLabel[i]);
    }

    tableWidget->horizontalHeader()->setSectionResizeMode(0, QHeaderView::ResizeToContents);
    tableWidget->horizontalHeader()->setSectionResizeMode(1, QHeaderView::ResizeToContents);
    tableWidget->horizontalHeader()->setSectionResizeMode(2, QHeaderView::ResizeToContents);
    tableWidget->horizontalHeader()->setSectionResizeMode(3, QHeaderView::ResizeToContents);
    tableWidget->horizontalHeader()->setSectionResizeMode(4, QHeaderView::ResizeToContents);
    tableWidget->horizontalHeader()->setSectionResizeMode(5, QHeaderView::Stretch);

    tableWidget->setObjectName(QStringLiteral("tableWidget"));
    tableWidget->setContextMenuPolicy(Qt::CustomContextMenu );
    //tableWidget->setStyleSheet("QHeaderView::section{background:#F4F4F4;}");
    connect(tableWidget, SIGNAL(customContextMenuRequested(QPoint)), this, SLOT(customMenuRequested(QPoint)));
    return tableWidget;
}

void DataWindow::addTableWidgetItem(const QString &vname, const QString &signame)
{
    const QString realname = QString("%1:%2").arg(vname).arg(signame);
    int row = tableWidget->rowCount();

    DataBaseManager &dbobj = AppSingleton<DataBaseManager>::instance();
    auto network = dbobj.getDbcNetwork(vname);
    if(!network) return;

    tableWidget->insertRow(row);
    signalRowMap.insert(realname,row);
    tableWidget->setRowHeight(row,ROW_HEIGHT);
    tableWidget->setItem(row, 0, new QTableWidgetItem(vname));
    tableWidget->setItem(row, 1, new QTableWidgetItem(signame));

    auto signal = network->findSignalByName(signame);
    if(!signal)
    {
        tableWidget->setItem(row,2,new QTableWidgetItem(""));
        tableWidget->setItem(row,3,new QTableWidgetItem("-"));
        tableWidget->setItem(row,4,new QTableWidgetItem(""));
        return;
    }
    quint32 min=signal->minimumRawValue();
    quint32 max=signal->maximumRawValue();
    QString unit=signal->unit;
    tableWidget->setItem(row,2,new QTableWidgetItem(signal->m_phyValue));
    tableWidget->setItem(row,3,new QTableWidgetItem(unit.isEmpty()?"-":unit));
    tableWidget->setItem(row,4,new QTableWidgetItem(signal->m_rawValue));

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
        bar->setValue(signal->m_rawValue);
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
        for(auto it = dataframes[i]->sigmap.begin();it!=dataframes[i]->sigmap.end();++it)
        {
            appendOneSignal(QString("%1:%2").arg(dataframes[i]->vname).arg(it.key()),it.value());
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

