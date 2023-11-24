#include "graphicpage.h"
#include "framedata.h"
#include "dbobjselectdialog.h"
#include "utils.h"
#include <QTimer>
#include <QHBoxLayout>
#include "databasemanager.h"
#include "globalconstants.h"

#include "canobject.h"
#include "connobject.h"

const QString GraphicPage::graphicPage = "GraphicPage";
IndexAllocater GraphicPage::m_indexAllocater;

const uint32_t signalMaxNum = 500000;
static const int gTopMargin = 10;
static const int gBottomMargin = 35;

static QColor getColor(int pos)
{
    static QList<QColor> colorList = {
        QColor(0x12, 0x66, 0x16),
        QColor(0xFF, 0x00, 0xFF),
        QColor(0xCC, 0xAE, 0x10),
        QColor(0x44, 0x20, 0x22),
        QColor(0x91, 0x76, 0x6F),
        QColor(0x81, 0x2B, 0xD5),
        QColor(0xC4, 0x3C, 0x6D),
        QColor(0x22, 0x11, 0x66),
        QColor(0x7A, 0x6A, 0xFF),
        QColor(0x66, 0x00, 0x66),
        QColor(0xFF, 0x66, 0x00)
    };
    return colorList.at(pos % colorList.size());
}

GraphicPage::GraphicPage(QWidget *parent)
    : QWidget(parent)
{
    mpGraphIndexManager = new QCPGraphIndexManager(13);
    setupUi();
    connect(&AppSingleton<CanObject>::instance(),&CanObject::readyRead,this,&GraphicPage::onDataFrameReadyRead);
}

GraphicPage::~GraphicPage()
{
    if(m_line1V != nullptr)
        m_plot->removeItem(m_line1V);
    if(m_line2V)
        m_plot->removeItem(m_line2V);
    delete mpGraphIndexManager;
}

QList<QPair<QString, QString> > GraphicPage::getChannelAndSignals()
{
    QList<QPair<QString,QString>> list;
    for(int i =0;i<m_signalList->rowCount();++i)
    {
        const QString chnName = m_signalList->item(i,2)->text();
        const QString sigName = m_signalList->item(i,3)->text();
        list.append(qMakePair(chnName,sigName));
    }
    return list;
}

void GraphicPage::addNewSignals(const QList<std::pair<QString, QString> > &sigList)
{
    for(int i =0;i<sigList.size();++i)
    {
        QColor color = getColor(colorIndex++);
        const QString chnname = sigList[i].first;
        const QString signame = sigList[i].second;
        addTableWidgetItem(chnname,signame,color);
        addCurve(chnname,signame,color);

        QMap<double,QString> ticks;
        getTicks(chnname,signame,ticks);
        addTicks(QString("%1:%2").arg(chnname).arg(signame),ticks);
    }
}

QWidget* GraphicPage::createCoreWidget()
{
    //m_mainWidget = new QWidget(this);

//    QSplitter *spliter = new QSplitter(m_mainWidget);
//    QHBoxLayout *hLayout = new QHBoxLayout(m_mainWidget);

    m_spliter = new QSplitter(this);
    QWidget *widget = new QWidget(this);
    QVBoxLayout *vLayout = new QVBoxLayout(widget);
    m_signalList = new QTableWidget;//(m_spliter);
    m_lbAxisInfo = new QLabel(widget);

    m_graphicArea = new QScrollArea(m_spliter);
    m_graphicArea->setFrameShape(QFrame::NoFrame);
    m_graphicArea->setWidgetResizable(true);
    m_plot = new QCustomPlot;
    m_graphicArea->setWidget(m_plot);

    m_tipText = new QCPItemText(m_plot);
    m_tipText->setVisible(false);
    vLayout->addWidget(m_signalList);
    vLayout->addWidget(m_lbAxisInfo);
    vLayout->setContentsMargins(0,0,0,0);

    m_marginGroup = new QCPMarginGroup(m_plot);
    m_spliter->setContextMenuPolicy(Qt::CustomContextMenu);
    connect(m_spliter, SIGNAL(customContextMenuRequested(QPoint)), this, SLOT(customMenuRequested(QPoint)));

    /// @date: 2023.03.06 change by laiyh
    /// @brief:GraphicPage窗口列表头的列数

    m_signalList->setFrameShape(QFrame::NoFrame);
    m_signalList->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    m_signalList->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_signalList->verticalHeader()->setVisible(false);

    m_signalList->setColumnCount(4);
    m_signalList->setColumnWidth(0, 45);
    m_signalList->setColumnWidth(1, 45);
    m_signalList->setColumnWidth(2, 62);
    m_signalList->setColumnWidth(3, 58);
    m_signalList->setHorizontalHeaderItem(0, new QTableWidgetItem("Show"));
    m_signalList->setHorizontalHeaderItem(1, new QTableWidgetItem("Color"));
    m_signalList->setHorizontalHeaderItem(2, new QTableWidgetItem("Channel"));
    m_signalList->setHorizontalHeaderItem(3, new QTableWidgetItem("Signal"));

    m_signalList->horizontalHeader()->setStretchLastSection(true);
    m_signalList->setFocusPolicy(Qt::FocusPolicy::StrongFocus);
    m_signalList->setSelectionBehavior(QAbstractItemView::SelectRows);

    connect(m_signalList, &QTableWidget::clicked, this, &GraphicPage::singleSignalSelected);

    m_plot->axisRect(0)->axis(QCPAxis::atBottom)->setLabel("Time(ms)");
    m_plot->setMouseTracking(false);
    m_plot->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    m_plot->setLocale(QLocale(QLocale::English, QLocale::UnitedKingdom));

    //
    // Allow user to drag axis ranges with mouse, zoom with mouse wheel and
    // select graphs by clicking
    //
    m_plot->setInteractions(QCP::iRangeDrag | QCP::iRangeZoom | QCP::iMultiSelect | QCP::iSelectPlottables);
    m_plot->setContextMenuPolicy(Qt::CustomContextMenu);
    connect(m_plot, SIGNAL(customContextMenuRequested(QPoint)), this, SLOT(customMenuRequested(QPoint)));
    m_spliter->addWidget(widget);
    m_spliter->addWidget(m_graphicArea);
    m_spliter->setSizes(QList<int>()<<210<<this->width()-210);

//    hLayout->addWidget(m_spliter);
//    m_spliter->widget(0)->sizePolicy().setHorizontalStretch(2);
//    m_spliter->widget(1)->sizePolicy().setHorizontalStretch(5);
    m_spliter->setStretchFactor(0, 0);
    m_spliter->setStretchFactor(1, 1);
    return m_spliter;
}

QString GraphicPage::pickupPlotName(int n)
{
    return name + "_" + "Axis_" + QString::number(n + 1);
}

void GraphicPage::switchSignalsState(void)
{
   QCPAxisRect *axisRect;

    for (int row = 0;row < m_signalChecked.size();row++) {
        axisRect = m_axisRects[getRealSignalName(row)];
        if(m_signalChecked[row]) {
            if (m_baseAxisRect == nullptr) {
                m_plot->plotLayout()->clear();
                m_baseAxisRect = axisRect;
            }

            if (m_mode == eSeparateMode) {
                int count = 0;
                for (int i = 0;i < row;i++) {
                    count += int(m_signalChecked[i]);
                }

                m_plot->plotLayout()->insertRow(count);
                m_plot->plotLayout()->addElement(count, 0, axisRect);

                for (auto axisRect : m_plot->axisRects()) {
                    axisRect->setMargins(QMargins(0, gTopMargin, 0, gBottomMargin));
                    axisRect->axis(QCPAxis::atBottom)->setTickLabels(false);
                }
            } else if (m_mode == eSingleMode) {
                clearPlot();
                m_plot->plotLayout()->addElement(0, 0, axisRect);
                m_baseAxisRect = axisRect;
            }
            axisRect->setVisible(true);
            m_signalChecked[row] = true;
        }
        else {
            if (m_plot->plotLayout()->take(axisRect)) {
                m_plot->plotLayout()->simplify();
                axisRect->setVisible(false);
            }
            if (m_baseAxisRect == axisRect) {
                m_baseAxisRect = nullptr;
                if (m_plot->axisRectCount() > 0) {
                    m_baseAxisRect = m_plot->axisRect(0);
                }
            }
            m_signalChecked[row] = false;
        }

        if (m_baseAxisRect == nullptr) {
            m_plot->plotLayout()->addElement(0, 0, new QCPAxisRect(m_plot));
        } else {
            QCPAxisRect *lastRect = m_plot->axisRect(m_plot->axisRectCount() - 1);
            lastRect->setMargins(QMargins(0, gTopMargin, 0, gBottomMargin));
            lastRect->axis(QCPAxis::atBottom)->setTickLabels(true);
        }

        changeLineAxis(m_plot->axisRect(0));
        connect(m_plot->axisRect(0)->axis(QCPAxis::atBottom), SIGNAL(rangeChanged(QCPRange)),this, SLOT(rangeChangedTrigger(QCPRange)));

        m_plot->replot();
    }
}

