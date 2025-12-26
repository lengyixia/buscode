#include "graphicwidget.h"
#include <QDebug>
#include <QToolBar>
#include <QAction>
#include <QToolButton>
#include <QMenu>
#include <QTableWidget>
#include <QHeaderView>
#include <QMargins>

#include "qcustomplot.h"
#include "databasemanager.h"

#include "busdataframe.h"
#include "appmessagebox.h"
#include "signaldisplaydialog.h"
#include "projectobject.h"
#include <QDateTime>
#include "appsingleton.h"
#include "Debus_Someip.h"
#include "someipmanager.h"
#include "autosararxmllib.h"
#include "AutosarArxmlHandle.h"
#include "etharxmlserviceinfo.h"

//static const QString deleteSignalStr = QObject::tr("Delete Signal");
//static const QString changeValueStr = QObject::tr("Change Value");

//static const QString nCursorStr = QObject::tr("No Cursor");
//static const QString mCursorStr = QObject::tr("Measurement Cursor");
//static const QString dCursorStr = QObject::tr("Difference Cursor");
extern bool isChinese;

#define RESTORE_FILE_NAME Qt::UserRole + 1
#define RESTORE_CPPSTRUCT Qt::UserRole + 2

Q_DECLARE_METATYPE(std::shared_ptr<Cpp>)

static QColor getColor(int idx)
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
    return colorList.at(idx % colorList.size());
}

//<是否有描述，最小值，最大值，<信号值,名称>>
static std::tuple<bool,double,double,QMap<int,QString>> getSigLimitsAndDescriptions(const QString &chnName,const QString &sigName)
{
    ChannelType type = Channel::getTypeByStr(chnName);
    DataBaseManager &obj = AppSingleton<DataBaseManager>::instance();
    std::tuple<bool,double,double,QMap<int,QString>> ret = std::make_tuple(false,INFINITY,0,QMap<int,QString>());
    auto &[has,min,max,sigMap] = ret;
    bool isArxml=obj.isLoadArxml(Channel(type,chnName));
    if(isArxml)
    {
        if(type == CAN)
        {
            auto AutosarArxmlHandle=obj.getCanAutosarArxmlHandle(chnName);
            if(!AutosarArxmlHandle)
                return ret;
            auto canSignal=AutosarArxmlHandle->getCanSignalByName(sigName.toUtf8().data());
            if(!canSignal)
                return ret;
            has=true;
            min=canSignal->minimumPhyValue();
            max=canSignal->maximumPhyValue();
            auto valueDescriptions=canSignal->getSignalDescriptionValues();
            for(const auto &valueDescription:valueDescriptions)
            {
                sigMap.insert(valueDescription.first,valueDescription.second.data());
            }
        }
        else if(type==LIN)
        {
            auto AutosarArxmlHandle=obj.getLinAutosarArxmlHandle(chnName);
            if(!AutosarArxmlHandle)
                return ret;
            auto linSignal=AutosarArxmlHandle->getLinSignalByName(sigName.toUtf8().data());
            if(!linSignal)
                return ret;
            has=true;
            min=linSignal->minimumPhyValue();
            max=linSignal->maximumPhyValue();
            auto valueDescriptions=linSignal->getSignalDescriptionValues();
            for(const auto &valueDescription:valueDescriptions)
            {
                sigMap.insert(valueDescription.first,valueDescription.second.data());
            }
        }
        else if(type==FLEXRAY)
        {
            auto AutosarArxmlHandle=obj.getFlexrayAutosarArxmlHandle(chnName);
            if(!AutosarArxmlHandle)
                return ret;
            auto fxrSignal=AutosarArxmlHandle->getFlexraySignalByName(sigName.toUtf8().data());
            if(!fxrSignal)
                return ret;
            has=true;
            min=fxrSignal->minimumPhyValue();
            max=fxrSignal->maximumPhyValue();
            auto valueDescriptions=fxrSignal->getSignalDescriptionValues();
            for(const auto &valueDescription:valueDescriptions)
            {
                sigMap.insert(valueDescription.first,valueDescription.second.data());
            }
        }
        else
        {
            Q_ASSERT(false);
        }
    }
    else
    {
        if(type == CAN)
        {
            Vector::DBC::Network *network = obj.getDbcNetwork(chnName);
            if(!network) return ret;
            Vector::DBC::Signal *sig = network->findSignalByName(sigName);
            if(!sig) return ret;
            has = true;
            min = sig->minimumPhyValue();
            max = sig->maximumPhyValue();
            for(auto it = sig->valueDescriptions.constBegin();it!=sig->valueDescriptions.constEnd();++it)
            {
                sigMap.insert(it.key(),it.value());
            }
        }
        else if(type == LIN)
        {
            auto network = obj.getLdfNetwork(chnName);
            if(!network) return ret;
            auto sig = network->getSignalByName(sigName);
            if(!sig) return ret;
            has = true;
            min = sig->minimumPhyValue();
            max = sig->maximumPhyValue();
            for(const auto &description : sig->getValueDescriptionTextAll())
            {
                quint64 rawValue = 0;
                if(sig->getRawValueByDescription(rawValue,description))
                {
                    double pv = sig->rawToPhysicalValue(rawValue);
                    sigMap.insert(pv,description);
                }
            }
        }
        else if(type == FLEXRAY)
        {
            auto network = obj.getFibexNetwork(chnName);
            if(!network) return ret;
            auto sig = network->findSignalByName(sigName);
            if(!sig) return ret;
            has = true;
            min = sig->m_minimumPhysicalValue;
            max = sig->m_maximumPhysicalValue;
            for(auto it = sig->m_valueDescriptions.constBegin();it!=sig->m_valueDescriptions.constEnd();++it)
            {
                sigMap.insert(it.key(),it.value());
            }
        }
        else
        {
            Q_ASSERT(false);
        }
    }
    return ret;
}

//坐标值过长进行缩短
static QString shortenString(const QString &inputString, int maxLength)
{
    if (inputString.length() <= maxLength)
    {
        // 如果字符串长度不超过最大长度，则无需进行缩短
        return inputString;
    }
    else
    {
        int leftLength = (maxLength - 3) / 2;  // 计算左侧保留的字符数（去除...的长度）
        int rightLength = maxLength - 3 - leftLength;  // 计算右侧保留的字符数（去除...的长度）
        QString shortenedString = inputString.left(leftLength) + "..." + inputString.right(rightLength);
        return shortenedString;
    }
}

