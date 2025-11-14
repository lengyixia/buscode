#include "tracepage.h"
#include "ui_tracepage.h"
#include <QDebug>
#include <QCheckBox>
#include <QTimer>
#include <QButtonGroup>
#include <QToolBar>
#include <QFileDialog>
#include <QLineEdit>
#include "lasaLog.h"
#include "traceitem.h"
#include "tracemodel.h"
#include "traceproxymodel.h"
#include "tracefoldmodel.h"
#include "filtertreewidget.h"
#include "projectobject.h"
#include "blflogwritter.h"
#include "busdataframe.h"
#include "tracesettingdialog.h"
#include "projectsavehelper.h"
#include "graphicwidget.h"
#include "datawindow.h"
#include "appmessagebox.h"
#include "periodicmsgreceiver.h"
#include "DiagnosticParser.h"
#include "someipmanager.h"
#include "conversion.h"
#include "someiphelp.h"
#include "signaldisplaydialog.h"
#include "mainwindow.h"
#include <QVBoxLayout>
#include <QLabel>
#include <QPushButton>

TracePage::TracePage(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::TracePage)
{
    ui->setupUi(this);

    initTraceMVD();
    initToolBar();      //初始化化时会用到model的header，应该晚于mvd的初始化
    qRegisterMetaType<std::shared_ptr<SomeIpRawData>>("std::shared_ptr<SomeIpRawData>");
    //添加过滤的窗口

    QWidget *widget=new QWidget(this);
    QVBoxLayout *vboxlayout=new QVBoxLayout(this);
    QHBoxLayout *hboxlayout=new QHBoxLayout();
    QLabel *labelkey=new QLabel("Flush State: ");
    QPushButton *pushbutton=new QPushButton("Reset");
    connect(pushbutton,&QPushButton::clicked,this,[this](){
        this->m_filterTreeWidget->resetCount();
    });
    m_statusLabel=new QLabel("off");
    hboxlayout->addWidget(labelkey);
    hboxlayout->addWidget(m_statusLabel);
    hboxlayout->addSpacing(50);
    hboxlayout->addWidget(pushbutton);
    m_filterTreeWidget = new FilterTreeWidget(m_filterData,this);
    vboxlayout->addWidget(m_filterTreeWidget);
    vboxlayout->addLayout(hboxlayout);
    widget->setLayout(vboxlayout);
    connect(m_filterTreeWidget,&FilterTreeWidget::filterDataChange,this,&TracePage::onFilterDataChange);
    ui->splitter->addWidget(widget);
    ui->splitter->setSizes(QList<int>()<<1<<0);

    //初始化刷新窗口的timer
    m_updateUiTimer = new QTimer(this);
    connect(m_updateUiTimer,&QTimer::timeout,this,&TracePage::onUpdateTimerTimeout);
    m_updateUiTimer->start(250);

    //连接接收到数据的信号
    connect(pMsgReciever,&PeriodicMsgReceiver::readyRead,this,&TracePage::onDataFrameReadyRead);
    //连接接收doip数据的信号
    connect(pMsgReciever,&PeriodicMsgReceiver::recvDoipRawData,this,&TracePage::onDoipDataFrameReadyRead);
    //连接接收到someip数据的信号
    connect(SomeIpManager::Instance(),&SomeIpManager::sigSomeIpDataReady,this,&TracePage::onSomeipDataFrameReadyRead);

    //连接项目开始的状态
    connect(&AppSingleton<ProjectObject>::instance(),&ProjectObject::proStatusChange,this,&TracePage::onProStatusChange);

    ui->treeView->verticalScrollBar()->installEventFilter(this);
}

TracePage::~TracePage()
{
    delete ui;
}