void GraphicPage::setupToolBar()
{
    const int size = qApp->style()->pixelMetric(QStyle::PM_SmallIconSize);
    m_toolBar = new QToolBar(this);
    m_toolBar->setToolButtonStyle(Qt::ToolButtonIconOnly);
    m_toolBar->setIconSize(QSize(size, size));
    mainlayout = new QVBoxLayout(this);
    mainlayout->setMargin(0);
    mainlayout->setSpacing(0);
    mainlayout->addWidget(m_toolBar);
    QAction *addAction = m_toolBar->addAction(QIcon(":/resource/trace/add.png"),"Add Signal");
    connect(addAction,&QAction::triggered,this,&GraphicPage::addSignal);
    actionPause = m_toolBar->addAction(
                QIcon(":/resource/monitorpage/tb_pause.png"),
                "Pause the Plot");
    actionPause->setCheckable(true);
    //m_toolBar->addSeparator();
    lineStyleToolButton = new QToolButton(this);
    QMenu *cursor = new QMenu(this);
    cursor->addAction(QIcon(":/resource/monitorpage/no_cursor.png"),"No Cursor", this, SLOT(switchCursorType()));
    cursor->addAction(QIcon(":/resource/monitorpage/measurement_cursor.png"),"Measurement Cursor", this, SLOT(switchCursorType()), QKeySequence("ctrl+."));
    cursor->addAction(QIcon(":/resource/monitorpage/difference_cursor.png"),"Difference Cursor", this, SLOT(switchCursorType()), QKeySequence("ctrl+,"));
    lineStyleToolButton->setMenu(cursor);
    lineStyleToolButton->setPopupMode(QToolButton::InstantPopup);
    lineStyleToolButton->setToolTip("Set Cursor");
    lineStyleToolButton->setIcon(QIcon(":/resource/monitorpage/no_cursor.png"));
    m_toolBar->addWidget(lineStyleToolButton);
    connect(actionPause, &QAction::triggered, this, &GraphicPage::setPause);
    //m_toolBar->addSeparator();
    QMenu *menu = new QMenu(this);
    m_actionSingleMode = menu->addAction(QIcon(":/resource/monitorpage/single_axis_mode.png"), SINGLE_AXIS_MODE);
    m_actionSeparateMode = menu->addAction(QIcon(":/resource/monitorpage/seperate_axis_mode.png"), SEPARATE_AXIS_MODE);

    connect(m_actionSingleMode, &QAction::triggered, this, &GraphicPage::switchMode);
//    connect(m_actionAllMode, &QAction::triggered, this, &GraphicPage::switchMode);
    connect(m_actionSeparateMode, &QAction::triggered, this, &GraphicPage::switchMode);

    modeToolButton = new QToolButton(this);
    modeToolButton->setIcon(QIcon(":/resource/monitorpage/seperate_axis_mode.png"));
    modeToolButton->setMenu(menu);
    modeToolButton->setPopupMode(QToolButton::InstantPopup);
    modeToolButton->setToolTip("Set Mode");
    m_toolBar->addWidget(modeToolButton);
    //m_toolBar->addSeparator();
}

void GraphicPage::setPause()
{
    if(actionPause->isChecked()) {
        pause = true;
    } else {
        pause = false;
    }
}


void GraphicPage::setupUi()
{
    /// @date: 2023.03.24 change by laiyh
    /// @brief:窗口位置大小调节
    int w = 800;
    int h = 500;
    setGeometry(200, 50, w , h);

    setupToolBar();

    mainlayout->addWidget(createCoreWidget());

    QString blank = "  ";
    QString begin = blank + "Begin: " + QString::number(m_plot->xAxis->range().lower, 'f') + " ms" + "\n";
    QString end = blank + "End: " + QString::number(m_plot->xAxis->range().upper, 'f') + " ms" + "\n";
//    double divDoubel = (m_plot->xAxis->tickVector().at(1) - m_plot->xAxis->tickVector().at(0)) / m_plot->xAxis->ticker()->tickCount();
    m_divDouble = 0.2;
    QString div = blank + "Div: " + QString::number(m_divDouble, 'f') + " ms";
    m_lbAxisInfo->setText(begin + end + div);

    menu = new QMenu(this);
    QAction *pAddSignal = menu->addAction(tr("Add Signal"));
    QAction *pDelSignal = menu->addAction(tr("Remove Signal"));
    QAction *pChangeSignal = menu->addAction(tr("Change Value"));
    QMenu *lineStyleMenu = menu->addMenu("Line Style");
    addLineStyleAction(lineStyleMenu);
    QMenu *dotStyleMenu = menu->addMenu("Dot Style");
    addDotStyleAction(dotStyleMenu);
    //    connect(pAcMoreAxis, &QAction::triggered, this, &GraphicPage::sigValueListotCreateAxis);
    connect(m_plot->axisRect(0)->axis(QCPAxis::atBottom), SIGNAL(rangeChanged(QCPRange)),this, SLOT(rangeChangedTrigger(QCPRange)));
    connect(m_plot, SIGNAL(mouseWheel(QWheelEvent*)), this, SLOT(mouseWheelTrigger(QWheelEvent*)));
    connect(m_plot, SIGNAL(mousePress(QMouseEvent*)), this, SLOT(mousePressedTrigger(QMouseEvent*)));
    connect(m_plot, SIGNAL(mouseMove(QMouseEvent*)), this, SLOT(moveLocation(QMouseEvent*)));
    connect(m_plot, SIGNAL(mouseRelease(QMouseEvent*)), this, SLOT(mouseReleaseTrigger(QMouseEvent*)));
    connect(pAddSignal, &QAction::triggered, this, &GraphicPage::addSignal);
    connect(pDelSignal, &QAction::triggered, this, &GraphicPage::removeSignal);
    connect(pChangeSignal, &QAction::triggered, this, &GraphicPage::signalValueChange);
//    connect(m_signalList, &QTableWidget::itemDoubleClicked, this, &GraphicPage::changeSignalName);
//    connect(m_signalList, &QTableWidget::itemChanged, this, &GraphicPage::changeSignalName);
//    connect(m_plot, SIGNAL(afterReplot()), this, SLOT(updateAxisRectRange()));

    m_synchronizeRect = new QCPAxisRect(m_plot);

//    GlobalObj *obj = GlobalObj::getinstance();
//    connect(obj,&GlobalObj::setsignalName,this,&GraphicPage::addselectSignal);
    //connect(obj,&GlobalObj::setsignalName,this,&GraphicPage::addSignal);
    //connect(pAcRemoveAxis, &QAction::triggered, this, &GraphicPage::sigValueListotRemoveAxis);
}

void GraphicPage::setupTimer()
{
//    dataTimer = new QTimer(this);
//    connect(dataTimer, &QTimer::timeout, this, &GraphicPage::realtimeMove);
//    connect(dataTimer, SIGNAL(timeout()), this, SLOT(realtimeMove()));
//    if(dataTimer->isActive() == false)
//        dataTimer->start(100);
}

void GraphicPage::realtimeMove()
{
    double currentTimeMs = QDateTime::currentDateTime().toMSecsSinceEpoch()/ 1000.0;

    if(begin == 0)
        begin = currentTimeMs;

    if(currentTimeMs - lastPointKey > 0.01)
        lastPointKey = currentTimeMs;

    foreach (QCPAxisRect *rect, m_plot->axisRects()) {
        QCPAxis *axis = rect->axis(QCPAxis::atBottom, 0);
        double range = axis->range().size();
        axis->setRange(currentTimeMs - begin - 0.25, range, Qt::AlignRight);
    }

    if(pause == false)
        m_plot->replot(QCustomPlot::rpQueuedReplot);
}

void GraphicPage::realtimeMove(const quint64 currentGridPosition)
{
    QMutexLocker mutexLocker(&m_mutex);
    if(beginGridPosition == 0 || beginGridPosition > currentGridPosition) {
        beginGridPosition = currentGridPosition;
    }

//    if(currentGridPosition - lastPointPosition >= 5)
//        lastPointPosition = currentGridPosition;

    if(!pause) {
        if (lastPointPosition > currentGridPosition) {  // replay multiple times, start again
            lastPointPosition = currentGridPosition;
            for(QMap<QString, QCPGraph *>::iterator iter = m_graphs.begin();
                iter != m_graphs.end(); iter++) {
                iter.value()->data().data()->clear();
            }
        }
        if(currentGridPosition - lastPointPosition >= 100) {
            lastPointPosition = currentGridPosition;
            foreach (QCPAxisRect *rect, m_plot->axisRects()) {
                QCPAxis *axis = rect->axis(QCPAxis::atBottom, 0);
                double range = axis->range().size();
                axis->setRange(currentGridPosition - beginGridPosition - 0.25, range, Qt::AlignRight);
            }

            m_plot->replot(QCustomPlot::rpQueuedReplot);
        }
    }
}

void GraphicPage::customMenuRequested(QPoint pos)
{
    QWidget *widget = static_cast<QWidget *>(sender());
    m_isMainWidget = (sender() == m_spliter);
  //  QLOG_INFO() << sender()->metaObject()->className();
    m_axisRect = nullptr;
    for(int i = 0; i < m_plot->plotLayout()->rowCount(); i++) {
        QCPAxisRect *rect = (QCPAxisRect *)(m_plot->plotLayout()->element(i, 0));
        if (rect != nullptr) {
            if((rect->topLeft().y() < pos.y()) && (rect->bottomRight().y() > pos.y()))
                m_axisRect = rect;
        }
    }
    menu->popup(widget->mapToGlobal(pos));
}

