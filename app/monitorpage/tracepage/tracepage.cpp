#include "tracepage.h"
#include "ui_tracepage.h"
#include <QDebug>
#include <QMenu>
#include "canobject.h"

#include "traceitem.h"
#include "tracemodel.h"
#include "traceproxymodel.h"
#include "tracefoldmodel.h"
#include "filtertreewidget.h"
#include <QCheckBox>
#include <QTimer>
#include "connobject.h"
#include "projectobject.h"
#include <QButtonGroup>
#include <QFileDialog>
#include "blflogwritter.h"
#include "conversion.h"
#include "busdataframe.h"
#include <QMessageBox>
#include "tracesettingdialog.h"
#include "projectsavehelper.h"
#include "graphicpage.h"
#include "datawindow.h"

TracePage::TracePage(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::TracePage)
{
    ui->setupUi(this);

    //初始化mvd
    initTraceMVD();

    //添加过滤的窗口
    m_filterTreeWidget = new FilterTreeWidget(m_filterData,this);
    connect(m_filterTreeWidget,&FilterTreeWidget::filterDataChange,this,&TracePage::onFilterDataChange);
    ui->splitter->addWidget(m_filterTreeWidget);
    ui->splitter->setSizes(QList<int>()<<1<<0);

    //初始化刷新窗口的timer
    m_updateUiTimer = new QTimer(this);
    connect(m_updateUiTimer,&QTimer::timeout,this,&TracePage::onUpdateTimerTimeout);
    m_updateUiTimer->start(250);

    //连接接收到数据的信号
    connect(&AppSingleton<CanObject>::instance(),&CanObject::readyRead,this,&TracePage::onDataFrameReadyRead);
}

TracePage::~TracePage()
{
    delete ui;
}

void TracePage::initTraceMVD()
{
    //model
    m_unfoldModel = new TraceModel(ui->treeView,this,true);
    m_unfoldProxyModel = new TraceProxyModel(m_filterData,this);
    m_unfoldProxyModel->setSourceModel(m_unfoldModel);

    m_foldModel = new TraceFoldModel(ui->treeView,this,true);
    m_foldProxyModel = new TraceProxyModel(m_filterData,this);
    m_foldProxyModel->setSourceModel(m_foldModel);

    //view
    ui->treeView->setSelectionBehavior(QTreeView::SelectRows);
    ui->treeView->setFocusPolicy(Qt::NoFocus);
    ui->treeView->setUniformRowHeights(true);
    ui->treeView->setSelectionMode(QAbstractItemView::ExtendedSelection);
    ui->treeView->setAlternatingRowColors(true);
    ui->treeView->setStyleSheet("alternate-background-color:#81E98B;");
    ui->treeView->header()->setStretchLastSection(true);

    ui->treeView->setModel(m_unfoldProxyModel);
    m_unfoldModel->setViewColumnWidth();

    //delegate
}

TraceModel *TracePage::getCurModel()
{
    return ui->foldBtn->isChecked() ? m_foldModel : m_unfoldModel;
}

TraceProxyModel *TracePage::getCurProxyModel()
{
    return ui->foldBtn->isChecked() ? m_foldProxyModel : m_unfoldProxyModel;
}

void TracePage::stopRecording()
{
    if(m_blfLogger)
    {
        m_blfLogger->deleteLater();
        m_blfLogger = nullptr;
        ui->logBtn->setChecked(false);
    }
}

void TracePage::addsignalselect(const QString &winName, const QString &signalName, const QString &chnname)
{
    ProjectSaveHelper &obj = AppSingleton<ProjectSaveHelper>::instance();
    if(winName == ""){
        obj.getMainwindow()->quickCreateGraphic();
        QList<GraphicPage *> graphiclist = obj.getGraphicList();

        GraphicPage *latestPage = graphiclist.last();
        latestPage->addselectSignal(chnname,signalName);
        latestPage->show();

    }else {
        QList<GraphicPage *> graphiclist = obj.getGraphicList();
        for (GraphicPage *page : graphiclist)
        {
            if (page->windowTitle() == winName)
            {
                page->addselectSignal(chnname,signalName);
                break;
            }
        }
    }
}