GraphicWidget::GraphicWidget(QWidget *parent)
    : QWidget(parent)
    , m_lastX(0)
    , m_multiaxisMode(true)
    , m_cursorType(NoCursor)
    , m_line1V(nullptr)
    , m_line2V(nullptr)
{
    qRegisterMetaType<ServiceId>("ServiceId");
    qRegisterMetaType<MethodId>("MethodId");
    //1.初始化toolBar
    const int size = qApp->style()->pixelMetric(QStyle::PM_SmallIconSize);
    QToolBar *toolBar = new QToolBar(this);
    toolBar->setToolButtonStyle(Qt::ToolButtonIconOnly);
    toolBar->setIconSize(QSize(size, size));

    //添加
    QAction *addAct = toolBar->addAction(QIcon(":/resource/images/monitorpage/addSignal.png"),tr("Add Signal"));
    connect(addAct,&QAction::triggered,this,&GraphicWidget::onAddActTriggered);

    //删除选中的信号
    QAction *delSignal = toolBar->addAction(QIcon(":/resource/images/monitorpage/deleteSignal.png"),tr("Delete selected Signals"));
    connect(delSignal,&QAction::triggered,this,&GraphicWidget::onDelSigTriggered);

    //删除
    QAction *delAct = toolBar->addAction(QIcon(":/resource/images/monitorpage/deleteAllSignal.png"),tr("Delete All Signals"));
    connect(delAct,&QAction::triggered,this,&GraphicWidget::onDelActTriggered);

    //暂停
    m_stopAct=toolBar->addAction(QIcon(":/resource/images/allused/stop.png"),tr("Pause"));
    m_stopAct->setCheckable(true);
        connect(m_stopAct,&QAction::triggered,[&]()
        {
            if(m_stopAct->isChecked())
            {
                m_stopAct->setIcon(QIcon(":/resource/images/allused/start.png"));
                m_stopAct->setToolTip(tr("Resume"));
            }
            else
            {
                m_stopAct->setIcon(QIcon(":/resource/images/allused/stop.png"));
                m_stopAct->setToolTip(tr("Pause"));
            }
        });
    QString stylesheelt("QToolButton::menu-indicator"
                        "{"
                        "width:0px;"
                        "}");
    //游标
    m_cursorBtn = new QToolButton(this);
    QMenu *cursorMenu = new QMenu(this);
    m_cursorBtn->setToolTip(tr("Set Cursor Mode"));
    m_cursorBtn->setPopupMode(QToolButton::InstantPopup);
    m_cursorBtn->setIcon(QIcon(":/resource/images/monitorpage/no_cursor.png"));
    m_cursorBtn->setMenu(cursorMenu);
    m_cursorBtn->setStyleSheet(stylesheelt);
    toolBar->addWidget(m_cursorBtn);

    cursorMenu->addAction(QIcon(":/resource/images/monitorpage/no_cursor.png"),tr("No Cursor"),this,SLOT(switchCursorType()));
    cursorMenu->addAction(QIcon(":/resource/images/monitorpage/measurement_cursor.png"),tr("Measurement Cursor"),this,SLOT(switchCursorType()));
    cursorMenu->addAction(QIcon(":/resource/images/monitorpage/difference_cursor.png"),tr("Difference Cursor"),this,SLOT(switchCursorType()));

    //轴线
    m_axisBtn = new QToolButton(this);
    QMenu *axisMenu = new QMenu(this);
    m_axisBtn->setToolTip(tr("Set Axis Line"));
    m_axisBtn->setPopupMode(QToolButton::InstantPopup);
    m_axisBtn->setIcon(QIcon(":/resource/images/monitorpage/seperate_axis_mode.png"));
    m_axisBtn->setMenu(axisMenu);
    m_axisBtn->setStyleSheet(stylesheelt);
    toolBar->addWidget(m_axisBtn);

    QAction *uniaxialAct = axisMenu->addAction(QIcon(":/resource/images/monitorpage/single_axis_mode.png"),tr("Single Axis Mode"));
    connect(uniaxialAct,&QAction::triggered,this,&GraphicWidget::onUniaxialActTriggered);
    QAction *multiaxisAct = axisMenu->addAction(QIcon(":/resource/images/monitorpage/seperate_axis_mode.png"),tr("Separate Axis Mode"));
    connect(multiaxisAct,&QAction::triggered,this,&GraphicWidget::onMultiaxisActActTriggered);

    //点模式
    m_dotBth = new QToolButton(this);
    QMenu *pointMenu = new QMenu(this);
    addDotStyleAction(pointMenu);
    m_dotBth->setToolTip(tr("Set Point Style"));
    m_dotBth->setPopupMode(QToolButton::InstantPopup);
    m_dotBth->setMenu(pointMenu);
    toolBar->addWidget(m_dotBth);
    setDotStyleButtonIcon();

    //线模式
    m_lineBtn = new QToolButton(this);
    QMenu *lineMenu = new QMenu(this);
    addLineStyleAction(lineMenu);
    m_lineBtn->setToolTip(tr("Set Line Style"));
    m_lineBtn->setPopupMode(QToolButton::InstantPopup);
    m_lineBtn->setMenu(lineMenu);
    toolBar->addWidget(m_lineBtn);
    setLineStyleButtonIcon();

    //查找信号
    QAction *findAction = toolBar->addAction(QIcon(":/resource/images/allused/find.png"),tr("Find Signal"));
    connect(findAction,&QAction::triggered,this,&GraphicWidget::onFindActTriggered);

    //2.初始化tablewidget
    m_tableWidget = new QTableWidget(this);
    m_tableWidget->setFrameShape(QFrame::NoFrame);
    m_tableWidget->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_tableWidget->setStyleSheet("selection-background-color:#0078D7");
    m_tableWidget->horizontalHeader()->setStretchLastSection(true);
    m_tableWidget->verticalHeader()->setVisible(false);

    m_tableWidget->setColumnCount(7);
    const QVector<QString> textVec = {tr("Show"),tr("Color"),tr("Channel"),tr("Signal"),tr("Y"),tr("Min"),tr("Max")};
    const QVector<int> widthVec = {52,50,72,56,31,39,40};
    for(int i =0;i<widthVec.size();++i)
    {
        m_tableWidget->setHorizontalHeaderItem(i,new QTableWidgetItem(textVec[i]));
        m_tableWidget->setColumnWidth(i,widthVec[i]);
    }
    connect(m_tableWidget,&QTableWidget::clicked,this,&GraphicWidget::onTableWidgetClicked);

    //3.初始化plot
    m_displayPlot = new QCustomPlot(this);
    m_displayPlot->setInteractions(QCP::iRangeDrag | QCP::iRangeZoom);
    connect(m_displayPlot,&QCustomPlot::mousePress,this,&GraphicWidget::onPlotMousePress);
    connect(m_displayPlot,&QCustomPlot::mouseRelease,this,&GraphicWidget::onPlotMouseRelease);
    connect(m_displayPlot,&QCustomPlot::mouseMove,this,&GraphicWidget::onPlotMouseMove);

    m_customPlot = new QCustomPlot(this);
    m_customPlot->setInteractions(QCP::iRangeDrag | QCP::iRangeZoom);
    connect(m_customPlot,&QCustomPlot::mousePress,this,&GraphicWidget::onPlotMousePress);
    connect(m_customPlot,&QCustomPlot::mouseRelease,this,&GraphicWidget::onPlotMouseRelease);
    connect(m_customPlot,&QCustomPlot::mouseMove,this,&GraphicWidget::onPlotMouseMove);
    connect(m_customPlot->axisRect(0)->axis(QCPAxis::atBottom), SIGNAL(rangeChanged(QCPRange)),this, SLOT(rangeChangedTrigger(QCPRange)));
    connect(m_customPlot, SIGNAL(mouseWheel(QWheelEvent*)), this, SLOT(mouseWheelTrigger(QWheelEvent*)));

    m_customPlot->plotLayout()->clear();
    m_marginGroup = new QCPMarginGroup(m_customPlot);

    m_tipText = new QCPItemText(m_customPlot);
    m_tipText->setVisible(false);
    m_tipText->setLayer("overlay"); // 可能需要确保在正确的图层上显示
    m_tipText->setPositionAlignment(Qt::AlignLeft | Qt::AlignBottom);
    m_tipText->setPositionAlignment(Qt::AlignLeft | Qt::AlignBottom);
    m_tipText->setPadding(QMargins(8, 2, 2, 2));
    m_tipText->setBrush(Qt::white);
    m_tipText->setPen(QPen(Qt::black));
    m_tipText->setFont(QFont("Arial", 10));
    m_tipText->setVisible(false); // 初始设置不可见

    //4.初始化scrollArea
    m_scrollArea = new QScrollArea(this);
    m_scrollArea->setFrameShape(QFrame::NoFrame);
    m_scrollArea->setWidgetResizable(true);
    m_scrollArea->setWidget(m_customPlot);

    //5.初始化stackedWidget
    m_stackedWidget = new QStackedWidget(this);
    m_stackedWidget->addWidget(m_displayPlot);
    m_stackedWidget->addWidget(m_scrollArea);

    //6.初始化label
    m_lbAxisInfo = new QLabel(this);
    QString blank = "  ";
    QString begin = blank + "Begin: " + " ms" + "\n";
    QString end = blank + "End: " + " ms" + "\n";
    m_divDouble = 0.2;
    QString div = blank + "Div: " + QString::number(m_divDouble, 'f') + " ms";
    m_lbAxisInfo->setText(begin + end + div);
    m_preTime = new QLabel(this);
    m_preTime->setStyleSheet("background-color: white;");
    m_backTime = new QLabel(this);
    m_backTime->setAlignment(Qt::AlignRight | Qt::AlignVCenter);
    m_backTime->setStyleSheet("background-color: white;");

    //布局
    // 创建水平布局管理器，用于 m_lbAxisInfo 和 m_tableWidget 上下布局
    QVBoxLayout *hLayout = new QVBoxLayout;
    hLayout->setSpacing(0);
    hLayout->setMargin(0);
    hLayout->addWidget(m_tableWidget);
    hLayout->addWidget(m_lbAxisInfo);

    // 创建一个 QWidget，并将垂直布局管理器设置为其布局
    QWidget *vLayoutWidget = new QWidget;
    vLayoutWidget->setLayout(hLayout);

    // 创建水平布局管理器，用于放置两个QLabel
    QHBoxLayout *hLayoutLabels = new QHBoxLayout;
    hLayoutLabels->setSpacing(0);
    hLayoutLabels->setMargin(0);
    hLayoutLabels->addWidget(m_preTime);
    hLayoutLabels->addWidget(m_backTime);

    // 创建一个QWidget，并将水平布局管理器设置为其布局
    QWidget *labelsWidget = new QWidget;
    labelsWidget->setLayout(hLayoutLabels);

    // 创建垂直布局管理器，用于放置labelsWidget和m_stackedWidget
    QVBoxLayout *rvLayout = new QVBoxLayout;
    rvLayout->setSpacing(0);
    rvLayout->setMargin(0);
    rvLayout->addWidget(m_stackedWidget);
    rvLayout->addWidget(labelsWidget);

    // 创建一个QWidget，并将垂直布局管理器设置为其布局
    QWidget *rightWidget = new QWidget;
    rightWidget->setLayout(rvLayout);

    // 创建左右布局的 QSplitter，放入 m_stackedWidget 和 前面创建的水平布局
    QSplitter *hSplitter = new QSplitter;
    hSplitter->addWidget(vLayoutWidget);

    // 创建右边的布局
    QWidget *rightLayoutWidget = new QWidget;
    QHBoxLayout *rightLayout = new QHBoxLayout(rightLayoutWidget);
    rightLayout->addWidget(rightWidget);
    rightLayout->addSpacing(10); // 添加右边的边距，这里假设为 10 像素

    hSplitter->addWidget(rightLayoutWidget); // 将右边的布局添加到左右布局的 QSplitter

    const int tableWidth = 340;
    hSplitter->setSizes(QList<int>() << tableWidth << width() - tableWidth);
    hSplitter->setStretchFactor(0, 0);
    hSplitter->setStretchFactor(1, 1);

    // 创建垂直布局管理器，用于放置 toolBar 和 hSplitter
    QVBoxLayout *vLayout = new QVBoxLayout(this);
    vLayout->setMargin(0);
    vLayout->setSpacing(0);
    vLayout->addWidget(toolBar);
    vLayout->addWidget(hSplitter); // 将之前创建的水平布局设置的 QWidget 添加到垂直布局中

    //初始化tablewidget的右击菜单
    m_menu = new QMenu(this);
    m_menu->addAction(tr("Delete Signal"));
    //m_menu->addAction(tr("Change Value"));
    m_tableWidget->setContextMenuPolicy(Qt::CustomContextMenu);
    connect(m_tableWidget,&QTreeWidget::customContextMenuRequested,this,&GraphicWidget::onTableWidgetCustomContextMenu);

    //连接接收数据的信号
    connect(pMsgReciever,&PeriodicMsgReceiver::readyRead,this,&GraphicWidget::onDataFrameReadyRead);
    //连接接收someip数据的信号
    auto someipManager=SomeIpManager::Instance();
    connect(someipManager, &SomeIpManager::sigRecvFieldValue, this, [this](ServiceId serviceId,MethodId method,const QString& fieldName,const QByteArray& bytes,int status){
        onSomeipFrameReadyRead(serviceId, method, fieldName, status);
    });
    connect(someipManager, &SomeIpManager::sigUpDateFieldData, this, [this](ServiceId serviceId,MethodId method,const QString& fieldName,int status){
        onSomeipFrameReadyRead(serviceId, method, fieldName, status);
    });
}