void GraphicPage::addSignal()
{
    if(!m_sigSelectDialog)
    {
        m_sigSelectDialog = new AllDbSignalSelectDialog(this);
    }
    if(!m_sigSelectDialog->customExec()) return;

    QList<std::pair<QString,QString>> sigList;
    if(!m_sigSelectDialog->getSelectSignal(sigList)) return;

    addNewSignals(sigList);
}

void GraphicPage::addselectSignal(QString signalName)
{
//    if(signame != signalName){
//        QStringList sigNameList;
//        QStringList sigFamilyList;
//        QList<QMap<double, QString>> ticksList;
//        QList<SignalInformation> sigInfoList;
//        QSharedPointer<XFrameData> fd;
//        if (IS_BUS_FLEXRAY(m_bus)) {
//            QTimer::singleShot(10, pro->m_fibexSignalSelectDialog, &QWidget::close);
//            pro->m_fibexSignalSelectDialog->exec();

////                QMessageBox::information(this, "Infomation", QString("add Signal named %1 ").arg(signalName));

//                QList<FibexFrameKey> msgKeyList;
//                if (pro->m_fibexSignalSelectDialog->getSelectedSignal1(sigNameList, msgKeyList,signalName)) {
//                    QString str;
//                    if (isSignalExist(sigNameList,str)) {
//                        QMessageBox::information(this, "Infomation", QString("Signal named %1 have been added. Don't add it repeatedly.").arg(str));
//                        return;
//                    }
//                    TotalMessage &totalmsgs = AppSingleton<TotalMessage>::instance();
//                    for (int i = 0; i < msgKeyList.size(); i++) {
//                        fd = totalmsgs.GetFlexrayFrame(msgKeyList[i], DataBaseManager::Instance()->getFibexNetwork(m_bus), m_bus);
//                        fd->setEnable(true);
//                        if (fd->m_modifiersMap.contains(sigNameList[i])) {
//                            SignalInformation sigInfo;
//                            getSignalInfo(fd, sigNameList[i], sigInfo);
//                            sigInfoList.append(sigInfo);
//                            QMap<double, QString> ticks;
//                            getTicks(fd, sigNameList[i], ticks, BUS_TYPE(m_bus));
//                            ticksList.append(ticks);
//                            addValueChangeAttr(fd, sigInfo);
//                        }
//                    }
//                } else {
//                    return;
//                }
////            } else {
////                signame = signalName;
////                return;
////            }
//        } else if (IS_BUS_CAN(m_bus)) {
//            //if (pro->m_dbcsignalSelectDialog->exec()) {
//            QTimer::singleShot(10, pro->m_dbcsignalSelectDialog, &QWidget::close);
//            pro->m_dbcsignalSelectDialog->exec();

////                QMessageBox::information(this, "Infomation", QString("add Signal named %1 ").arg(signalName));
//                QList<quint32> msgIdList;
//                if(pro->m_dbcsignalSelectDialog->getSelectedSignal1(sigNameList, msgIdList,signalName)) {
//                    QString str;
//                    if (isSignalExist(sigNameList,str)) {
//                        QMessageBox::information(this, "Infomation", QString("Signal named %1 have been added. Don't add it repeatedly.").arg(str));
//                        return;
//                    }
//                    TotalMessage &totalmsgs = AppSingleton<TotalMessage>::instance();
//                    Vector::DBC::Network *DBCNetwork =  DataBaseManager::Instance()->getDbcNetwork(m_bus);
//                    for (int i = 0; i < sigNameList.size(); i++) {
//                        fd = totalmsgs.GetCanFrame(msgIdList[i], DBCNetwork, m_bus);
//                        fd->setEnable(true);
//                        if (fd->m_modifiersMap.contains(sigNameList[i])) {
//                            SignalInformation sigInfo;
//                            getSignalInfo(fd, sigNameList[i], sigInfo);
//                            sigInfoList.append(sigInfo);
//                            QMap<double, QString> ticks;
//                            getTicks(fd, sigNameList[i], ticks, BUS_TYPE(m_bus));
//                            ticksList.append(ticks);
//                            addValueChangeAttr(fd, sigInfo);
//                        }
//                    }
//                } else {
//                    return;
//                }
//            //}
//        } else if (IS_BUS_LIN(m_bus)) {
//            if(!pro->m_ldfSignalSelectDialog->exec())
//                return;
//            QList<quint32> msgIdList;
//            if(!pro->m_ldfSignalSelectDialog->getSelectedSignal(sigNameList, msgIdList))
//                return;
//            QString str;
//            if (isSignalExist(sigNameList,str)) {
//                QMessageBox::information(this, "Infomation", QString("Signal named %1 have been added. Don't add it repeatedly.").arg(str));
//                return;
//            }
//            TotalMessage &totalmsgs = AppSingleton<TotalMessage>::instance();
//            for(auto id=0;id<msgIdList.size();id++)
//            {
//                auto si=totalmsgs.GetLDFFrame(msgIdList.at(id),DataBaseManager::Instance()->getLdfNetwork(m_bus),m_bus);
//                si->setEnable(true);
//                if (si->m_modifiersMap.contains(sigNameList[id])) {
//                    SignalInformation sigInfo;
//                    getSignalInfo(si, sigNameList[id], sigInfo);
//                    sigInfoList.append(sigInfo);
//                    QMap<double, QString> ticks;
//                    getTicks(si, sigNameList[id], ticks, BUS_TYPE(m_bus));
//                    ticksList.append(ticks);
//                    addValueChangeAttr(si, sigInfo);
//                }
//            }
//        } else if (IS_BUS_ALL(m_bus)) {
//            if(!pro->m_allSignalSelectDialog->exec())
//                return;
//            BUS_TYPE bus;
//            QString frmName = " ";
//            QString nodeName = " ";
//            QList<quint32> msgIdList;
//            QList<FibexFrameKey> msgKeyList;
//            if (!pro->m_allSignalSelectDialog->getSelectedSignal(sigNameList, msgIdList, msgKeyList, bus))
//            {
//                return;
//            }
//            QString str;
//            if (isSignalExist(sigNameList,str))
//            {
//                QMessageBox::information(this, "Infomation", QString("Signal named %1 have been added. Don't add it repeatedly.").arg(str));
//                return;
//            }
//            for (int i = 0; i < sigNameList.size(); i++) {

//                if (!pro->m_allSignalSelectDialog->getSelectedSignalFrame(fd, sigNameList[i], msgIdList[i], msgKeyList[i], bus))
//                    return;
//                if (IS_BUS_CAN(bus)) {
//                    Vector::DBC::Network *dbcNet = DataBaseManager::Instance()->getDbcNetwork(bus);
//                    Vector::DBC::Message *frame = dbcNet->findMsgByID(msgIdList[i]);
//                    frmName = frame->name;
//                    nodeName = frame->transmitter;
//                } else if (IS_BUS_LIN(bus)) {

//                } else if(IS_BUS_FLEXRAY(bus)) {
//                    frmName = fd->name();
//                    ASAM::FIBEX::Fibex *frNet = DataBaseManager::Instance()->getFibexNetwork(bus);
//                    for(auto nodeIter = frNet->m_ecus.cbegin();
//                        nodeIter != frNet->m_ecus.cend();
//                        nodeIter++) {
//                        for(auto frmIter = nodeIter.value()->m_outputFrames.cbegin();
//                            frmIter != nodeIter.value()->m_outputFrames.cend();
//                            frmIter++) {
//                            for(auto sigIter = frmIter.value()->m_signals.cbegin();
//                                sigIter != frmIter.value()->m_signals.cend();
//                                sigIter++) {
//                                if (sigIter.value()->name() == sigNameList[i]) {
//                                    nodeName = nodeIter.value()->name();
//                                    frmName = frmIter.value()->name();
//                                    break;
//                                }
//                            }
//                        }
//                    }
//                }
//                if (fd->m_modifiersMap.contains(sigNameList[i])) {
//                    SignalInformation sigInfo;
//                    sigFamilyList.append(setSigAncestor(bus, nodeName, frmName, sigNameList[i]));
//                    getSignalInfo(fd, sigNameList[i], sigInfo);
//                    sigInfoList.append(sigInfo);
//                    QMap<double, QString> ticks;
//                    getTicks(fd, sigNameList[i], ticks, bus);
//                    ticksList.append(ticks);
//                }
//            }
//        }
//        if (!sigNameList.isEmpty()) {
//            for (int j = 0; j < sigNameList.size(); j++) {
//                if (!IS_BUS_ALL(m_bus)) {
//                    addSignalName(sigNameList[j], true);
//                } else {
//                    addSignalName(sigNameList[j], true, sigFamilyList[j]);
//                }
//                sigInfoList[j].m_sigName = sigNameList[j]/* + "%" + QString::number(m_sigCount[sigNameList[j]])*/;
//                addTicks(sigInfoList[j].m_sigName, ticksList[j]);
//            }
//        }
//    }
    //    signame = signalName;
}

void GraphicPage::onDataFrameReadyRead(const std::vector<std::shared_ptr<BusDataFrame>> &dataframes)
{
    for(int i =0;i<dataframes.size();++i)
    {
        for(auto it = dataframes[i]->sigmap.begin();it!=dataframes[i]->sigmap.end();++it)
        {
            static int timestamp = 1;
            appendOneSignal(QString("%1:%2").arg(dataframes[i]->vname).arg(it.key()),it.value(),++timestamp);
        }
    }
}