void TracePage::initToolBar()
{
    const int size = qApp->style()->pixelMetric(QStyle::PM_SmallIconSize);
    QToolBar *toolBar = new QToolBar(this);
    toolBar->setToolButtonStyle(Qt::ToolButtonIconOnly);
    toolBar->setIconSize(QSize(size, size));
    ui->verticalLayout->insertWidget(0,toolBar);

    //控制折叠模式
    m_foldAct = toolBar->addAction(QIcon(":/resource/monitorpage/tb_toggleDisplayMode.png"),tr("Toggle Display Mode"));
    m_foldAct->setCheckable(true);
    connect(m_foldAct,&QAction::triggered,this,&TracePage::onFoldActTriggered);

    //控制显示的时间格式
    m_timeBtn = new QToolButton(this);
    m_timeBtn->setPopupMode(QToolButton::InstantPopup);
    QString stylesheelt("QToolButton::menu-indicator"
                        "{"
                        "width:0px;"
                        "}");
    m_timeBtn->setStyleSheet(stylesheelt);
    m_timeBtn->setIcon(QIcon(":/resource/monitorpage/tb_toggleTime.png"));
    m_timeBtn->setToolTip(tr("Toggle Time Absolute/Relative"));
    m_timeMenu = new QMenu(this);
    m_timeBtn->setMenu(m_timeMenu);
    toolBar->addWidget(m_timeBtn);

    QStringList timeModeList = {tr("Absolute"),tr("Relative"),tr("Currently")};
    QActionGroup *timeActGroup = new QActionGroup(m_timeMenu);
    for(int i = 0;i < timeModeList.size();++i)
    {
        QAction *act = m_timeMenu->addAction(QString(tr("Toggle Time ")).append(timeModeList[i]));
        act->setCheckable(true);
        act->setChecked(i==0);
        timeActGroup->addAction(act);

        connect(act,&QAction::triggered,this,[this,i](){
            TraceTimeMode mode = TraceTimeMode(i);

            m_unfoldModel->setTimeMode(mode);
            m_foldModel->setTimeMode(mode);
        });
    }

    //清除数据
    QAction *clearAct = toolBar->addAction(QIcon(":/resource/monitorpage/cross.png"),tr("Clear All"));
    connect(clearAct,&QAction::triggered,this,&TracePage::onClearActTriggered);

    //暂停
    m_pauseAct = toolBar->addAction(QIcon(":/resource/trace/stop.png"),tr("Pause"));
    m_pauseAct->setCheckable(true);
    connect(m_pauseAct,&QAction::triggered,[&]()
    {
        if(m_pauseAct->isChecked())
        {
            m_pauseAct->setIcon(QIcon(":/resource/trace/start.png"));
            m_pauseAct->setToolTip(tr("Resume"));
        }
        else
        {
            m_pauseAct->setIcon(QIcon(":/resource/trace/stop.png"));
            m_pauseAct->setToolTip(tr("Pause"));
            emit continueAppendData(1);
        }
    });
    toolBar->addSeparator();

    //查询数据
    m_searchLineEdit = new QLineEdit(this);
    m_searchLineEdit->setFixedWidth(260);
    toolBar->addWidget(m_searchLineEdit);
    connect(m_searchLineEdit,&QLineEdit::returnPressed,this,&TracePage::onSearchLineEditReturnPressed);

    //前一个
    QAction *prevAct = toolBar->addAction(QIcon(":/resource/monitorpage/prevpage.png"),tr("Search Prev"));
    connect(prevAct,&QAction::triggered,this,&TracePage::onPrevActTriggered);

    //下一个
    QAction *nextAct = toolBar->addAction(QIcon(":/resource/monitorpage/nextpage.png"),tr("Search Next"));
    connect(nextAct,&QAction::triggered,this,&TracePage::onNextActTriggered);

    toolBar->addSeparator();

    //设置
    QAction *settingAct = toolBar->addAction(QIcon(":/resource/monitorpage/setting.png"),tr("Trace Setting"));
    connect(settingAct,&QAction::triggered,this,&TracePage::onSettingActTriggered);

    //日志
    m_logAct = toolBar->addAction(QIcon(":/resource/monitorpage/tb_traceLog.png"),tr("Log Message To File"));
    m_logAct->setCheckable(true);
    connect(m_logAct,&QAction::triggered,this,&TracePage::onLogActTriggered);

    //显示过滤栏
    QAction *filterAct = toolBar->addAction(QIcon(":/resource/monitorpage/tb_filter.png"),tr("Filter/Statistics"));
    connect(filterAct,&QAction::triggered,this,&TracePage::onFilterActTriggered);

    //选择需要显示的列
    QToolButton *showColumnBtn = new QToolButton(this);
    showColumnBtn->setPopupMode(QToolButton::InstantPopup);
    showColumnBtn->setIcon(QIcon(":/resource/monitorpage/showColumn.png"));
    showColumnBtn->setToolTip(tr("Show Column"));
    showColumnBtn->setStyleSheet(stylesheelt);
    m_showColumnMenu = new QMenu(this);
    showColumnBtn->setMenu(m_showColumnMenu);
    toolBar->addWidget(showColumnBtn);

    QStringList columnNames{"Time" ,"Name" , "Chn" , "ID" , "Cycle" , "Frame Type", "Brs", "Dir"  , "Data Len","Checksum" , "Error Info" , "Data"};
    QHeaderView *header = ui->treeView->header();
    for(int i =0;i<header->count();++i)
    {
        QAction *act = m_showColumnMenu->addAction(header->model()->headerData(i, header->orientation()).toString());
        act->setCheckable(true);
        act->setData(columnNames[i]);
        act->setChecked(!ui->treeView->isColumnHidden(i));
        connect(act,&QAction::triggered,[i,header](bool checked){
            header->setSectionHidden(i,!checked);
        });
    }
}