void TracePage::addsignalDataWindow(const QString &winName, const QString &signalName, const QString &chnname)
{
    ProjectSaveHelper &obj = AppSingleton<ProjectSaveHelper>::instance();
    if(winName == ""){
        obj.getMainwindow()->quickCreateData();
        QList<DataWindow *> dataWindowlist = obj.getDataWindowList();

        DataWindow *latestPage = dataWindowlist.last();
        latestPage->addselectSignal(chnname,signalName);
        latestPage->show();

    }else {
        QList<DataWindow *> dataWindowlist = obj.getDataWindowList();
        for (DataWindow *page : dataWindowlist)
        {
            if (page->windowTitle() == winName)
            {
                page->addselectSignal(chnname,signalName);
                break;
            }
        }
    }
}

void TracePage::onDataFrameReadyRead(const std::vector<std::shared_ptr<BusDataFrame> > &dataframes)
{
    if(ui->stopBtn->isChecked()) return;
    for(int i =0;i<dataframes.size();++i)
    {
        if(!m_filterData.isNeedShow(dataframes[i]))
        {
            m_filterTreeWidget->appendData(dataframes[i],true);
            continue;
        }

        double thistime = dataframes[i]->showTime;
        if(thistime == 0.0) thistime = AppSingleton<ProjectObject>::instance().getRelativeTime(dataframes[i]->time);
        double pre = 0.0;
        if(ui->timeBtn->isChecked())//间隔时间
        {
            const QString framename = QString("%1:%2").arg(dataframes[i]->vname).arg(dataframes[i]->id);
            pre = m_lastRecvTimeMap[framename];
            m_lastRecvTimeMap[framename] = thistime;
        }
        dataframes[i]->showTime = thistime - pre;

        getCurModel()->appendData(dataframes[i]);
        m_filterTreeWidget->appendData(dataframes[i]);
        if(m_blfLogger)
        {
            if(!m_blfLogger->appendNewFrame(dataframes[i]))
            {
                stopRecording();
            }
        }
    }
    m_needUpdate = true;
}

void TracePage::onFilterDataChange()
{
    if(!ui->stopBtn->isChecked())
    {
        getCurModel()->updateUi();
    }
    else
    {
        m_needUpdate = true;
    }
}

void TracePage::onUpdateTimerTimeout()
{
    if(!m_needUpdate) return;
    getCurModel()->updateUi();
    m_filterTreeWidget->updateUi();
    m_needUpdate = false;
}

//void TracePage::initMonitorView()
//{
//    //设置view
//    ui->treeView->setSelectionBehavior(QTreeView::SelectRows);
//    ui->treeView->setFocusPolicy(Qt::NoFocus);
//    ui->treeView->setUniformRowHeights(true);
//    ui->treeView->setSelectionMode(QAbstractItemView::ExtendedSelection);
//    ui->treeView->setAlternatingRowColors(true);
//    ui->treeView->setStyleSheet("alternate-background-color:#81E98B;");

//    ui->treeView->header()->setStretchLastSection(true);
//    //ui->treeView->header()->setSectionsClickable(true);
//    //connect(ui->treeView->header(),&QHeaderView::sectionClicked,this,&MonitorPage::onSectionClicked);

//    //添加模型
//    m_showModel = new TraceModel(ui->treeView,this,true);
//    m_proxyModel = new TraceProxyModel(m_filterData,this);
//    m_proxyModel->setSourceModel(m_showModel);
//    ui->treeView->setModel(m_proxyModel);
//    m_showModel->setViewColumnWidth();
//}

//void TracePage::onCanMsgReadyRead(const std::vector<std::shared_ptr<wizbus::RxDataMessage>> &msgs)
//{
//    if(m_stat != TraceStat::Running) return;
//    //只负责插入数据
//    for(int i =0;i<msgs.size();++i)
//    {
//        QList<QVariant> data = getCanRowFromRx(msgs[i]);
//        m_showModel->appendData(data);
//        m_filterTreeWidget->appendData(data);
//    }
//    m_hasNewData = true;
//}