void GraphicPage::signalValueChange()
{
//    GraphicValueChangeDialog *graphicValueChangeDialog;
//    int column;
//    if (IS_BUS_ALL(m_bus)) {
//        column = 4;
//    } else {
//        column = 2;
//    }
//    for (int index = m_signalList->rowCount() - 1; index >= 0; index--) {
//        QTableWidgetItem *item = m_signalList->item(index, column);
//        if (item == nullptr) {
//            continue;
//        }
//        if (item->isSelected()) {
//            QString itemData = item->data(ROLE_DB_VALUE).toString();
//            if (m_valueChangedDialogMap.contains(itemData)) {
//                m_valueChangedDialogMap[itemData]->show();
//            } else {
//                graphicValueChangeDialog = new GraphicValueChangeDialog(m_signalValueChangeAttri[index], pro,
//                                                    m_graphs.value(item->data(ROLE_DB_VALUE).toString().split("::").last())->pen().color(), this);
//                m_valueChangedDialogMap.insert(itemData, graphicValueChangeDialog);
//                graphicValueChangeDialog->setWindowTitle("Change Value");
//                graphicValueChangeDialog->show();
//            }
//            break;
//        }
//    }
}

void GraphicPage::removeSignal()
{
    qInfo()<<"!!!!!!remove signal!";
    if (m_isMainWidget) {
        for (int i = m_signalList->rowCount() - 1; i >= 0; i--) {
            QTableWidgetItem *item = m_signalList->item(i, 2);
            if (item == nullptr) {
                continue;
            }
            if (item->isSelected()) {
               // QString sigName = item->text();
                QString realSigName = getRealSignalName(i);
                m_plot->removeGraph(m_graphs[realSigName]);
                m_graphMaxValue.remove(m_graphs[realSigName]);
//                m_sigCount[realSigName.split("%").first()]--;
                m_tracers.remove(m_graphs[realSigName]);
                m_coordTexts.remove(m_graphs[realSigName]);
                m_graphs.remove(realSigName);
                mpGraphIndexManager->removeIndex(realSigName);
                m_signalValueChangeAttri.removeAt(i);
                QString itemData = item->data(ROLE_DB_VALUE).toString();
//                if(m_valueChangedDialogMap.contains(itemData)) {
//                    delete m_valueChangedDialogMap[itemData];
//                    m_valueChangedDialogMap.remove(itemData);
//                }

                deleteAxisRect(realSigName);

                m_signalChecked.removeAt(i);

                m_signalList->removeRow(i);

                if (m_mode == eSingleMode && !m_signalChecked.empty() && m_signalChecked[m_signalList->rowCount() - 1]) {
                    clearPlot();

                    //QString sigName = m_signalList->item(m_signalList->rowCount() - 1, 2)->text();
                    QString realSigName = getRealSignalName(m_signalList->rowCount() - 1);

                    QCPAxisRect *axisRect = m_axisRects[realSigName];
                    axisRect->setMargins(QMargins(0, gTopMargin, 0, gBottomMargin));
                    axisRect->axis(QCPAxis::atBottom)->setTickLabels(true);
                    axisRect->setVisible(true);
                    //connect(axisRect, SIGNAL(mousePressEvent(QMouseEvent *, const QVariant &)), this, SLOT(showToolTip(QMouseEvent *, const QVariant &)));
                    m_plot->plotLayout()->addElement(0, 0, m_axisRects[realSigName]);
                }
                changeLineAxis(m_plot->axisRect(0));

                break;
            }
        }
    } else {
        if(m_axisRect) {
            QList<QCPGraph*> selectGraphs = m_plot->selectedGraphs();
            for (auto graph : selectGraphs) {
                QList<QTableWidgetItem*> items = m_signalList->findItems(graph->name(), Qt::MatchCaseSensitive);
                for (auto item : items) {
                    m_signalList->removeRow(item->row());
                }
                m_signalList->update();
                mpGraphIndexManager->removeIndex(graph->name());
                m_graphs.remove(graph->name());
                m_plot->removeGraph(graph);
            }
        }
    }
    m_graphicArea->widget()->setMinimumSize(m_plot->plotLayout()->minimumOuterSizeHint());
    m_plot->replot();
}

void GraphicPage::addTableWidgetItem(const QString &vname, const QString &signame, const QColor &col)
{
    //选择框
    QCheckBox *chkBox = new QCheckBox;
    chkBox->setCheckState(Qt::Checked);
    QWidget *chkBoxWidget = new QWidget;
    QHBoxLayout *hLayout = new QHBoxLayout(chkBoxWidget);
    hLayout->addWidget(chkBox);
    hLayout->setAlignment(Qt::AlignCenter);
    hLayout->setContentsMargins(0,0,0,0);

    //颜色
    QTableWidgetItem *colorItem = new QTableWidgetItem;
    QImage image(15, 15, QImage::Format_RGB32);
    image.fill(col);
    colorItem->setFlags(colorItem->flags() & (~Qt::ItemIsEditable));
    colorItem->setIcon(QIcon(QPixmap::fromImage(image)));

    //chn
    QTableWidgetItem *chnItem = new QTableWidgetItem;
    chnItem->setText(vname);
    chnItem->setFlags(chnItem->flags() & (~Qt::ItemIsEditable));

    //signame
    QTableWidgetItem *sigItem = new QTableWidgetItem;
    sigItem->setText(signame);
    sigItem->setFlags(chnItem->flags() & (~Qt::ItemIsEditable));

    m_signalList->insertRow(m_signalList->rowCount());
    int newIdx = m_signalList->rowCount()-1;
    m_signalList->setCellWidget(newIdx,0,chkBox);
    m_signalList->setItem(newIdx,1,colorItem);
    m_signalList->setItem(newIdx,2,chnItem);
    m_signalList->setItem(newIdx,3,sigItem);
    m_signalList->setCurrentItem(sigItem);
    m_signalList->update();

    connect(chkBox, &QCheckBox::clicked, this, &GraphicPage::switchDisplay);
}

void GraphicPage::addCurve(const QString &vname, const QString &signame, const QColor &col)
{
    QPen pen(col);
    QCPAxisRect *axisRect = nullptr;
    const QString realName = QString("%1:%2").arg(vname).arg(signame);
    if (m_mode == eSingleMode) {
        clearPlot();
        axisRect = createAxisRect(0, realName, colorIndex);
    } else if (m_mode == eSeparateMode) {
        axisRect = createAxisRect(m_plot->axisRectCount(), realName, col,true);
    } else {
        return;
    }
    axisRect->setMinimumSize(300, 300);
    const QString realname = QString("%1:%2").arg(vname).arg(signame);
    QCPGraph *graph = m_plot->addGraph(axisRect->axis(QCPAxis::atBottom), axisRect->axis(QCPAxis::atLeft));
    m_graphs.insert(realname, graph); //the same signal name have be added suffix
    m_graphMaxValue.insert(graph, 0);
    graph->setName(realname);
    graph->setPen(pen);
    graph->setSelectable(QCP::stSingleData);
    graph->setAdaptiveSampling(true);
    graph->setScatterStyle(QCPScatterStyle(QCPScatterStyle::ssDisc, pen, QBrush(getColor(colorIndex)), m_plotPointSize));
    graph->rescaleValueAxis(true);


    //wj*******************************
    QCPItemTracer *tracer = new QCPItemTracer(m_plot);
    tracer->setVisible(false);
    tracer->setSelectable(true);
    tracer->setSelectedPen(QPen(Qt::black));
    tracer->setStyle(QCPItemTracer::tsPlus);
    tracer->setClipToAxisRect(true);
    tracer->setClipAxisRect(axisRect);
    tracer->setInterpolating(false);
    tracer->setGraph(graph);
    m_tracers.insert(graph, tracer);
    QCPItemText *text = new QCPItemText(m_plot);
    text->position->setType(QCPItemPosition::ptAxisRectRatio);
    text->setPen(QPen(Qt::black));
    text->position->setParentAnchor(tracer->position);
    text->position->setType(QCPItemPosition::ptAbsolute);
    text->setVisible(false);
    text->setClipToAxisRect(true);
    text->setClipAxisRect(axisRect);
    m_coordTexts.insert(graph, text);
    m_signalChecked.append(true);

    m_graphicArea->widget()->setMinimumSize(m_plot->plotLayout()->minimumOuterSizeHint());
    m_plot->replot();

    //选中新添加的信号
    //m_signalList->itemAt(0,m_signalList->rowCount()-1);
    qInfo() << m_signalList->rowCount();
    QModelIndex curMidx = m_signalList->model()->index(m_signalList->rowCount()-1,0);
    singleSignalSelected(curMidx);
}

int GraphicPage::getMaxAxisId()
{
    QStringList attr;
    int max = 0, tmp = 0;

    for(int i = 0; i < attr.size(); i++) {
        tmp = attr[i].mid(attr[i].lastIndexOf("_") + 1).toInt();
        if(tmp > max)
            max = tmp;
    }
    return max;
}

void GraphicPage::slotCreateAxis()
{
    createAxis(NULL);
}

void GraphicPage::slotRemoveAxis()
{
    if (m_axisRect) {
        m_plot->plotLayout()->remove(qobject_cast<QCPLayoutElement*>(m_axisRect));
    }
    m_plot->rescaleAxes();
    m_plot->plotLayout()->simplify();
    m_plot->plotLayout()->updateLayout();
    m_plot->replot();
}