QList<QPair<QString, QString> > GraphicWidget::getChannelAndSignals()
{
    QList<QPair<QString,QString>> list;
    for(int i =0;i<m_tableWidget->rowCount();++i)
    {
        const QString chnName = m_tableWidget->item(i,2)->text();
        const QString sigName = m_tableWidget->item(i,3)->text();
        const QString fileName=m_tableWidget->item(i,3)->data(RESTORE_FILE_NAME).toString();
        if(!fileName.isEmpty())
            list.append(qMakePair(chnName,sigName+":"+fileName));
        else
            list.append(qMakePair(chnName,sigName));
    }
    return list;
}

bool GraphicWidget::addSignal(const QString &chnName, const SigInfo &sigInfo)
{
    QString mapKey{chnName == "Eth"? (chnName + ":"+sigInfo.m_serviceName+"-" + sigInfo.m_sigName): (chnName + ":"+sigInfo.m_fileName+"-" + sigInfo.m_sigName)};
    if(m_axisRectMap.contains(mapKey)) return false;
    const int row = m_tableWidget->rowCount();
    QColor color = getColor(row);

    //获取最大最小值，以及描述信息
    if(!sigInfo.m_isField)
    {
        auto [has,min,max,sigMap] = getSigLimitsAndDescriptions(chnName,sigInfo.m_sigName);
        QString minStr = "/";
        QString maxStr = "/";
        if(has)
        {
            minStr = QString("[%1]%2").arg(QString::number(min),sigMap[min]);
            maxStr = QString("[%1]%2").arg(QString::number(max),sigMap[max]);
        }
        addTableRow(row,color,chnName,sigInfo.m_fileName+"-"+sigInfo.m_sigName,minStr,maxStr);
        addAxisRect(row,color,chnName,sigInfo.m_fileName+"-"+sigInfo.m_sigName,sigMap);
    }
    else
    {
        QString instanceName=sigInfo.m_sigName.split('.').at(0);
        if(!SomeIpManager::Instance()->isInstanceExisting(sigInfo.m_fileName,instanceName))
        {
            QMessageBox::warning(this,tr("Warning"),tr("The instance that this property is part of hasn't been set up yet. Please set it up first."));
            return true;
        }
        std::tuple<bool, long long, unsigned long long, QMap<int, QString>> description;
        bool flag=getSomeipPropertyDescription(sigInfo.m_cpp,description);
        if(!flag)
            return false;
        bool isTextable=std::get<0>(description);
        long long lowerLimit=std::get<1>(description);
        unsigned long long upperLimit=std::get<2>(description);
        QMap<int,QString> textTable=std::get<3>(description);
        QString minStr,maxStr;
        if(isTextable)
        {
            minStr=QString("[%1]%2").arg(QString::number(lowerLimit),textTable[lowerLimit]);
            maxStr=QString("[%1]%2").arg(QString::number(upperLimit),textTable[upperLimit]);
        }
        else
        {
            minStr=QString::number(lowerLimit);
            maxStr=QString::number(upperLimit);
        }
        addTableRow(row,color,chnName,sigInfo.m_serviceName + "-" + sigInfo.m_sigName,minStr,maxStr,sigInfo.m_fileName,sigInfo.m_cpp);
        addAxisRect(row,color,chnName,sigInfo.m_serviceName + "-" + sigInfo.m_sigName,textTable);
    }
    m_stackedWidget->setCurrentIndex(1);
    updateCursor();
    return true;
}

void GraphicWidget::showTextFile(QMouseEvent *event)
{
    qint64 timeStart = AppSingleton<ProjectObject>::instance().getTimeStart() / 1000;
    double coordX, coordY;
    for(auto rect : m_customPlot->axisRects()){
        if(rect != nullptr) {
            if(rect->graphs().isEmpty()){
                return;
            }
            if(m_tracer.contains(rect->graphs().at(0))) {
                QCPItemTracer *tracer = m_tracer.value(rect->graphs().at(0));
                QCPItemText *text = m_coordTexts.value(rect->graphs().at(0));
                QFont font("Arial", 10);
                text->setFont(font);
                tracer->setGraphKey(rect->axis(QCPAxis::atBottom)->pixelToCoord(event->x()));
                tracer->updatePosition();
                coordX = tracer->position->key();
                coordY = tracer->position->value();
                if(fabs(event->x() - tracer->position->pixelPosition().x()) < 8) {
                    text->position->setPixelPosition(tracer->position->pixelPosition() + QPointF(50 , 22));
                    tracer->setVisible(true);
                    text->setVisible(true);
                    QDateTime currentDateTime = QDateTime::fromMSecsSinceEpoch(timeStart + coordX);
//                    QString date = currentDateTime.toString("yyyy-MM-dd");
                    QString time = currentDateTime.toString("hh:mm:ss.zzz");
                    text->setText(QString("y:%1\n%2").arg(QString::number(coordY)).arg(time));
                } else {
                    tracer->setVisible(false);
                    text->setVisible(false);
                }
            }
        }
    }
}