//void TracePage::onUpdateTimerTimeOut()
//{
//    if(!m_hasNewData) return;

//    m_showModel->updateUi();        //刷新treeview
//    m_filterTreeWidget->updateUi(); //刷新treewidget

//    m_hasNewData = false;
//}

//void TracePage::onFilterDataChange()
//{
//    if(m_stat == TraceStat::Running)
//    {
//        m_hasNewData = true;
//        return;
//    }
//    m_showModel->updateUi();
//}

//void TracePage::on_startMonitorBtn_clicked()
//{
//    m_stat = TraceStat::Running;
//    m_updateUiTimer->start(200);
//}

//void TracePage::on_endMonitorBtn_clicked()
//{
//    m_updateUiTimer->stop();
//    m_stat = TraceStat::Stop;
//}

//void TracePage::on_filterBtn_clicked()
//{
//    QList<int> l;
//    if (ui->splitter->sizes().at(1))
//    {
//        l << 1 << 0;
//    }
//    else
//    {
//        l << this->width()*3/4 << this->width()/4;
//    }
//    ui->splitter->setSizes(l);
//}

////记录日志
//void TracePage::on_startRecordBtn_clicked()
//{
////#ifdef QT_NO_DEBUG
//    QString fileName = QFileDialog::getSaveFileName(this,"Save","./","BusInsight Log Files (*.blf)");
//    qDebug() << fileName;
////#else
////    QString fileName = "C:/Users/dingyu/Desktop/123.blf";
////#endif

//    m_blfLogger = new BlfLogWritter(fileName,this);
//    if(!m_blfLogger->startLog())
//    {
//        m_blfLogger->deleteLater();
//        m_blfLogger = nullptr;
//        //提示失败
//    }
//}

////完成记录
//void TracePage::on_stopRecordBtn_clicked()
//{
//    m_blfLogger->deleteLater();
//    m_blfLogger = nullptr;
//}

////暂停
//void TracePage::on_stopMonitorBtn_clicked()
//{
//    if(m_stat == TraceStat::Running)
//    {
//        m_stat = TraceStat::Pause;
//        m_updateUiTimer->stop();
//    }
//    else if(m_stat == TraceStat::Pause)
//    {
//        m_stat = TraceStat::Running;
//        m_updateUiTimer->start();
//    }
//}

////清空数据
//void TracePage::on_clearDataBtn_clicked()
//{
//    m_showModel->removeAllData();
//    if(m_stat != TraceStat::Running)
//    {
//        m_showModel->updateUi();
//    }
//}

void TracePage::on_clearBtn_clicked()
{
    m_unfoldModel->removeAllData();
    m_foldModel->removeAllData();
    m_filterTreeWidget->removeAllData();

    if(ui->stopBtn->isChecked())
    {
        getCurModel()->updateUi();
        m_filterTreeWidget->updateUi();
    }
    m_needUpdate = true;
}

void TracePage::on_foldBtn_clicked()
{
    ui->treeView->setModel(ui->foldBtn->isChecked() ? m_foldProxyModel : m_unfoldProxyModel);
}

void TracePage::on_filterBtn_clicked()
{
    QList<int> l;
    if (ui->splitter->sizes().at(1))
    {
        l << 1 << 0;
    }
    else
    {
        l << this->width()*3/4 << this->width()/4;
    }
    ui->splitter->setSizes(l);
}

void TracePage::on_logBtn_clicked()
{
    if(ui->logBtn->isChecked()) //开始记录
    {
        QString fileName = QFileDialog::getSaveFileName(this,"Save",QString("./log_%1").arg(Utils::Base::getDateTimeFormat1()),"BusInsight Log Files (*.blf)");
        if(fileName.isEmpty())
        {
            ui->logBtn->setChecked(false);
            return;
        }

        m_blfLogger = new BlfLogWritter(fileName,m_maxLogFileNumber,m_maxLogFileSize,this);
    }
    else //停止记录
    {
        stopRecording();
    }
}