QCPAxisRect *GraphicPage::createAxis(const QString *n)
{
    QCPAxisRect *rect;
    QString rectName;

    if(!n || n->isEmpty())
        rectName = pickupPlotName(getMaxAxisId());
    else
        rectName = *n;

    if(rectName.isEmpty())
        return NULL;

    //m_mdiSectionConfig[rectName] = "1";

    rect = new QCPAxisRect(m_plot);
    rect->axis(QCPAxis::atLeft, 0)->setLabel(rectName.mid(graphicPage.size() + 1 + name.size() + 1));
    changeLineAxis(m_plot->axisRect(0));
    //connect(rect, SIGNAL(mousePressEvent(QMouseEvent *, const QVariant &)), this, SLOT(showToolTip(QMouseEvent *, const QVariant &)));
    m_plot->plotLayout()->addElement(elementCount++, 0, rect);
    m_plot->plotLayout()->simplify();
    m_plot->replot();

    return rect;
}

//绘制信号点
void GraphicPage::appendOneSignal(const QString &sigAncestor, const SigValueInfo &sigInfo, const quint64 timeStamp)
{
//    static quint64 s_cnt = 0;
    static int max = 0;
    if (m_graphs.size() == 0) return;
    realtimeMove(timeStamp);
    // 1ms 1 grid lot
    const double &value = sigInfo.phyValue;
//    double now = QDateTime::currentDateTime().toMSecsSinceEpoch()/ 1000.0;
    auto iter = m_graphs.constBegin();
//    s_cnt++;
    while (iter != m_graphs.constEnd()) {
        if(sigAncestor == iter.value()->name()/*.split("%").first()*/) {
            QSharedPointer<QCPGraphDataContainer> container = iter.value()->data();
            if (container->size() >= signalMaxNum) {
                container->removeLeft(signalMaxNum / 3);
            }
            iter.value()->addData(timeStamp - beginGridPosition, value);
            if(m_graphMaxValue[iter.value()] < value) {
                m_graphMaxValue[iter.value()] = value;
                iter.value()->rescaleValueAxis(true);
            }
        }

        iter++;
    }
}

void GraphicPage::rangeChangedTrigger(const QCPRange &newRange)
{
    if(m_cursorType == CursorType::NoCursor) {
        setNoCursorText();
    }
}

void GraphicPage::mouseWheelTrigger(QWheelEvent *event)
{
    if(event->angleDelta().y() > 0 && m_divDouble <= 0.006) {
        m_plot->setInteractions(m_plot->interactions() & ~(QCP::iRangeZoom));
    } else {
        m_plot->setInteractions(m_plot->interactions() | QCP::iRangeZoom);
    }
}

void GraphicPage::switchDisplay()
{
    QCheckBox* checkbox = qobject_cast<QCheckBox *>(sender());
    QWidget* w = checkbox->parentWidget();
    int x = w->frameGeometry().x();
    int y = w->frameGeometry().y();
    QModelIndex index = m_signalList->indexAt(QPoint(x,y));
    int row = index.row();

    m_signalList->setCurrentItem(m_signalList->item(row, 2));
    QCPAxisRect *axisRect = m_axisRects[getRealSignalName(row)];


    if(checkbox->isChecked()) {
        if (m_baseAxisRect == nullptr) {
            m_plot->plotLayout()->clear();
            m_baseAxisRect = axisRect;
        }

        if (m_mode == eSeparateMode) {
            int count = 0;
            for (int i = 0;i < row;i++) {
                count += int(m_signalChecked[i]);
            }

            m_plot->plotLayout()->insertRow(count);
            m_plot->plotLayout()->addElement(count, 0, axisRect);

            for (auto axisRect : m_plot->axisRects()) {
                axisRect->setMargins(QMargins(0, gTopMargin, 0, gBottomMargin));
                axisRect->axis(QCPAxis::atBottom)->setTickLabels(false);
            }
        } else if (m_mode == eSingleMode) {
            clearPlot();
            m_plot->plotLayout()->addElement(0, 0, axisRect);
            m_baseAxisRect = axisRect;
        }
        axisRect->setVisible(true);
        m_signalChecked[row] = true;
    }
    else {
        if (m_plot->plotLayout()->take(axisRect)) {
            m_plot->plotLayout()->simplify();
            axisRect->setVisible(false);
        }
        if (m_baseAxisRect == axisRect) {
            m_baseAxisRect = nullptr;
            if (m_plot->axisRectCount() > 0) {
                m_baseAxisRect = m_plot->axisRect(0);
            }
        }
        m_signalChecked[row] = false;
    }

    if (m_baseAxisRect == nullptr) {
        m_plot->plotLayout()->addElement(0, 0, new QCPAxisRect(m_plot));
    } else {
        QCPAxisRect *lastRect = m_plot->axisRect(m_plot->axisRectCount() - 1);
        lastRect->setMargins(QMargins(0, gTopMargin, 0, gBottomMargin));
        lastRect->axis(QCPAxis::atBottom)->setTickLabels(true);
    }

    changeLineAxis(m_plot->axisRect(0));
    connect(m_plot->axisRect(0)->axis(QCPAxis::atBottom), SIGNAL(rangeChanged(QCPRange)),this, SLOT(rangeChangedTrigger(QCPRange)));

    m_plot->replot();
}

QCPAxisRect* GraphicPage::createAxisRect(int row, QString realsigName,const QColor &color, bool addToGraphic)
{
    //m_baseAxisRect is empty means the rects is the first rect and to plot
    //need to delete the default rect
    QCPAxisRect *axisRect=nullptr;
    if (m_baseAxisRect == nullptr) {
        if(addToGraphic)
        {
            m_baseAxisRect=m_plot->axisRect(0);
            axisRect=m_plot->axisRect(0);
        }
        else
        {
            axisRect = new QCPAxisRect(m_plot);
            axisRect->setMinimumSize(300, 300);
            axisRect->axis(QCPAxis::atBottom)->setTickLabels(true);
        }
    }
    else{
        axisRect = new QCPAxisRect(m_plot);
        axisRect->setMinimumSize(300, 300);
        axisRect->axis(QCPAxis::atBottom)->setTickLabels(true);
        if(addToGraphic)
        {
            m_plot->plotLayout()->insertRow(row);
            m_plot->plotLayout()->addElement(row, 0, axisRect);
            axisRect->axis(QCPAxis::atBottom)->setLabel("time(ms)");

            auto rc= m_plot->axisRect(m_plot->axisRectCount()-2);
            rc->axis(QCPAxis::atBottom)->setLabel("");
            rc->axis(QCPAxis::atBottom)->setTickLabels(false);
            rc->setAutoMargins(QCP::MarginSide::msLeft | QCP::MarginSide::msRight);
        }
    }
    axisRect->setMargins(QMargins(0, gTopMargin, 0, gBottomMargin));
  //  connect(axisRect, SIGNAL(QCPAxisRect::mousePressEvent(QMouseEvent*,const QVariant&)), this, SLOT(showToolTip(QMouseEvent*, const QVariant&)));
    m_axisRects.insert(realsigName, axisRect);
    axisRect->axis(QCPAxis::atBottom)->setRange(0, 500, Qt::AlignRight);

    changeLineAxis(m_plot->axisRect(0));

    axisRect->setAutoMargins(QCP::MarginSide::msLeft | QCP::MarginSide::msRight);

    axisRect->setMarginGroup(QCP::msLeft | QCP::MarginSide::msRight, m_marginGroup);

    connect(m_synchronizeRect->axis(QCPAxis::atBottom), SIGNAL(rangeChanged(QCPRange)), axisRect->axis(QCPAxis::atBottom), SLOT(setRange(QCPRange)));
    connect(axisRect->axis(QCPAxis::atBottom), SIGNAL(rangeChanged(QCPRange)), m_synchronizeRect->axis(QCPAxis::atBottom), SLOT(setRange(QCPRange)));

    connect(axisRect->axis(QCPAxis::atBottom), SIGNAL(rangeChanged(QCPRange)), this, SLOT(rangeChangedTrigger(QCPRange)));
    //connect(m_plot->axisRect(0)->axis(QCPAxis::atBottom), SIGNAL(rangeChanged(QCPRange)), this, SLOT(rangeChangedTrigger(QCPRange)));


    axisRect->axis(QCPAxis::atLeft)->setBasePen(color);
    axisRect->axis(QCPAxis::atLeft)->setTickPen(color);
    axisRect->axis(QCPAxis::atLeft)->setTickLabelColor(color);

    QFont font = qApp->font();
    font.setPointSize(7);
    axisRect->axis(QCPAxis::atLeft)->setTickLabelFont(font);

    return axisRect;
}