void GraphicWidget::removeSignal(int row)
{
    bool visable = static_cast<QCheckBox*>(m_tableWidget->cellWidget(row,0))->isChecked();
    const QString chnName = m_tableWidget->item(row,2)->text();
    const QString sigName = m_tableWidget->item(row,3)->text();
    const QString rName = chnName + ":" + sigName;
    auto axisRect = m_axisRectMap[rName];
    m_axisRectMap.remove(rName);
    m_valueToItemMap.remove(sigName);
    //删除table行
    m_tableWidget->removeRow(row);

    //删除图像和坐标
    m_tracer.remove(m_graphMap[rName]);
    m_coordTexts.remove(m_graphMap[rName]);
    m_customPlot->removeGraph(m_graphMap[rName]);
    m_graphMap.remove(rName);
    if(visable)
    {
        auto plotLayout = m_customPlot->plotLayout();
        plotLayout->remove(axisRect);
        plotLayout->simplify();
    }
    else
    {
        delete axisRect;
    }

    if(m_multiaxisMode) resetAxisRectToMultiaxis();
    else resetAxisRectToUniaxial();
}

void GraphicWidget::addCoordinatePoint(const QString realName, const SigValueInfo &sigInfo, double timeStamp)
{
    QCPGraph *graph = m_graphMap.value(realName);
    if(!graph) return;

    m_valueMap[realName] = sigInfo.phyValue;
    displayLatestData(timeStamp);
    graph->addData(timeStamp,sigInfo.phyValue);
}

void GraphicWidget::addTableRow(int row,const QColor &color,const QString &chnName,const QString sigName,const QString &minStr,const QString &maxStr,const QString &fileName,std::shared_ptr<Cpp> cppStruct)
{
    //enable
    QCheckBox *chkBox = new QCheckBox;
    chkBox->setCheckState(Qt::Checked);
    QWidget *chkBoxWidget = new QWidget;
    QHBoxLayout *hLayout = new QHBoxLayout(chkBoxWidget);
    hLayout->addWidget(chkBox);
    hLayout->setAlignment(Qt::AlignCenter);
    hLayout->setContentsMargins(0,0,0,0);

    //color
    QTableWidgetItem *colorItem = new QTableWidgetItem;
    QImage image(15, 15, QImage::Format_RGB32);
    image.fill(color);
    colorItem->setFlags(colorItem->flags() & (~Qt::ItemIsEditable));
    colorItem->setIcon(QIcon(QPixmap::fromImage(image)));

    //chn
    QTableWidgetItem *chnItem = new QTableWidgetItem;
    chnItem->setText(chnName);
    chnItem->setFlags(chnItem->flags() & (~Qt::ItemIsEditable));

    //signame
    QTableWidgetItem *sigItem = new QTableWidgetItem;
    sigItem->setText(sigName);
    sigItem->setFlags(chnItem->flags() & (~Qt::ItemIsEditable));
    if(!fileName.isEmpty())
        sigItem->setData(RESTORE_FILE_NAME,fileName);

    //Y
    QTableWidgetItem *yItem = new QTableWidgetItem;
    yItem->setText("/");
    yItem->setFlags(chnItem->flags() & (~Qt::ItemIsEditable));
    if (cppStruct)
        yItem->setData(RESTORE_CPPSTRUCT, QVariant::fromValue(cppStruct));

    //Min
    QTableWidgetItem *minItem = new QTableWidgetItem;
    minItem->setText(minStr);
    minItem->setFlags(chnItem->flags() & (~Qt::ItemIsEditable));

    //Max
    QTableWidgetItem *maxItem = new QTableWidgetItem;
    maxItem->setText(maxStr);
    maxItem->setFlags(chnItem->flags() & (~Qt::ItemIsEditable));

    m_tableWidget->insertRow(row);
    m_tableWidget->setCellWidget(row,0,chkBox);
    m_tableWidget->setItem(row,1,colorItem);
    m_tableWidget->setItem(row,2,chnItem);
    m_tableWidget->setItem(row,3,sigItem);
    m_tableWidget->setItem(row,4,yItem);
    m_tableWidget->setItem(row,5,minItem);
    m_tableWidget->setItem(row,6,maxItem);

    connect(chkBox, &QCheckBox::clicked,[this](){
        if(m_multiaxisMode) resetAxisRectToMultiaxis();
        else resetAxisRectToUniaxial();
    });
}

void GraphicWidget::addAxisRect(int row,const QColor &color,const QString &chnName,const QString sigName,const QMap<int,QString> &sigMap)
{
    const QString rName = chnName + ":" + sigName;
    QCPAxisRect *axisRect = new QCPAxisRect(m_customPlot);
    axisRect->axis(QCPAxis::atLeft)->setBasePen(color);
    axisRect->axis(QCPAxis::atLeft)->setTickPen(color);
    axisRect->axis(QCPAxis::atLeft)->setTickLabelColor(color);
    axisRect->setMinimumMargins(QMargins(6,6,6,6));
    axisRect->setMinimumSize(150, 150);

    //创建图像
    QCPGraph *graph = m_customPlot->addGraph(axisRect->axis(QCPAxis::atBottom), axisRect->axis(QCPAxis::atLeft));
    m_graphMap.insert(rName,graph);
    graph->setPen(color);
    graph->setScatterStyle(QCPScatterStyle(m_dotStyle, color, 5));
    graph->setLineStyle(m_lineStyle);

    //添加到tracer中
    QCPItemTracer *tracer = new QCPItemTracer(m_customPlot);
    tracer->setVisible(false);
    tracer->setSelectable(true);
    tracer->setSelectedPen(QPen(Qt::black));
    tracer->setStyle(QCPItemTracer::tsPlus);
    tracer->setClipToAxisRect(true);
    tracer->setClipAxisRect(axisRect);
    tracer->setInterpolating(false);
    tracer->setGraph(graph);
    m_tracer.insert(graph, tracer);
    QCPItemText *text = new QCPItemText(m_customPlot);
    text->position->setType(QCPItemPosition::ptAxisRectRatio);
    text->setPen(QPen(Qt::black));
    text->position->setParentAnchor(tracer->position);
    text->position->setType(QCPItemPosition::ptAbsolute);
    text->setVisible(false);
    text->setClipToAxisRect(true);
    text->setClipAxisRect(axisRect);
    m_coordTexts.insert(graph, text);

    //设置x轴，曲线名称
    QCPAxis *topAxis = axisRect->axis(QCPAxis::atTop);
    topAxis->setLabel(rName);
    topAxis->setVisible(true);      //显示顶轴，才可以显示标签
    topAxis->setTickLabels(false);  //但是不显示刻度
    topAxis->setTicks(false);
    topAxis->setBasePen(Qt::NoPen);
    topAxis->setLabelColor(color);

    //设置y轴内容,格式:[数值]描述
    QMap<double, QString> ticks;
    int min = INT_MAX;
    int max = 0;
    for(auto it = sigMap.cbegin();it!=sigMap.cend();++it)
    {
        const int sigValue = it.key();
        min = qMin(min,sigValue);
        max = qMax(max,sigValue);
        const QString sigText = QString("%1[%2]").arg(it.value(),QString::number(sigValue));
        ticks.insert(static_cast<double>(sigValue),shortenString(sigText,20));
    }
    QCPAxis *leftAxis = axisRect->axis(QCPAxis::atLeft);
    QSharedPointer<QCPAxisTickerMix> mixTicker(new QCPAxisTickerMix);
    mixTicker->setTicks(ticks);
    leftAxis->setTicker(mixTicker);
    leftAxis->setRange(-1,max+3);   //多一点范围，防止顶到边界

    //x轴同步缩放
    connect(axisRect->axis(QCPAxis::atBottom),QOverload<const QCPRange&>::of(&QCPAxis::rangeChanged),this,&GraphicWidget::xAxisSync);
    //以文本最长的坐标系对其
    axisRect->setMarginGroup(QCP::msLeft | QCP::MarginSide::msRight, m_marginGroup);
    m_axisRectMap.insert(rName,axisRect);

    //添加至plot
    QCPLayoutGrid *plotLayout = m_customPlot->plotLayout();
    if(!m_multiaxisMode)
    {
        clearPlot();
        row = 0;
    }
    plotLayout->addElement(row,0,axisRect);
    updatePlot();
}