void TracePage::initTraceMVD()
{
    //model
    m_unfoldModel = new TraceModel(ui->treeView,this,true);
    m_unfoldProxyModel = new TraceProxyModel(m_filterData,this);
    m_unfoldProxyModel->setSourceModel(m_unfoldModel);

    m_foldProxyModel = new TraceProxyModel(m_filterData,this);
    m_foldProxyModel->setIsFolder(true);
    m_foldModel = new TraceFoldModel(ui->treeView,m_foldProxyModel,this,true);
    m_foldProxyModel->setSourceModel(m_foldModel);

    //view
    ui->treeView->header()->setSectionsMovable(false);
    ui->treeView->setSelectionBehavior(QTreeView::SelectRows);
    //ui->treeView->setFocusPolicy(Qt::NoFocus);
    ui->treeView->setUniformRowHeights(true);
    ui->treeView->setSelectionMode(QAbstractItemView::ExtendedSelection);
    //ui->treeView->setAlternatingRowColors(true);
    //ui->treeView->setStyleSheet("alternate-background-color:#81E98B;");
    ui->treeView->header()->setStretchLastSection(true);

    ui->treeView->setModel(m_unfoldProxyModel);
    m_unfoldModel->setViewColumnWidth();
    ui->treeView->setColumnHidden(9, true);

    //delegate
    connect(this,&TracePage::continueAppendData,m_unfoldModel,&TraceModel::continueAppendData);
}

TraceModel *TracePage::getCurModel()
{
    return m_foldAct->isChecked() ? m_foldModel : m_unfoldModel;
}

TraceProxyModel *TracePage::getCurProxyModel()
{
    return m_foldAct->isChecked() ? m_foldProxyModel : m_unfoldProxyModel;
}

void TracePage::stopRecording()
{
    if(m_blfLogger)
    {
        m_blfLogger->deleteLater();
        m_blfLogger = nullptr;
        m_logAct->setChecked(false);
    }

    if(m_ascLogger)
    {
        m_ascLogger->deleteLater();
        m_ascLogger = nullptr;
        m_logAct->setChecked(false);
    }
}