//收起
void TracePage::on_treeView_collapsed(const QModelIndex &index)
{
    TraceModel *srcModel = getCurModel();
    TraceProxyModel *prxModel = getCurProxyModel();
    srcModel->collapsed(prxModel->mapToSource(index));
}

//展开
void TracePage::on_treeView_expanded(const QModelIndex &index)
{
    TraceModel *srcModel = getCurModel();
    TraceProxyModel *prxModel = getCurProxyModel();
    srcModel->expanded(prxModel->mapToSource(index));
}

void TracePage::on_settingBtn_clicked()
{
    TraceSettingDialog t = TraceSettingDialog(m_maxLogFileNumber,m_maxLogFileSize,m_maxShowRow,this);
    if(t.exec() != QDialog::Accepted) return;

    m_unfoldModel->setMaxRow(m_maxShowRow);
    m_foldModel->setMaxRow(m_maxShowRow);
}

void TracePage::on_treeView_customContextMenuRequested(const QPoint &pos)
{
    ProjectSaveHelper &obj = AppSingleton<ProjectSaveHelper>::instance();
    QList<GraphicPage *> graphiclist = obj.getGraphicList();
    QList<DataWindow *> datawindowlist = obj.getDataWindowList();

    QStringList list;
    for (GraphicPage *page : graphiclist)
    {
        list.append(page->windowTitle());
    }

    QStringList list_2;
    for (DataWindow *page_2 : datawindowlist)
    {
        list_2.append(page_2->windowTitle());
    }

    QModelIndex index = ui->treeView->currentIndex();
    index = getCurProxyModel()->mapToSource(index);

    if (!index.isValid()){
         return;
    }

    TraceItem *item = static_cast<TraceItem*>(index.internalPointer());
    TraceItem *parentItem = item->parentItem();

    if (item->type() != TraceItem::ItemType::eSignal)
    {
        return;
    }
    QString chnname = parentItem->data(CHNNAME_COL).toString();
    qDebug()<<"chnname:"<<chnname;

    // 创建菜单栏
    QMenu contextMenu(this);
    QMenu graphicMenu;
    QMenu dataMenu;
    contextMenu.addAction(graphicMenu.menuAction());
    contextMenu.addAction(dataMenu.menuAction());
    graphicMenu.setTitle("Add to Graphic Windows");
    dataMenu.setTitle("Add to Data Windows");
    //dataMenu.setIcon(iconData);
    //graphicMenu.setIcon(iconGraphic);
    // 添加菜单项
//    QAction *action1 = graphicMenu.addAction(iconGraphic,"New Graphic Window");
//    QAction *action3 = dataMenu.addAction(iconData,"New Data Window");
    QAction *action1 = graphicMenu.addAction("New Graphic Window");
    QAction *action3 = dataMenu.addAction("New Data Window");
    // 连接菜单项的信号和槽函数
    connect(action1, &QAction::triggered, this,[=](){
        QString name = item->data(0).toString();
        qDebug()<<"name"<<name;
        addsignalselect("",name,chnname);
    });
    graphicMenu.addSeparator();
    for(auto& str:list)
    {
       QAction *action2 = graphicMenu.addAction(str);
       connect(action2, &QAction::triggered, this,[=](){
           QString name = item->data(0).toString();
           qDebug()<<"name"<<name;
           addsignalselect(str,name,chnname);
       });
    }
//==========================================================
    connect(action3, &QAction::triggered, this,[=](){
        QString name = item->data(0).toString();
        qDebug()<<"name"<<name;
        addsignalDataWindow("",name,chnname);
    });
    dataMenu.addSeparator();
    for(auto& str:list_2)
    {
        QAction *action4 = dataMenu.addAction(str);
        connect(action4, &QAction::triggered, this,[=](){
            QString name = item->data(0).toString();
            qDebug()<<"name"<<name;
            addsignalDataWindow(str,name,chnname);
        });
    }

    // 显示菜单栏
    contextMenu.exec(ui->treeView->viewport()->mapToGlobal(pos));

}