void GraphicWidget::clearPlot()
{
    QCPLayoutGrid *plotLayout = m_customPlot->plotLayout();
    auto elements = plotLayout->elements(false);
    for(const auto element : elements)
    {
        /// @date: 2024.06.21 change by jyq
        /// @brief:有时会闪退
        if(element)
        {
            plotLayout->take(element);
            element->setVisible(false);
        }
    }
    plotLayout->clear();
}

void GraphicWidget::updatePlot()
{
    //只显示最后一个图像的x轴
    auto axisRects = m_customPlot->axisRects();
    for(int i =0;i<axisRects.size();++i)
    {
        bool visible = (i+1==axisRects.size());
        axisRects[i]->axis(QCPAxis::atBottom)->setTickLabels(visible);
    }

    //自动调整大小
    m_scrollArea->widget()->setMinimumSize(m_customPlot->plotLayout()->minimumOuterSizeHint());
    m_customPlot->replot();
}

void GraphicWidget::resetAxisRectToMultiaxis()
{
    QCPLayoutGrid *plotLayout = m_customPlot->plotLayout();
    clearPlot();
    bool flag = false;
    int row = 0;
    for(int i = 0;i<m_tableWidget->rowCount();++i)
    {
        bool visable = static_cast<QCheckBox*>(m_tableWidget->cellWidget(i,0))->isChecked();
        const QString chnName = m_tableWidget->item(i,2)->text();
        const QString sigName = m_tableWidget->item(i,3)->text();
        if(visable)
        {
            const QString rName = chnName + ":" + sigName;
            auto axisRect = m_axisRectMap[rName];
            plotLayout->addElement(row++,0,axisRect);
            axisRect->setVisible(true);
            flag = true;
        }
    }
    updatePlot();
    m_stackedWidget->setCurrentIndex(flag ? 1 : 0);
    updateCursor();
}

void GraphicWidget::resetAxisRectToUniaxial()
{
    QCPLayoutGrid *plotLayout = m_customPlot->plotLayout();
    clearPlot();
    bool flag = false;
    for(int i = 0;i<m_tableWidget->rowCount();++i)
    {
        bool visable = static_cast<QCheckBox*>(m_tableWidget->cellWidget(i,0))->isChecked();
        if(visable)
        {
            const QString chnName = m_tableWidget->item(i,2)->text();
            const QString sigName = m_tableWidget->item(i,3)->text();
            const QString rName = chnName + ":" + sigName;
            auto axisRect = m_axisRectMap[rName];
            plotLayout->addElement(0,0,axisRect);
            axisRect->setVisible(true);
            updatePlot();
            flag = true;
            break;
        }
    }
    m_stackedWidget->setCurrentIndex(flag ? 1 : 0);
    updateCursor();
}

void GraphicWidget::displayLatestData(qint64 currentX)
{
    if(m_stopAct->isChecked()) return;

    if(m_lastX > currentX)
    {
        m_lastX = currentX;
        for(auto it = m_graphMap.cbegin();it!=m_graphMap.cend();++it)
        {
            it.value()->data().data()->clear();
        }
    }
    else if(currentX - m_lastX >= 100)  //100毫秒刷新一次
    {
        m_lastX = currentX;

        for(auto it = m_axisRectMap.cbegin();it!=m_axisRectMap.cend();++it)
        {
            QCPAxis *axis = it.value()->axis(QCPAxis::atBottom, 0);
            double range = axis->range().size();
            axis->setRange(currentX, range, Qt::AlignRight);
        }
        m_customPlot->replot(QCustomPlot::rpQueuedReplot);

        //(rangeChangedTrigger 无法触发...)  刷新左下角坐标轴
        if(m_cursorType == CursorType::NoCursor) {
            setNoCursorText();
        }

        //更新table的当前值
        for(int i = 0;i<m_tableWidget->rowCount();++i)
        {
            const QString chnName = m_tableWidget->item(i,2)->text();
            const QString sigName = m_tableWidget->item(i,3)->text();
            const QString rName = chnName + ":" + sigName;

            if(m_valueMap.contains(rName))
            {
                const QString curY = QString::number(m_valueMap[rName]);
                const QString lastY = m_tableWidget->item(i,4)->text();
                if(curY != lastY)
                {
                    m_tableWidget->item(i,4)->setText(curY);
                }
            }
        }
        m_valueMap.clear();
    }
}

void GraphicWidget::createCursorItem(QCPItemStraightLine* &line,QCustomPlot *plot,const QColor &color)
{
    line = new QCPItemStraightLine(plot);
    line->setPen(QPen(color,1));
    line->setSelectedPen(QPen(Qt::black,1));
    line->setSelectable(true);
    line->setClipToAxisRect(false);
}

void GraphicWidget::removeCursorItem(QCPItemStraightLine* &line)
{
    QCustomPlot *plot = static_cast<QCustomPlot*>(line->parent());
    plot->removeItem(line);
    line = nullptr;
    plot->replot();
}

void GraphicWidget::setCursorCoords(QCPItemStraightLine *line, double value)
{
    line->point1->setCoords(value,1);
    line->point2->setCoords(value,0);
    line->point1->setType(QCPItemPosition::ptPlotCoords);
    line->point2->setType(QCPItemPosition::ptPlotCoords);
    line->setLayer("overlay");
}

void GraphicWidget::updateCursor()
{
    QCustomPlot *plot = m_stackedWidget->currentIndex() == 0 ? m_displayPlot : m_customPlot;

    if(m_cursorType == NoCursor)
    {
        if(m_line1V) removeCursorItem(m_line1V);
        if(m_line2V) removeCursorItem(m_line2V);
        setNoCursorText();
    }
    else if(m_cursorType == MeasurementCursor)
    {
        if(m_line1V && m_line1V->parent() != plot) removeCursorItem(m_line1V);
        if(m_line2V) removeCursorItem(m_line2V);

        if(!m_line1V) createCursorItem(m_line1V,plot,Qt::red);
        const QCPRange range = plot->axisRect(0)->axis(QCPAxis::atBottom)->range();
        double value = range.lower + (range.upper - range.lower) / 2;
        setCursorCoords(m_line1V,value);
        //增加左下角的数值记录
        m_lbAxisInfo->setText(tr("  Time:\n  t:") + QString::number(m_line1V->point1->key(), 'f', 3) + "ms");
    }
    else if(m_cursorType == DifferenceCursor)
    {
        if(m_line1V && m_line1V->parent() != plot) removeCursorItem(m_line1V);
        if(m_line2V && m_line2V->parent() != plot) removeCursorItem(m_line2V);

        if(!m_line1V) createCursorItem(m_line1V,plot,Qt::red);
        if(!m_line2V) createCursorItem(m_line2V,plot,Qt::blue);
        const QCPRange range = plot->axisRect(0)->axis(QCPAxis::atBottom)->range();
        double value = 0;
        value = range.lower + (range.upper - range.lower) / 3;
        setCursorCoords(m_line1V,value);
        value = range.lower + (range.upper - range.lower) * 2 / 3;
        setCursorCoords(m_line2V,value);

        //增加左下角的数值记录
        setDiffCursorText();
    }
    plot->replot();
}