void GraphicPage::deleteAxisRect(QString sigName)
{
    int rectCount = m_plot->axisRectCount();
    if (m_axisRects[sigName] == m_plot->plotLayout()->elementAt(rectCount - 1) && rectCount > 1) {
        QCPAxisRect *lastAxisRect = qobject_cast<QCPAxisRect*>(m_plot->plotLayout()->elementAt(rectCount - 2));
        if (lastAxisRect) {
            lastAxisRect->setAutoMargins(QCP::MarginSide::msLeft | QCP::MarginSide::msRight);
            lastAxisRect->setMargins(QMargins(0, gTopMargin, 0, gBottomMargin));
            lastAxisRect->axis(QCPAxis::atBottom)->setTickLabels(true);
        }
    }

    if (m_axisRects[sigName] == m_baseAxisRect) {
        m_baseAxisRect = nullptr;
        QMap<QString, QCPAxisRect*>::iterator iter;
        for (iter = m_axisRects.begin(); iter != m_axisRects.end(); iter++) {
            if (iter.key() == sigName || !m_plot->axisRects().contains(iter.value())) {
                continue;
            }

            if (!m_baseAxisRect) {
                m_baseAxisRect = iter.value();
                continue;
            }
            connect(m_baseAxisRect->axis(QCPAxis::atBottom), SIGNAL(rangeChanged(QCPRange)), this, SLOT(rangeChangedTrigger(QCPRange)));
            connect(iter.value()->axis(QCPAxis::atBottom), SIGNAL(rangeChanged(QCPRange)), this, SLOT(rangeChangedTrigger(QCPRange)));
            connect(m_baseAxisRect->axis(QCPAxis::atBottom), SIGNAL(rangeChanged(QCPRange)), iter.value()->axis(QCPAxis::atBottom), SLOT(setRange(QCPRange)));
            connect(iter.value()->axis(QCPAxis::atBottom), SIGNAL(rangeChanged(QCPRange)), m_baseAxisRect->axis(QCPAxis::atBottom), SLOT(setRange(QCPRange)));
        }
    }
    m_plot->plotLayout()->remove(m_axisRects[sigName]);
  //  disconnect(m_axisRects[sigName], SIGNAL(mousePressEvent(QMouseEvent *, const QVariant &)), this, SLOT(showToolTip(QMouseEvent *, const QVariant &)));
    m_axisRects[sigName] = nullptr;
    m_axisRects.remove(sigName);
    if (m_baseAxisRect == nullptr) {
        m_plot->plotLayout()->addElement(0, 0, new QCPAxisRect(m_plot));
        changeLineAxis(m_plot->axisRect(0));
    }

    m_plot->plotLayout()->simplify();
}

void GraphicPage::lineStyleChanged()
{
    QAction *action = (QAction*)sender();
    for(auto iter = m_graphs.begin(); iter != m_graphs.end(); iter++) {
        iter.value()->setLineStyle(lineStyleMap.value(action->text()));
    }
    m_plot->replot();
}

void GraphicPage::dotStyleChanged()
{
    QAction *action = qobject_cast<QAction*>(sender());
    for(auto iter = m_graphs.begin(); iter != m_graphs.end(); iter++) {
        iter.value()->setScatterStyle(QCPScatterStyle(dotStyleMap.value(action->text()), m_plotPointSize));
    }
    m_plot->replot();
}

void GraphicPage::mousePressedTrigger(QMouseEvent *event)
{
    double range = m_plot->axisRect(0)->axis(QCPAxis::atBottom)->range().size();
    double ratio = range / 40;
    double xVal = m_plot->axisRect(0)->axis(QCPAxis::atBottom)->pixelToCoord(event->x());
    if (m_cursorType == CursorType::MeasurementCursor && fabs(xVal - m_line1V->point1->key()) < ratio) {
        m_plot->setInteractions(m_plot->interactions() & ~(QCP::iRangeDrag));
        setCursor(Qt::SizeHorCursor);
        line1XVal = xVal;
        m_line1V->setSelected(true);
    } else if (m_cursorType == CursorType::DifferenceCursor) {
        if(fabs (xVal - m_line1V->point1->key()) < ratio) {
            setCursor(Qt::SizeHorCursor);
            m_plot->setInteractions(m_plot->interactions() & ~(QCP::iRangeDrag));
            line2XVal = xVal;
            m_line1V->setSelected(true);
        } else if(fabs (xVal - m_line2V->point1->key()) < ratio) {
            setCursor(Qt::SizeHorCursor);
            m_plot->setInteractions(m_plot->interactions() & ~(QCP::iRangeDrag));
            line2XVal = xVal;
            m_line2V->setSelected(true);
        }
    } else {
        double coordX, coordY;
        QCPAxisRect *rect = getMouseInRect(event->x(), event->y());
        if(rect != nullptr) {
            if(rect->graphs().isEmpty()){
                return;
            }
            if(m_tracers.contains(rect->graphs().at(0))) {
                QCPItemTracer *tracer = m_tracers.value(rect->graphs().at(0));
                QCPItemText *text = m_coordTexts.value(rect->graphs().at(0));
                tracer->setGraphKey(rect->axis(QCPAxis::atBottom)->pixelToCoord(event->x()));
                tracer->updatePosition();
                coordX = tracer->position->key();
                coordY = tracer->position->value();
                if(fabs(event->y() - tracer->position->pixelPosition().y()) < 8) {
                    text->position->setPixelPosition(tracer->position->pixelPosition() + QPointF(27 , -8));
                    tracer->setVisible(true);
                    text->setVisible(true);
                    text->setText(QString("%1,%2").arg(QString::number(coordX)).arg(QString::number(coordY)));
                } else {
                    tracer->setVisible(false);
                    text->setVisible(false);
                }
            }
        }
    }
}

void GraphicPage::moveLocation(QMouseEvent *event)
{
    if(event->buttons() == Qt::LeftButton) {
       double xVal = m_plot->axisRect(0)->axis(QCPAxis::atBottom)->pixelToCoord(event->x());
        if (m_cursorType == CursorType::MeasurementCursor && m_line1V->selected() == true) {
            m_tipText->setVisible(true);
            m_line1V->point1->setCoords(xVal, 1);
            m_line1V->point2->setCoords(xVal, 0);
            line1XVal = xVal;
        } else if(m_cursorType == CursorType::DifferenceCursor) {
                if(m_line1V->selected() == true) {
                m_tipText->setVisible(true);
                m_line1V->point1->setCoords(xVal, 1);
                m_line1V->point2->setCoords(xVal, 0);
                line1XVal = xVal;
            } else if(m_line2V->selected() == true) {
                m_tipText->setVisible(true);
                m_line2V->point1->setCoords(xVal, 1);
                m_line2V->point2->setCoords(xVal, 0);
                line2XVal = xVal;
                }
        }
        m_newXVal = m_plot->axisRect(0)->axis(QCPAxis::atBottom)->pixelToCoord(event->x());
        if(m_oldXVal != m_newXVal) {
            m_oldXVal = m_newXVal;
            double yVal = m_plot->axisRect(0)->axis(QCPAxis::atLeft)->pixelToCoord(event->y());
            double xSize = m_plot->axisRect(0)->axis(QCPAxis::atBottom)->range().size();
            double ySize = m_plot->axisRect(0)->axis(QCPAxis::atLeft)->range().size();
            m_tipText->position->setAxes(m_plot->axisRect(0)->axis(QCPAxis::atBottom), m_plot->axisRect(0)->axis(QCPAxis::atLeft));
            m_tipText->position->setCoords(m_newXVal + xSize / 18, yVal - ySize / 30);
            m_tipText->setText(QString("t:%1").arg(QString::number(m_newXVal, 'f', 3)));
           // QToolTip::showText(QPoint(event->globalX(),event->globalY()), QString("X:%1").arg(QString::number(m_newXVal, 'f', 3)));
        }
        m_lbAxisInfo->setText("  Time:\n  t:" + QString::number(xVal, 'f', 3) + "ms");
        m_plot->replot();
    }
}

void GraphicPage::mouseReleaseTrigger(QMouseEvent *event)
{
    if(!(event->buttons() & Qt::LeftButton)) {
        m_plot->setInteractions(m_plot->interactions() | QCP::iRangeDrag);
        setCursor(Qt::ArrowCursor);
        if(m_cursorType == CursorType::MeasurementCursor && m_line1V->selected() == true) {
            m_line1V->setSelected(false);
        } else if(m_cursorType == CursorType::DifferenceCursor) {
            setDiffCursorText();
            if(m_line1V->selected() == true) {
                m_line1V->setSelected(false);
            } else if(m_line2V->selected() == true) {
                m_line2V->setSelected(false);
            }
        }
        m_tipText->setVisible(false);
        m_plot->replot();
    }
}