void TracePage::addsignalselect(const QString &winName, const QString &signalName, const QString &chnname)
{
    ProjectSaveHelper &obj = AppSingleton<ProjectSaveHelper>::instance();
    if(winName == ""){
        obj.getMainwindow()->quickCreateGraphic();
        QList<GraphicWidget *> graphiclist = obj.getGraphicList();

        GraphicWidget *latestPage = graphiclist.last();
        SigInfo sigInfo;
        sigInfo.m_sigName=signalName;
        latestPage->addSignal(chnname,sigInfo);
        latestPage->show();

    }else {
        QList<GraphicWidget *> graphiclist = obj.getGraphicList();
        for (GraphicWidget *page : graphiclist)
        {
            if (page->windowTitle() == winName)
            {
                SigInfo sigInfo;
                sigInfo.m_sigName=signalName;
                if(!page->addSignal(chnname,sigInfo))
                {
                    AppMessageBox::information(this,tr("Tip"),tr("There are added signals that have been ignored."));
                }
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

void TracePage::searchText(bool findNext)
{
    if(!m_pauseAct->isChecked() && !m_foldAct->isChecked())
    {
        AppMessageBox::information(this,tr("Tip"),tr("The search function only supports use in pause mode."));
        return;
    }

    const QString text = m_searchLineEdit->text();
    QModelIndex index = getCurModel()->searchText(text,findNext);
    if(index.isValid())
    {
        ui->treeView->setFocus();
        ui->treeView->setCurrentIndex(getCurProxyModel()->mapFromSource(index));
    }
    else{
        AppMessageBox::warning(this,tr("Search Error"),tr("Can not find frame that contains text \"%1\"!").arg(text));
    }
}

void TracePage::setpythonFilter(const QString &data)
{
    m_filterTreeWidget->pythonSetFilter(data);
}

void TracePage::removePythonFilter(const QString &data)
{
    m_filterTreeWidget->pythonRemoveFilter(data);
}

void TracePage::saveConfig(PAttriArray attri)
{
    attri->setAttribute("foldActChecked",m_foldAct->isChecked());
    attri->setAttribute("timeMode",(int)m_unfoldModel->timeMode());
    attri->setAttribute("pauseActChecked",m_pauseAct->isChecked());
    attri->setAttribute("m_maxLogFileNumber",m_maxLogFileNumber);
    attri->setAttribute("m_maxLogFileSize",m_maxLogFileSize);
    attri->setAttribute("m_maxShowRow",m_maxShowRow);


    QStringList filterDataChnNameList{m_filterData.chnNameSet().values()};
    attri->setAttribute("filterDataChnNameList",filterDataChnNameList.join(';'));

    QStringList filterDataIdList{m_filterData.idSet().values()};
    attri->setAttribute("filterDataIdList",filterDataIdList.join(';'));

    QStringList filterDataFrameTypeList{m_filterData.frameTypeSet().values()};
    attri->setAttribute("filterDataFrameTypeList",filterDataFrameTypeList.join(';'));

    QStringList filterDataDirList{m_filterData.dirSet().values()};
    attri->setAttribute("filterDataDirList",filterDataDirList.join(';'));
//    QStringList columnNames{"Time" ,"Name" , "Chn" , "ID" , "Cycle" , "Frame Type", "Brs", "Dir"  , "Data Len","Checksum" , "Error Info" , "Data"};
//    int index{0};
    for(auto const &action:m_showColumnMenu->actions())
    {
        attri->setAttribute(QString{"m_showColumnMenu.%1"}.arg(action->data().toString().replace(' ','_')),action->isChecked());
        //++index;
    }
}

void TracePage::setConfig(const PAttriArray attri)
{
    auto checked{attri->getAttriValue("foldActChecked").toBool()};
    m_foldAct->setChecked(checked);

    onFoldActTriggered(checked);

    auto timeModeInt{attri->getAttriValue("timeMode").toInt()};
    auto actionList{m_timeMenu->actions()};
    actionList[timeModeInt]->setChecked(true);
    TraceTimeMode mode = TraceTimeMode(timeModeInt);
    m_unfoldModel->setTimeMode(mode);
    m_foldModel->setTimeMode(mode);

    checked=attri->getAttriValue("pauseActChecked").toBool();
    if(checked)
    {
        if(!m_pauseAct->isChecked())
        {
            m_pauseAct->trigger();
        }
    }
    m_maxLogFileNumber=attri->getAttriValue("m_maxLogFileNumber").toInt();
    m_maxLogFileSize=attri->getAttriValue("m_maxLogFileSize").toInt();
    m_maxShowRow=attri->getAttriValue("m_maxShowRow").toInt();
    m_unfoldModel->setMaxRow(m_maxShowRow);
    m_foldModel->setMaxRow(m_maxShowRow);

    for(auto const &filterDataChnName:attri->getAttriValue("filterDataChnNameList").toString().split(';',QString::SkipEmptyParts))
    {
        m_filterData.addChnName(filterDataChnName);
    }

    for(auto const &filterDataId:attri->getAttriValue("filterDataIdList").toString().split(';',QString::SkipEmptyParts))
    {
        m_filterData.addId(filterDataId);
    }

    for(auto const &filterDataFrameType:attri->getAttriValue("filterDataFrameTypeList").toString().split(';',QString::SkipEmptyParts))
    {
        m_filterData.addFrameType(filterDataFrameType);
    }

    for(auto const &filterDataDir:attri->getAttriValue("filterDataDirList").toString().split(';',QString::SkipEmptyParts))
    {
        m_filterData.addIsTx(filterDataDir);
    }
    m_filterTreeWidget->updateUi();
    for(auto action:m_showColumnMenu->actions())
    {
        checked=attri->getAttriValue(QString{"m_showColumnMenu.%1"}.arg(action->data().toString().replace(' ','_'))).toBool();
        action->setChecked(checked);
        emit action->triggered(checked);
    }
}

void TracePage::onProStatusChange(bool isRunning)
{
    if(isRunning)
    {
        onClearActTriggered();
        if(m_pauseAct->isChecked())
        {
            m_pauseAct->trigger();
        }
    }
}

void TracePage::onDataFrameReadyRead(const PDataFrames &dataframes)
{
    if(m_pauseAct->isChecked()) return;
    for(int i =0;i<dataframes->size();++i)
    {
//        //如果该数据被过滤了，仅仅修改统计页面的值
//        if(!m_filterData.isNeedShow((*dataframes)[i]))
//        {
//            m_filterTreeWidget->appendData((*dataframes)[i],true);
//            continue;
//        }

        //添加到模型、统计、日志
        getCurModel()->appendData((*dataframes)[i]);
        m_filterTreeWidget->appendData((*dataframes)[i]);
        if(m_blfLogger)
        {
            if(!m_blfLogger->appendNewFrame((*dataframes)[i]))
            {
                stopRecording();
            }
        }

        if(m_ascLogger)
        {
            if(!m_ascLogger->appendNewFrame((*dataframes)[i]))
            {
                stopRecording();
            }
        }
    }
    getCurModel()->removeExcessData();
    m_needUpdate = true;
}

void TracePage::onDoipDataFrameReadyRead(PDgDoIpData dataframes)
{
    if(m_pauseAct->isChecked()) return;
    if(!m_filterData.isNeedShow(dataframes))
    {
        m_filterTreeWidget->appendData(dataframes,true);
        return;
    }
    //添加到模型、统计、日志
    getCurModel()->appendData(dataframes);
    m_filterTreeWidget->appendData(dataframes);
    getCurModel()->removeExcessData();
    m_needUpdate = true;
}

void TracePage::onSomeipDataFrameReadyRead(const std::shared_ptr<SomeIpRawData> ethRawData)
{
    if(m_pauseAct->isChecked()) return;
    if(!m_filterData.isNeedShow(ethRawData))
    {
        m_filterTreeWidget->appendData(ethRawData,true);
        return;
    }
    //添加到模型、统计、日志
    getCurModel()->appendData(ethRawData);
    m_filterTreeWidget->appendData(ethRawData);
    getCurModel()->removeExcessData();
    m_needUpdate = true;
}

void TracePage::onFilterDataChange()
{
    if(!m_pauseAct->isChecked())
    {
        getCurModel()->updateUi();
        m_foldModel->updata();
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

void TracePage::onFoldActTriggered(bool checked)
{
    ui->treeView->setModel(checked ? m_foldProxyModel : m_unfoldProxyModel);

    if(!m_pauseAct->isChecked())
        emit continueAppendData(1);
}

void TracePage::onClearActTriggered()
{
    m_unfoldModel->removeAllData();
    m_unfoldModel->updateUi();
    m_foldModel->removeAllData();
    m_foldModel->updateUi();
    /// @date: 2025.09.09 change by mahg
    /// @brief:清除数据的时候不把过滤器设置删掉
    // m_filterTreeWidget->removeAllData();
    // m_filterTreeWidget->updateUi();
    m_needUpdate = true;
    m_unfoldModel->setSliderPosition(true);
}

void TracePage::onSearchLineEditReturnPressed()
{
    searchText(true);
}

void TracePage::onPrevActTriggered()
{
    searchText(false);
}

void TracePage::onNextActTriggered()
{
    searchText(true);
}

void TracePage::onSettingActTriggered()
{
    TraceSettingDialog t = TraceSettingDialog(m_maxLogFileNumber,m_maxLogFileSize,m_maxShowRow,this);
    if(t.exec() != QDialog::Accepted) return;

    m_unfoldModel->setMaxRow(m_maxShowRow);
    m_foldModel->setMaxRow(m_maxShowRow);
}

void TracePage::onLogActTriggered()
{
    if(m_logAct->isChecked()) //开始记录
    {
        QString fileName = QFileDialog::getSaveFileName(this, tr("Save"), QString("./log_%1").arg(Utils::Base::getDateTimeFormat1()), tr("Log Files (*.blf);;ASC Files (*.asc)"));
        if(fileName.isEmpty())
        {
            m_logAct->setChecked(false);
            return;
        }

        if(fileName.endsWith("blf",Qt::CaseInsensitive))
            m_blfLogger = new BlfLogWritter(fileName,m_maxLogFileNumber,m_maxLogFileSize,this);
        else if(fileName.endsWith("asc",Qt::CaseInsensitive))
            m_ascLogger = new AscLogWritter(fileName,m_maxLogFileNumber,m_maxLogFileSize,this);
    }
    else //停止记录
    {
        stopRecording();
    }
}

void TracePage::onFilterActTriggered()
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

    if(!m_pauseAct->isChecked())
        emit continueAppendData(1);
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

void TracePage::on_treeView_customContextMenuRequested(const QPoint &pos)
{
    ProjectSaveHelper &obj = AppSingleton<ProjectSaveHelper>::instance();
    QList<GraphicWidget *> graphiclist = obj.getGraphicList();
    QList<DataWindow *> datawindowlist = obj.getDataWindowList();

    QStringList list;
    for (GraphicWidget *page : graphiclist)
    {
        qDebug() << "page title : "<< page->windowTitle();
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
    //qDebug()<<"chnname:"<<chnname;

    // 创建菜单栏
    QMenu contextMenu(this);
    QMenu graphicMenu;
    QMenu dataMenu;
    contextMenu.addAction(graphicMenu.menuAction());
    contextMenu.addAction(dataMenu.menuAction());
    graphicMenu.setTitle(tr("Add to Graphic Windows"));
    dataMenu.setTitle(tr("Add to Data Windows"));
    //dataMenu.setIcon(iconData);
    //graphicMenu.setIcon(iconGraphic);
    // 添加菜单项
    //    QAction *action1 = graphicMenu.addAction(iconGraphic,"New Graphic Window");
    //    QAction *action3 = dataMenu.addAction(iconData,"New Data Window");
    QAction *action1 = graphicMenu.addAction(tr("New Graphic Window"));
    QAction *action3 = dataMenu.addAction(tr("New Data Window"));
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

/// @date: 2024.08.07 change by mahg
/// @brief:添加鼠标滚轮向上滚动时停止页面刷新功能
bool TracePage::eventFilter(QObject *watched, QEvent *event)
{
    bool ret=watched->event(event);
    if(event->type()==QEvent::Wheel)
    {
        TraceProxyModel* md=qobject_cast<TraceProxyModel*>(ui->treeView->model());
        if(md)
        {
            TraceModel* model=qobject_cast<TraceModel*>(md->sourceModel());
            model->setSliderPosition(ui->treeView->verticalScrollBar()->value()==ui->treeView->verticalScrollBar()->maximum());
        }
    }
    if(ui->treeView->verticalScrollBar()->value()==ui->treeView->verticalScrollBar()->maximum())
    {
        m_statusLabel->setText("on");
    }
    else
    {
        m_statusLabel->setText("off");
    }
    return ret;
}