void GraphicWidget::addLineStyleAction(QMenu *menu)
{
    menu->addAction(QIcon(":/resource/images/monitorpage/none.png"), "None", this, SLOT(lineStyleChanged()));
    menu->addAction(QIcon(":/resource/images/monitorpage/line.png"), "Line", this, SLOT(lineStyleChanged()));
    menu->addAction(QIcon(":/resource/images/monitorpage/stepLeft.png"), "StepLeft", this, SLOT(lineStyleChanged()));
    menu->addAction(QIcon(":/resource/images/monitorpage/stepRight.png"), "StepRight", this, SLOT(lineStyleChanged()));
    menu->addAction(QIcon(":/resource/images/monitorpage/stepCenter.png"), "StepCenter",this,  SLOT(lineStyleChanged()));
    menu->addAction(QIcon(":/resource/images/monitorpage/impulse.png"), "Impulse", this, SLOT(lineStyleChanged()));
}

void GraphicWidget::addDotStyleAction(QMenu *menu)
{
    menu->addAction(QIcon(":/resource/images/allused/cross.png"), "Cross", this, SLOT(dotStyleChanged()));
    menu->addAction(QIcon(":/resource/images/monitorpage/plus_svg.svg"), "Plus", this, SLOT(dotStyleChanged()));
    menu->addAction(QIcon(":/resource/images/simulationpage/disableAll.png"), "Circle", this, SLOT(dotStyleChanged()));
    menu->addAction(QIcon(":/resource/images/monitorpage/disc.png"), "Disc", this, SLOT(dotStyleChanged()));
    menu->addAction(QIcon(":/resource/images/monitorpage/square.png"), "Square", this, SLOT(dotStyleChanged()));
    menu->addAction(QIcon(":/resource/images/monitorpage/diamond.png"), "Diamond", this, SLOT(dotStyleChanged()));
    menu->addAction(QIcon(":/resource/images/monitorpage/triangle.png"), "Triangle", this, SLOT(dotStyleChanged()));
    menu->addAction(QIcon(":/resource/images/monitorpage/hengxian.svg"), "Custom", this, SLOT(dotStyleChanged()));
}

void GraphicWidget::setLineStyleButtonIcon()
{
    switch (m_lineStyle) {
    case QCPGraph::lsNone:
        m_lineBtn->setIcon(QIcon(":/resource/images/monitorpage/none.png"));
        break;
    case QCPGraph::lsLine:
        m_lineBtn->setIcon(QIcon(":/resource/images/monitorpage/line.png"));
        break;
    case QCPGraph::lsStepLeft:
        m_lineBtn->setIcon(QIcon(":/resource/images/monitorpage/stepLeft.png"));
        break;
    case QCPGraph::lsStepRight:
        m_lineBtn->setIcon(QIcon(":/resource/images/monitorpage/stepRight.png"));
        break;
    case QCPGraph::lsStepCenter:
        m_lineBtn->setIcon(QIcon(":/resource/images/monitorpage/stepCenter.png"));
        break;
    case QCPGraph::lsImpulse:
        m_lineBtn->setIcon(QIcon(":/resource/images/monitorpage/impulse.png"));
        break;
    }
}

void GraphicWidget::setDotStyleButtonIcon()
{
    switch (m_dotStyle) {
    case QCPScatterStyle::ssCross:
        m_dotBth->setIcon(QIcon(":/resource/images/allused/cross.png"));
        break;
    case QCPScatterStyle::ssPlus:
        m_dotBth->setIcon(QIcon(":/resource/images/monitorpage/plus_svg.svg"));
        break;
    case QCPScatterStyle::ssCircle:
        m_dotBth->setIcon(QIcon(":/resource/images/simulationpage/disableAll.png"));
        break;
    case QCPScatterStyle::ssDisc:
        m_dotBth->setIcon(QIcon(":/resource/images/monitorpage/disc.png"));
        break;
    case QCPScatterStyle::ssSquare:
        m_dotBth->setIcon(QIcon(":/resource/images/monitorpage/square.png"));
        break;
    case QCPScatterStyle::ssDiamond:
        m_dotBth->setIcon(QIcon(":/resource/images/monitorpage/diamond.png"));
        break;
    case QCPScatterStyle::ssTriangle:
        m_dotBth->setIcon(QIcon(":/resource/images/monitorpage/triangle.png"));
        break;
    case QCPScatterStyle::ssCustom:
        m_dotBth->setIcon(QIcon(":/resource/images/monitorpage/hengxian.svg"));
        break;
    default:
        break;
    }
}

void GraphicWidget::onAddActTriggered()
{
    auto sigInfoList = AppSingleton<SignalDisplayDialog>::instance().getBaseFrameSignalInfo();

    bool flag = true;
    for(const auto &[vName,sigInfo] : std::as_const(sigInfoList))
    {
        flag = addSignal(vName,sigInfo) && flag;
    }

    if(!flag)
    {
        AppMessageBox::information(this,tr("Tip"),tr("There are added signals that have been ignored."));
    }
}

void GraphicWidget::onDelActTriggered()
{
    const int rowCount = m_tableWidget->rowCount();
    if(rowCount == 0) return;

    ButtonNames btnNames;
    btnNames<<qMakePair(QString("Yes"),ButtonValue::Yes)<<qMakePair(QString("Cancel"),ButtonValue::Cacel);

    auto ret = AppMessageBox::information(this,tr("Please confirm deletion"),tr("This operation will delete all selected signals. Please operate with caution."),btnNames);
    if(ret != ButtonValue::Yes) return;

    for(int i =rowCount-1;i>=0;--i)
    {
        removeSignal(i);
    }
}

void GraphicWidget::onDelSigTriggered()
{
    const int rowCount = m_tableWidget->rowCount();
    if(rowCount == 0) return;

    int selectedRow;
    if (!m_tableWidget->selectedRanges().isEmpty()){
        QTableWidgetSelectionRange range = m_tableWidget->selectedRanges().at(0);
        selectedRow = range.topRow();
    }else{
        return;
    }

    ButtonNames btnNames;
    btnNames<<qMakePair(QString("Yes"),ButtonValue::Yes)<<qMakePair(QString("Cancel"),ButtonValue::Cacel);

    auto ret = AppMessageBox::information(this,tr("Please confirm deletion"),tr("This operation will delete the selected signal. Please operate with caution."),btnNames);
    if(ret != ButtonValue::Yes) return;

    removeSignal(selectedRow);
}

void GraphicWidget::onFindActTriggered()
{
    auto sigInfoList = AppSingleton<SignalDisplayDialog>::instance().getBaseSignalInfo();
    if(sigInfoList.isEmpty()) return;
    const auto &[vName,sigInfo] = sigInfoList.last();
    const QString rName{vName == "Eth"? (QString("%1:%2-%3").arg(vName).arg(sigInfo.m_fileName).arg(sigInfo.m_sigName)): (QString("%1:%2-%3").arg(vName).arg(sigInfo.m_serviceName).arg(sigInfo.m_sigName))};

    for(int i =0;i<m_tableWidget->rowCount();++i)
    {
        const QString chnName = m_tableWidget->item(i,2)->text();
        const QString sigName = m_tableWidget->item(i,3)->text();
        if(chnName + ":" + sigName == rName)
        {
            QModelIndex modelIdx = m_tableWidget->model()->index(i,0);
            m_tableWidget->scrollTo(modelIdx);
            m_tableWidget->selectRow(i);
            return;
        }
    }

    AppMessageBox::information(this,tr("Find failed"),QString(tr("There is no signal for %1")).arg(rName));
}

void GraphicWidget::onUniaxialActTriggered()
{
    if(m_multiaxisMode == false) return;
    m_multiaxisMode = false;

    m_axisBtn->setIcon(QIcon(":/resource/images/monitorpage/single_axis_mode.png"));
    resetAxisRectToUniaxial();
}

void GraphicWidget::onMultiaxisActActTriggered()
{
    if(m_multiaxisMode == true) return;
    m_multiaxisMode = true;

    m_axisBtn->setIcon(QIcon(":/resource/images/monitorpage/seperate_axis_mode.png"));
    resetAxisRectToMultiaxis();
}

void GraphicWidget::onSingalaxisActActTriggered()
{

}

void GraphicWidget::xAxisSync(const QCPRange &range)
{
    for(auto rect : m_customPlot->axisRects())
    {
        rect->axis(QCPAxis::atBottom)->setRange(range);
    }
}