void GraphicPage::switchCursorType()
{
    QAction *action = (QAction*)sender();
    if(action->text() == "No Cursor") {
        lineStyleToolButton->setIcon(QIcon(":/resource/monitorpage/no_cursor.png"));
        m_cursorType = CursorType::NoCursor;
        setNoCursorText();
        if(m_line1V != nullptr) {
            m_plot->removeItem(m_line1V);
            m_line1V = nullptr;
        }
        if(m_line2V != nullptr) {
            m_plot->removeItem(m_line2V);
            m_line2V = nullptr;
        }
    } else if(action->text() == "Measurement Cursor") {
        lineStyleToolButton->setIcon(QIcon(":/resource/monitorpage/measurement_cursor.png"));
        m_cursorType = CursorType::MeasurementCursor;
        if(m_line1V == nullptr) {
            m_line1V = new QCPItemStraightLine(m_plot);
            m_line1V->setPen(QPen(Qt::red, 1));
            m_line1V->setSelectedPen(QPen(Qt::black, 1));
            m_line1V->setSelectable(true);
            m_line1V->setClipToAxisRect(false);
        }
        double lower = m_plot->axisRect(0)->axis(QCPAxis::atBottom)->range().lower;
        double upper = m_plot->axisRect(0)->axis(QCPAxis::atBottom)->range().upper;
        line1XVal = lower + (upper - lower) / 2;
        m_line1V->point1->setCoords(line1XVal, 1);
        m_line1V->point2->setCoords(line1XVal, 0);
        m_lbAxisInfo->setText("  Time:\n  t:" + QString::number(m_line1V->point1->key(), 'f', 3) + "ms");
        if(m_line2V) {
            m_plot->removeItem(m_line2V);
            m_line2V = nullptr;
        }
    } else if(action->text() == "Difference Cursor") {
        lineStyleToolButton->setIcon(QIcon(":/resource/monitorpage/difference_cursor.png"));
        m_cursorType = CursorType::DifferenceCursor;
        if(m_line1V == nullptr) {
            m_line1V = new QCPItemStraightLine(m_plot);
            m_line1V->setPen(QPen(Qt::red, 1));
            m_line1V->setSelectedPen(QPen(Qt::black, 1));
            m_line1V->setSelectable(true);
            m_line1V->setClipToAxisRect(false);
        }
        double lower = m_plot->axisRect(0)->axis(QCPAxis::atBottom)->range().lower;
        double upper = m_plot->axisRect(0)->axis(QCPAxis::atBottom)->range().upper;
        line1XVal = lower + (upper - lower) / 3;
        m_line1V->point1->setCoords(line1XVal, 1);
        m_line1V->point2->setCoords(line1XVal, 0);
        if(m_line2V == nullptr) {
            m_line2V = new QCPItemStraightLine(m_plot);
            m_line2V->setPen(QPen(Qt::blue, 1));
            m_line2V->setSelectedPen(QPen(Qt::black, 1));
            m_line2V->setSelectable(true);
            m_line2V->setClipToAxisRect(false);
        }
        line2XVal = lower + (upper - lower) * 2 / 3;
        m_line2V->point1->setCoords(line2XVal, 1);
        m_line2V->point2->setCoords(line2XVal, 0);
        setDiffCursorText();
    }
    if(m_line1V != nullptr) {
        m_line1V->point1->setType(QCPItemPosition::ptPlotCoords);
        m_line1V->point2->setType(QCPItemPosition::ptPlotCoords);
        m_line1V->setLayer("overlay");
    }
    if(m_line2V != nullptr) {
        m_line2V->point1->setType(QCPItemPosition::ptPlotCoords);
        m_line2V->point2->setType(QCPItemPosition::ptPlotCoords);
        m_line2V->setLayer("overlay");
    }
    changeLineAxis(m_plot->axisRect(0));
    m_plot->replot();
}

void GraphicPage::switchMode()
{
    QAction *action = qobject_cast<QAction *>(sender());
    if (!action) {
        return;
    }

    if (action->text() == SINGLE_AXIS_MODE) {
        modeToolButton->setIcon(QIcon(":/resource/monitorpage/single_axis_mode.png"));
        m_mode = eSingleMode;
    } else if (action->text() == ALL_AXIS_MODE)
        m_mode = eAllMode;
    else {
        modeToolButton->setIcon(QIcon(":/resource/monitorpage/seperate_axis_mode.png"));
        m_mode = eSeparateMode;
    }

    if(m_signalChecked.empty()) return;

    clearPlot();

    if (action->text() == SINGLE_AXIS_MODE) {
        m_mode = eSingleMode;

        if (m_signalChecked[m_signalList->currentRow()]) {
            QString realSigName = getRealSignalName(m_signalList->currentRow());
            QCPAxisRect * axisRect = m_axisRects[realSigName];
            axisRect->setMargins(QMargins(0, gTopMargin, 0, gBottomMargin));
            axisRect->axis(QCPAxis::atBottom)->setTickLabels(true);
            axisRect->setVisible(true);
            m_plot->plotLayout()->addElement(0, 0, axisRect);
            m_baseAxisRect = axisRect;
        }
        renewLine();
    } else if (action->text() == ALL_AXIS_MODE) {
        m_mode = eAllMode;
    } else {
        m_mode = eSeparateMode;

        int count = 0;

        for (int row = 0;row < m_signalChecked.size();row++) {
            if (!m_signalChecked[row]) {
                continue;
            }

          //  QString sigName = m_signalList->item(row, 2)->text();
            QString realSigName = getRealSignalName(row);
            m_plot->plotLayout()->insertRow(count);
            QCPAxisRect * axisRect = m_axisRects[realSigName];
            axisRect->setMargins(QMargins(0, gTopMargin, 0, gBottomMargin));
            axisRect->axis(QCPAxis::atBottom)->setTickLabels(false);
            axisRect->setVisible(true);
            m_plot->plotLayout()->addElement(count, 0, axisRect);

            if (m_baseAxisRect == nullptr) {
                m_baseAxisRect = axisRect;
            }

            count++;
        }
        if (m_baseAxisRect != nullptr) {
            QCPAxisRect *lastRect = m_plot->axisRect(m_plot->axisRectCount() - 1);
            lastRect->setMargins(QMargins(0, gTopMargin, 0, gBottomMargin));
            lastRect->axis(QCPAxis::atBottom)->setTickLabels(true);
        }
    }

    if (m_baseAxisRect == nullptr) {
        m_plot->plotLayout()->addElement(0, 0, new QCPAxisRect(m_plot));
    }

    changeLineAxis(m_plot->axisRect(0));
    connect(m_plot->axisRect(0)->axis(QCPAxis::atBottom), SIGNAL(rangeChanged(QCPRange)),this, SLOT(rangeChangedTrigger(QCPRange)));

    m_graphicArea->widget()->setMinimumSize(m_plot->plotLayout()->minimumOuterSizeHint());
    m_plot->replot();
}

void GraphicPage::singleSignalSelected(const QModelIndex &index)
{
    if (m_mode != eSingleMode) {
        return;
    }

    int row = index.row();
    clearPlot();

  //  QString alias = m_signalList->item(row, 2)->text();
    QString sigName = getRealSignalName(row);

    if (m_signalChecked[row]) {
        QCPAxisRect *axisRect = m_axisRects[sigName];
        axisRect->setMargins(QMargins(0, gTopMargin, 0, gBottomMargin));
        axisRect->axis(QCPAxis::atBottom)->setTickLabels(true);
        axisRect->setVisible(true);
        m_plot->plotLayout()->addElement(0, 0, axisRect);
        m_baseAxisRect = axisRect;
    }
    if (m_baseAxisRect == nullptr) {
        m_plot->plotLayout()->addElement(0, 0, new QCPAxisRect(m_plot));
    }
    renewLine();
    connect(m_plot->axisRect(0)->axis(QCPAxis::atBottom), SIGNAL(rangeChanged(QCPRange)),this, SLOT(rangeChangedTrigger(QCPRange)));
    m_plot->replot();
}

inline void GraphicPage::setDiffCursorText()
{
    double line1X = m_line1V->point1->key();
    double line2X = m_line2V->point1->key();
    m_lbAxisInfo->setText("  t0=" + QString::number(line1X, 'f', 3) + " ms\n"
                        + "  t1=" + QString::number(line2X, 'f', 3) + " ms\n"
                        + "  dt=" + QString::number(line2X - line1X, 'f', 3) + " ms");
}

inline void GraphicPage::setNoCursorText()
{
    QString unit = " ms";
    QString blank = "  ";
    double beginNum = m_plot->axisRect(0)->axis(QCPAxis::atBottom)->range().lower;
    double endNum = m_plot->axisRect(0)->axis(QCPAxis::atBottom)->range().upper;
    QVector<double> tickVector = m_plot->axisRect(0)->axis(QCPAxis::atBottom)->tickVector();
    if (tickVector.empty()) {
        return;
    }
    m_divDouble =  (tickVector.at(1) - tickVector.at(0)) / m_plot->axisRect(0)->axis(QCPAxis::atBottom)->ticker()->tickCount();
    if(m_divDouble >= 1000) {
        m_divDouble /= 1000;
        beginNum /= 1000;
        endNum /= 1000;
        unit = " s";
    }
    QString begin = blank + "Begin: " + QString::number(beginNum, 'f', 3) + unit + "\n";
    QString end = blank + "End: " + QString::number(endNum, 'f', 3) + unit + "\n";
    QString div = blank + "Div: " + QString::number(m_divDouble, 'f', 3) + unit;
    m_lbAxisInfo->setText(begin + end + div);
}

inline void GraphicPage::changeLineAxis(QCPAxisRect *rect)
{
    if(m_line1V) {
        m_line1V->point1->setAxisRect(rect);
        m_line1V->point2->setAxisRect(rect);
        m_line1V->point1->setAxes(rect->axis(QCPAxis::atBottom), rect->axis(QCPAxis::atLeft));
        m_line1V->point2->setAxes(rect->axis(QCPAxis::atBottom), rect->axis(QCPAxis::atLeft));
    }
    if(m_line2V) {
        m_line2V->point1->setAxisRect(rect);
        m_line2V->point2->setAxisRect(rect);
        m_line2V->point1->setAxes(rect->axis(QCPAxis::atBottom), rect->axis(QCPAxis::atLeft));
        m_line2V->point2->setAxes(rect->axis(QCPAxis::atBottom), rect->axis(QCPAxis::atLeft));
    }
}