void GraphicWidget::switchCursorType()
{
    QAction *action = static_cast<QAction*>(sender());
    const QString text = action->text();
    if(text == tr("No Cursor"))
    {
        m_cursorBtn->setIcon(QIcon(":/resource/images/monitorpage/no_cursor.png"));
        m_cursorType = NoCursor;
    }
    else if(text == tr("Measurement Cursor"))
    {
        m_cursorBtn->setIcon(QIcon(":/resource/images/monitorpage/measurement_cursor.png"));
        m_cursorType = MeasurementCursor;
    }
    else if(text == tr("Difference Cursor"))
    {
        m_cursorBtn->setIcon(QIcon(":/resource/images/monitorpage/difference_cursor.png"));
        m_cursorType = DifferenceCursor;
    }
    updateCursor();
}

void GraphicWidget::onPlotMousePress(QMouseEvent *event)
{
    qint64 timeStart = AppSingleton<ProjectObject>::instance().getTimeStart() / 1000;
    if(event->button() != Qt::LeftButton) return;
    QCustomPlot *plot = m_stackedWidget->currentIndex() == 0 ? m_displayPlot : m_customPlot;
    double range = plot->axisRect(0)->axis(QCPAxis::atBottom)->range().size();
    double ratio = range / 40;
    double xVal = plot->axisRect(0)->axis(QCPAxis::atBottom)->pixelToCoord(event->x());

    //拖动图像，可能测量数轴不会随同拖动，造成光标失去焦点，暂未复现（5.30）
//    qDebug() << __FILE__ << __FUNCTION__ << __LINE__ << xVal;


    if(m_line1V && fabs(xVal - m_line1V->point1->key()) < ratio)
    {
        setCursor(Qt::SizeHorCursor);
        plot->setInteractions(plot->interactions() & ~(QCP::iRangeDrag));
        m_line1V->setSelected(true);
    }
    else if(m_line2V && fabs(xVal - m_line2V->point1->key()) < ratio)
    {
        setCursor(Qt::SizeHorCursor);
        plot->setInteractions(plot->interactions() & ~(QCP::iRangeDrag));
        m_line2V->setSelected(true);
    }else {
        double coordX, coordY;
        QCPAxisRect *rect = getMouseInRect(event->x(), event->y());
        if(rect != nullptr) {
            if(rect->graphs().isEmpty()){
                return;
            }
            if(m_tracer.contains(rect->graphs().at(0))) {
                QCPItemTracer *tracer = m_tracer.value(rect->graphs().at(0));
                QCPItemText *text = m_coordTexts.value(rect->graphs().at(0));
                QFont font("Arial", 10);
                text->setFont(font);
                tracer->setGraphKey(rect->axis(QCPAxis::atBottom)->pixelToCoord(event->x()));
                tracer->updatePosition();
                coordX = tracer->position->key();
                coordY = tracer->position->value();
                if(fabs(event->y() - tracer->position->pixelPosition().y()) < 8) {
                    text->position->setPixelPosition(tracer->position->pixelPosition() + QPointF(50 , 22));
                    tracer->setVisible(true);
                    text->setVisible(true);
                    QDateTime currentDateTime = QDateTime::fromMSecsSinceEpoch(timeStart + coordX);
//                    QString date = currentDateTime.toString("yyyy-MM-dd");
                    QString time = currentDateTime.toString("hh:mm:ss.zzz");
                    text->setText(QString("y:%1\n%2").arg(QString::number(coordY)).arg(time));
                } else {
                    tracer->setVisible(false);
                    text->setVisible(false);
                }
            }
        }
    }
}

QCPAxisRect* GraphicWidget::getMouseInRect(int x, int y)
{
    int startX, startY, width, height;
    for(auto elem:m_customPlot->axisRects()) {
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

QCPGraph::LineStyle GraphicWidget::getLineStyleButtonIcon()
{
    return m_lineStyle;
}

QCPScatterStyle::ScatterShape GraphicWidget::getDotStyleButtonIcon()
{
    return m_dotStyle;
}

void GraphicWidget::setLineStyle(const int keyEnumValue)
{
    auto lineStyle = QCPGraph::LineStyle(keyEnumValue);
    for(auto iter = m_graphMap.begin(); iter != m_graphMap.end(); iter++)
    {
        iter.value()->setLineStyle(lineStyle);
    }
    m_lineStyle = lineStyle;
    updatePlot();
    setLineStyleButtonIcon();
}

void GraphicWidget::setDotStyle(const int keyEnumValue)
{
    QCPScatterStyle::ScatterShape dotStyle = QCPScatterStyle::ScatterShape(keyEnumValue);
    for(auto iter = m_graphMap.begin(); iter != m_graphMap.end(); iter++)
    {
        iter.value()->setScatterStyle(QCPScatterStyle(dotStyle, 5));
    }
    m_dotStyle = dotStyle;
    updatePlot();
    setDotStyleButtonIcon();
}

void GraphicWidget::onPlotMouseRelease(QMouseEvent *event)
{
    if(event->button() != Qt::LeftButton) return;
    QCustomPlot *plot = m_stackedWidget->currentIndex() == 0 ? m_displayPlot : m_customPlot;
    plot->setInteractions(plot->interactions() | QCP::iRangeDrag);
    setCursor(Qt::ArrowCursor);

    //增加显示坐标（by: jyq）
    if(m_cursorType == CursorType::MeasurementCursor && m_line1V->selected() == true) {
        m_lbAxisInfo->setText("  Time:\n  t:" + QString::number(m_line1V->point1->key(), 'f', 3) + "ms");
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
    plot->replot();
}

void GraphicWidget::onPlotMouseMove(QMouseEvent *event)
{
    if(event->buttons() != Qt::LeftButton) return;
    QCustomPlot *plot = m_stackedWidget->currentIndex() == 0 ? m_displayPlot : m_customPlot;
    double xVal = plot->axisRect(0)->axis(QCPAxis::atBottom)->pixelToCoord(event->x());
    if(m_line1V && m_line1V->selected())
    {
        m_tipText->setVisible(true);
        m_line1V->point1->setCoords(xVal, 1);
        m_line1V->point2->setCoords(xVal, 0);
        m_lbAxisInfo->setText("  Time:\n  t:" + QString::number(xVal, 'f', 3) + "ms");
    }
    else if(m_line2V && m_line2V->selected())
    {
        m_tipText->setVisible(true);
        m_line2V->point1->setCoords(xVal, 1);
        m_line2V->point2->setCoords(xVal, 0);
        m_lbAxisInfo->setText("  Time:\n  t:" + QString::number(xVal, 'f', 3) + "ms");
    }

    qint64 timeStart = AppSingleton<ProjectObject>::instance().getTimeStart() / 1000;
    m_newXVal = xVal;
    if(m_oldXVal != m_newXVal) {
        m_oldXVal = m_newXVal;
        double yVal = plot->axisRect(0)->axis(QCPAxis::atLeft)->pixelToCoord(event->y());
        double xSize = plot->axisRect(0)->axis(QCPAxis::atBottom)->range().size();
        double ySize = plot->axisRect(0)->axis(QCPAxis::atLeft)->range().size();
        m_tipText->position->setAxes(plot->axisRect(0)->axis(QCPAxis::atBottom), plot->axisRect(0)->axis(QCPAxis::atLeft));
        m_tipText->position->setCoords(m_newXVal + xSize / 18, yVal - ySize / 30);

        QDateTime currentDateTime = QDateTime::fromMSecsSinceEpoch(timeStart + m_newXVal);
        QString DateTime = currentDateTime.toString("yyyy-MM-dd hh:mm:ss.zzz");
        m_tipText->setText(QString("t:%1\n%2").arg(QString::number(m_newXVal, 'f', 3),DateTime));
    }
    showTextFile(event);   //显示点的值/
    //拖动同步修改坐标下时间
    setNoCursorText();
    plot->replot();
}

void GraphicWidget::rangeChangedTrigger(const QCPRange &newRange)
{
    if(m_cursorType == CursorType::NoCursor) {
        setNoCursorText();
    }
}

void GraphicWidget::mouseWheelTrigger(QWheelEvent *event)
{
    if(event->angleDelta().y() > 0 && m_divDouble <= 0.006) {
        m_customPlot->setInteractions(m_customPlot->interactions() & ~(QCP::iRangeZoom));
    } else {
        m_customPlot->setInteractions(m_customPlot->interactions() | QCP::iRangeZoom);
    }

    if(m_cursorType == CursorType::NoCursor) {
        setNoCursorText();
    }
}

void GraphicWidget::onTableWidgetCustomContextMenu(const QPoint &pos)
{
    QTableWidgetItem *item = m_tableWidget->itemAt(pos);
    if(item)
    {
        int row = item->row();
        QAction *act = m_menu->exec(QCursor::pos());
        if(!act) return;

        if(act->text() == tr("Delete Signal"))
        {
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

            auto ret = AppMessageBox::warning(this,title,content,btnNames);
            if(ret != ButtonValue::Yes) return;

            removeSignal(row);
        }
    }
}

void GraphicWidget::onTableWidgetClicked(const QModelIndex &index)
{
    if(m_multiaxisMode) return;

    int row = index.row();
    bool visable = static_cast<QCheckBox*>(m_tableWidget->cellWidget(row,0))->isChecked();
    if(!visable) return;

    clearPlot();
    const QString chnName = m_tableWidget->item(row,2)->text();
    const QString sigName = m_tableWidget->item(row,3)->text();
    const QString rName = chnName + ":" + sigName;
    auto axisRect = m_axisRectMap[rName];
    m_customPlot->plotLayout()->addElement(0,0,axisRect);
    axisRect->setVisible(true);
    updatePlot();

    if(m_line1V) removeCursorItem(m_line1V);
    if(m_line2V) removeCursorItem(m_line2V);
    updateCursor();
}

void GraphicWidget::onDataFrameReadyRead(const PDataFrames &dataframes)
{
    for(const auto &frame : *dataframes)
    {
        auto & mp=frame->getSigMap();
        auto fname=frame->getFrameName();
        for(auto it = mp.cbegin();it!=mp.cend();++it)
        {
            auto fsigname=fname+"-"+it.key();
            addCoordinatePoint(QString("%1:%2").arg(frame->vChnName,fsigname),it.value(),frame->absolutTime/1000);
        }
    }
}

void GraphicWidget::onSomeipFrameReadyRead(ServiceId serviceId, MethodId method, const QString &fieldName,int status)
{
    if(!AppSingleton<ProjectObject>::instance().isRunning())
        return;
    Q_UNUSED(method);
    // 获取左侧配置的所有field属性
    for(int row=0;row<m_tableWidget->rowCount();row++)
    {
        QString chnName{m_tableWidget->item(row, 2)->text()}; // Eth
        QString sigPath{m_tableWidget->item(row, 3)->text()}; // 示例: servicename-serviceinterfacename.fieldname.item...
        auto cppStruct{m_tableWidget->item(row, 4)->data(RESTORE_CPPSTRUCT).value<std::shared_ptr<Cpp>>()};
        if (!cppStruct) continue;
        QString arxmlfilePath{m_tableWidget->item(row, 3)->data(RESTORE_FILE_NAME).toString()};
        if (arxmlfilePath.isEmpty()) continue;
        auto sigPathList{sigPath.split(".")}; // 示例: servicename-instancename.fieldname.item...
        if (sigPathList.size() < 2) continue;
        auto serviceInterface{AppSingleton<ArxmlServiceInfo>::instance().getServiceNameByServiceId(serviceId)};
        auto serviceFieldPath{sigPathList[0]};
        // 取出示例中的servicename
        auto serviceName{serviceFieldPath.split("-").at(0)};
        // 比对someip消息更改槽函数中serviceid对应的interface名称，与当前行存储的interface名称是否一致
        if (serviceName != serviceInterface) continue;
        // 取出fieldname
        QString sigName{sigPath.split('.').at(1)};
        if(sigName.contains('['))
        {
            auto index=sigName.indexOf('[');
            sigName=sigName.left(index);
        }
        // 比对第二个字段是否包含field名称
        if(sigName==fieldName)
        {
            double xValue=QDateTime::currentDateTime().toMSecsSinceEpoch()-AppSingleton<ProjectObject>::instance().getTimeStart()/1000;
            if (!cppStruct) return;
            QString realName{chnName+":"+sigPath};
            QCPGraph *graph{m_graphMap.value(realName)};
            if(!graph) continue;
            double phyvalue{cppStruct->getPhyValue().getValueNum()};
            m_valueMap[realName]=phyvalue;
            displayLatestData(xValue);
            graph->addData(xValue, phyvalue);
        }
    }
}

void GraphicWidget::lineStyleChanged()
{
    QAction *action = qobject_cast<QAction*>(sender());
    for(auto iter = m_graphMap.begin(); iter != m_graphMap.end(); iter++)
    {
        iter.value()->setLineStyle(m_lineStyleMap.value(action->text()));
    }
    if(m_lineStyleMap.contains(action->text()))
        m_lineStyle = m_lineStyleMap[action->text()];
    updatePlot();
    setLineStyleButtonIcon();
}

void GraphicWidget::dotStyleChanged()
{
    QAction *action = qobject_cast<QAction*>(sender());
    for(auto iter = m_graphMap.begin(); iter != m_graphMap.end(); iter++)
    {
        iter.value()->setScatterStyle(QCPScatterStyle(m_dotStyleMap.value(action->text()), 5));
    }
    qDebug() << "action->text()" << action->text();
    if(m_dotStyleMap.contains(action->text()))
        m_dotStyle = m_dotStyleMap[action->text()];
    updatePlot();
    setDotStyleButtonIcon();
}

void GraphicWidget::setNoCursorText()
{
    qint64 timeStart = AppSingleton<ProjectObject>::instance().getTimeStart() / 1000;
    QString unit = " ms";
    QString blank = "  ";

    if (m_customPlot == nullptr) return;
    QCPAxisRect *axisRect = m_customPlot->axisRect(0); // 获取轴矩形
    if (axisRect == nullptr) return;

    double beginNum = m_customPlot->axisRect(0)->axis(QCPAxis::atBottom)->range().lower;
    double endNum = m_customPlot->axisRect(0)->axis(QCPAxis::atBottom)->range().upper;
    QVector<double> tickVector = m_customPlot->axisRect(0)->axis(QCPAxis::atBottom)->tickVector();
    if (tickVector.empty()) {
        return;
    }

    QDateTime currentDateTime = QDateTime::fromMSecsSinceEpoch(timeStart + beginNum);
    QString formattedDateTime = currentDateTime.toString("yyyy-MM-dd hh:mm:ss.zzz");
    QDateTime currentEndTime = QDateTime::fromMSecsSinceEpoch(timeStart + endNum);
    QString formattedEndDateTime = currentEndTime.toString("yyyy-MM-dd hh:mm:ss.zzz");

    m_divDouble =  (tickVector.at(1) - tickVector.at(0)) / m_customPlot->axisRect(0)->axis(QCPAxis::atBottom)->ticker()->tickCount();
    if(m_divDouble >= 1000) {
        m_divDouble /= 1000;
        beginNum /= 1000;
        endNum /= 1000;
        unit = " s";
    }

    QString begin = blank + tr("Begin: ") + QString::number(beginNum, 'f', 3) + unit + "\n";
    QString end = blank + tr("End: ") + QString::number(endNum, 'f', 3) + unit + "\n";
    QString div = blank + tr("Div: ") + QString::number(m_divDouble, 'f', 3) + unit;
    m_lbAxisInfo->setText(begin + end + div);
    if(timeStart != 0){
        m_preTime->setText(formattedDateTime);
        m_backTime->setText(formattedEndDateTime);
    }
}

void GraphicWidget::setDiffCursorText()
{
    double line1X = m_line1V->point1->key();
    double line2X = m_line2V->point1->key();
    m_lbAxisInfo->setText("  t0=" + QString::number(line1X, 'f', 3) + " ms\n"
                        + "  t1=" + QString::number(line2X, 'f', 3) + " ms\n"
                        + "  dt=" + QString::number(line2X - line1X, 'f', 3) + " ms");
}