void GraphicPage::clearPlot()
{
    for (auto axisRect : m_axisRects) {
        m_plot->plotLayout()->take(axisRect);
        axisRect->setVisible(false);
    }

    m_plot->plotLayout()->clear();
    m_baseAxisRect = nullptr;
}

void GraphicPage::addLineStyleAction(QMenu *menu)
{
    menu->addAction(QIcon(":/resource/monitorpage/none.png"), "None", this, SLOT(lineStyleChanged()));
    menu->addAction(QIcon(":/resource/monitorpage/line.png"), "Line", this, SLOT(lineStyleChanged()));
    menu->addAction(QIcon(":/resource/monitorpage/stepLeft.png"), "StepLeft", this, SLOT(lineStyleChanged()));
    menu->addAction(QIcon(":/resource/monitorpage/stepRight.png"), "StepRight", this, SLOT(lineStyleChanged()));
    menu->addAction(QIcon(":/resource/monitorpage/stepCenter.png"), "StepCenter",this,  SLOT(lineStyleChanged()));
    menu->addAction(QIcon(":/resource/monitorpage/impulse.png"), "Impulse", this, SLOT(lineStyleChanged()));
}

void GraphicPage::addDotStyleAction(QMenu *menu)
{
    menu->addAction(QIcon(":/resource/monitorpage/cross.png"), "Cross", this, SLOT(dotStyleChanged()));
    menu->addAction(QIcon(":/resource/monitorpage/plus.png"), "Plus", this, SLOT(dotStyleChanged()));
    menu->addAction(QIcon(":/resource/monitorpage/circle.png"), "Circle", this, SLOT(dotStyleChanged()));
    menu->addAction(QIcon(":/resource/monitorpage/disc.png"), "Disc", this, SLOT(dotStyleChanged()));
    menu->addAction(QIcon(":/resource/monitorpage/square.png"), "Square", this, SLOT(dotStyleChanged()));
    menu->addAction(QIcon(":/resource/monitorpage/diamond.png"), "Diamond", this, SLOT(dotStyleChanged()));
    menu->addAction(QIcon(":/resource/monitorpage/triangle.png"), "Triangle", this, SLOT(dotStyleChanged()));
    menu->addAction("Custom", this, SLOT(dotStyleChanged()));
}

void GraphicPage::renewLine()
{
    if(m_line1V) {
        delete m_line1V;
        m_line1V = new QCPItemStraightLine(m_plot);
        m_line1V->setPen(QPen(Qt::red, 1));
        m_line1V->setSelectedPen(QPen(Qt::black, 1));
        m_line1V->setSelectable(true);
        m_line1V->setClipToAxisRect(false);
        m_line1V->point1->setCoords(line1XVal, 1);
        m_line1V->point2->setCoords(line1XVal, 0);
    }
    if(m_line2V) {
        delete m_line2V;
        m_line2V = new QCPItemStraightLine(m_plot);
        m_line2V->setPen(QPen(Qt::blue, 1));
        m_line2V->setSelectedPen(QPen(Qt::black, 1));
        m_line2V->setSelectable(true);
        m_line2V->setClipToAxisRect(false);
        m_line2V->point1->setCoords(line2XVal, 1);
        m_line2V->point2->setCoords(line2XVal, 0);
    }
}

void GraphicPage::getSignalInfo(const QList<QVariant> datas, const QString &sigName, SignalInformation &sigInfo)
{
//    QString realSigName = sigName/*.split('%').at(0)*/;

//    if (!fd->m_modifiersMap.contains(realSigName)) {
//        return;
//    }

//    sigInfo.m_sigName = realSigName;

//    if (IS_BUS_FLEXRAY(m_bus)) {
//        auto &modifier = fd->m_modifiersMap[realSigName];
//        const ASAM::FIBEX::FBSignal *FBSignal = modifier.m_xDbSignal.getFibexSignalPtr();
//        sigInfo.m_unit = FBSignal->m_unit;
//        sigInfo.m_valueList = FBSignal->getValueDescriptionTextAll();
//        double defaultRawValue = 0;
//        FBSignal->getDefaultValue(defaultRawValue);
//        sigInfo.m_valueList.append(QString("%1").arg(FBSignal->rawToPhysicalValue(defaultRawValue)));
//        sigInfo.m_minPhyValue = FBSignal->m_minimumPhysicalValue;
//        sigInfo.m_maxPhyValue = FBSignal->m_maximumPhysicalValue;
//    } else if (IS_BUS_CAN(m_bus)) {
//        auto &modifier = fd->m_modifiersMap[realSigName];
//        const Vector::DBC::Signal *DBCSignal = modifier.m_xDbSignal.getDbcSignalPtr();
//        sigInfo.m_unit = DBCSignal->unit;
//        sigInfo.m_valueList = DBCHelper::getSignalDescriptionValues(DBCSignal);
//        double v = 0;
//        bool ok;
//        v =  DBCHelper::getDefaultSignalValue(DBCSignal, DataBaseManager::Instance()->getDbcNetwork(m_bus), &ok);
//        if(!ok) {
//            return;
//        }
//        sigInfo.m_valueList.append(QString("%1").arg(v));
//        sigInfo.m_minPhyValue = DBCSignal->minimumPhysicalValue;
//        sigInfo.m_maxPhyValue = DBCSignal->maximumPhysicalValue;
//    } else {
//        return;
//    }
}

void GraphicPage::getTicks(const QString &chnName, const QString &sigName, QMap<double, QString> &ticks)
{
    Channel::ChannelType type = Channel::getTypeByStr(chnName.split("-").at(0));
    DataBaseManager &obj = AppSingleton<DataBaseManager>::instance();
    switch (type)
    {
        case Channel::ChannelType::CanChannel:
        {
            Vector::DBC::Network *network = obj.getDbcNetwork(chnName);
            if(!network) return;
            Vector::DBC::Signal *sig = network->findSignalByName(sigName);
            if(!sig) return;
            for(auto it = sig->valueDescriptions.constBegin();it!=sig->valueDescriptions.constEnd();++it)
            {
                ticks.insert(static_cast<double>(it.key()),it.value());
            }
            break;
        }
        case Channel::ChannelType::LinChannel:
        {

            break;
        }
        default:
        {
            Q_ASSERT(false);
            break;
        }
    }
}

void GraphicPage::addValueChangeAttr(const QList<QVariant> datas, const SignalInformation &sigInfo)
{
//    SignalValueChangeAttri sigValChangedAttri;
//    if (sigInfo.m_valueList.size() == 1) {
//        sigValChangedAttri.valuetype = ValueContinuous;
//    }
//    else {
//        sigValChangedAttri.valuetype = ValueDiscrete;
//    }
//    sigValChangedAttri.sigInfo = sigInfo;
//    sigValChangedAttri.xframe = fd;
//    m_signalValueChangeAttri.append(sigValChangedAttri);
}
void GraphicPage::addTicks(const QString &sigName, const QMap<double, QString> &ticks)
{
    if (m_axisRects.contains(sigName) && !ticks.isEmpty()) {
        QCPAxis *leftAxis = m_axisRects[sigName]->axis(QCPAxis::atLeft);
        QSharedPointer<QCPAxisTickerMix> mixTicker(new QCPAxisTickerMix);
        mixTicker->setTicks(ticks);
        leftAxis->setTicker(mixTicker);
        m_plot->replot();
    }
}

//void GraphicPage::changeSignalName(QTableWidgetItem *item)
//{
//    if (item->column() != 2) {
//        return;
//    }
////    if (m_signalAlias)//messageBOX
//    int row = item->row();
////    QString sigName = m_signalList->cellWidget(row, 0)->children().at(1)->objectName();
////    m_signalAlias[sigName] = item->text();
//}

QString GraphicPage::getRealSignalName(int row)
{
    QString chnName = m_signalList->item(row,2)->text();
    QString sigName = m_signalList->item(row,3)->text();
    return QString("%1:%2").arg(chnName).arg(sigName);
}

QString GraphicPage::getRealSignalName(QString &name)
{
    for (auto iter = m_signalAlias.constBegin(); iter != m_signalAlias.constEnd(); iter++) {
        if (iter.value() == name) {
            return iter.key();
        }
    }
    return name;
}

QCPAxisRect* GraphicPage::getMouseInRect(int x, int y)
{
    int startX, startY, width, height;
    for(auto elem:m_plot->axisRects()) {
        startX = elem->topLeft().x();
        startY = elem->topLeft().y();
        width = elem->width();
        height = elem->height();
        if(x > startX && x < startX + width && y > startY && y < startY + height) {
            return elem;
        }
    }
    return nullptr;
}

bool GraphicPage::isSignalExist(QStringList sigNameList, QString &sameName) {
    bool isExist = false;
    for (auto signal : sigNameList)
    {
        isExist |= m_graphs.contains(signal);
        if(isExist)
        {
            sameName=signal;
            return isExist;
        }
    }
    return isExist;
}

QString GraphicPage::setSigAncestor(Channel::ChannelType type, QString nodeName, QString frmName, QString sigName) {
    QString busType;
//    if (IS_BUS_CAN(bus)) {
//        busType = "CAN";
//    } else if (IS_BUS_LIN(bus)) {
//        busType = "LIN";
//    } else if (IS_BUS_FLEXRAY(bus)) {
//        busType = "FlexRay";
//    }
    return busType + "::" + nodeName + "::" + frmName + "::" + sigName;

}
