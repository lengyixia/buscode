#include "graphicwidget.h"
#include <QDebug>
#include <QToolBar>
#include <QAction>
#include <QToolButton>
#include <QMenu>
#include <QTableWidget>
#include <QHeaderView>

#include "qcustomplot.h"
#include "dbobjselectdialog.h"
#include "databasemanager.h"
#include "canobject.h"
#include "busdataframe.h"

static const QString deleteSignalStr = "Delete Signal";
static const QString changeValueStr = "Change Value";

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

//<是否有描述，最小值，最大值，描述>
std::tuple<bool,int,int,QMap<int,QString>> getSigLimitsAndDescriptions(const QString &chnName,const QString &sigName)
{
    Channel::ChannelType type = Channel::getTypeByStr(chnName);
    DataBaseManager &obj = AppSingleton<DataBaseManager>::instance();
    std::tuple<bool,int,int,QMap<int,QString>> ret = std::make_tuple(false,INT_MAX,0,QMap<int,QString>());

    if(type == Channel::CanChannel)
    {
        Vector::DBC::Network *network = obj.getDbcNetwork(chnName);
        if(!network) return ret;
        Vector::DBC::Signal *sig = network->findSignalByName(sigName);
        if(!sig || sig->valueDescriptions.size()==0) return ret;
        std::get<0>(ret) = true;
        for(auto it = sig->valueDescriptions.constBegin();it!=sig->valueDescriptions.constEnd();++it)
        {
            int value = static_cast<int>(it.key());
            std::get<1>(ret) = qMin(std::get<1>(ret),value);
            std::get<2>(ret) = qMax(std::get<2>(ret),value);
            std::get<3>(ret).insert(value,it.value());
        }
    }
    else
    {
        Q_ASSERT(false);
    }
    return ret;
}

GraphicWidget::GraphicWidget(QWidget *parent)
    : QWidget(parent)
    , m_pause(false)
    , m_multiaxisMode(true)
{
    //1.初始化toolBar
    const int size = qApp->style()->pixelMetric(QStyle::PM_SmallIconSize);
    QToolBar *toolBar = new QToolBar(this);
    toolBar->setToolButtonStyle(Qt::ToolButtonIconOnly);
    toolBar->setIconSize(QSize(size, size));

    //添加
    QAction *addAct = toolBar->addAction(QIcon(":/resource/trace/add.png"),"Add Signal");
    connect(addAct,&QAction::triggered,this,&GraphicWidget::onAddActTriggered);

    //暂停
    QAction *stopAct = toolBar->addAction(QIcon(":/resource/monitorpage/tb_pause.png"),"Pause");
    stopAct->setCheckable(true);
    connect(stopAct,&QAction::triggered,this,&GraphicWidget::onStopActTriggered);

    //控制游标
    QToolButton *cursorBtn = new QToolButton(this);
    QMenu *cursorMenu = new QMenu(this);
    cursorBtn->setMenu(cursorMenu);
    toolBar->addWidget(cursorBtn);

    //控制轴线
    m_axisBtn = new QToolButton(this);
    QMenu *axisMenu = new QMenu(this);
    axisMenu->setToolTip("Set Mode");
    m_axisBtn->setPopupMode(QToolButton::InstantPopup);
    m_axisBtn->setIcon(QIcon(":/resource/monitorpage/seperate_axis_mode.png"));
    m_axisBtn->setMenu(axisMenu);

    toolBar->addWidget(m_axisBtn);
    QAction *uniaxialAct = axisMenu->addAction(QIcon(":/resource/monitorpage/single_axis_mode.png"),"Single Axis Mode");
    connect(uniaxialAct,&QAction::triggered,this,&GraphicWidget::onUniaxialActTriggered);
    QAction *multiaxisAct = axisMenu->addAction(QIcon(":/resource/monitorpage/seperate_axis_mode.png"),"Separate Axis Mode");
    connect(multiaxisAct,&QAction::triggered,this,&GraphicWidget::onMultiaxisActActTriggered);

    //2.初始化tablewidget
    m_tableWidget = new QTableWidget(this);
    m_tableWidget->setFrameShape(QFrame::NoFrame);
    m_tableWidget->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_tableWidget->horizontalHeader()->setStretchLastSection(true);
    m_tableWidget->verticalHeader()->setVisible(false);

    m_tableWidget->setColumnCount(7);
    const QVector<QString> textVec = {"Show","Color","Channel","Signal","Y","Min","Max"};
    const QVector<int> widthVec = {52,50,72,56,31,39,40};
    for(int i =0;i<widthVec.size();++i)
    {
        m_tableWidget->setHorizontalHeaderItem(i,new QTableWidgetItem(textVec[i]));
        m_tableWidget->setColumnWidth(i,widthVec[i]);
    }
    connect(m_tableWidget,&QTreeWidget::clicked,this,&GraphicWidget::onTableWidgetClicked);

    //3.初始化plot
    QCustomPlot *dispalyPlot = new QCustomPlot(this);
    dispalyPlot->setInteractions(QCP::iRangeDrag | QCP::iRangeZoom);

    m_customPlot = new QCustomPlot(this);
    m_customPlot->setInteractions(QCP::iRangeDrag | QCP::iRangeZoom);
    m_customPlot->plotLayout()->clear();
    m_marginGroup = new QCPMarginGroup(m_customPlot);

    //4.初始化scrollArea
    m_scrollArea = new QScrollArea(this);
    m_scrollArea->setFrameShape(QFrame::NoFrame);
    m_scrollArea->setWidgetResizable(true);
    m_scrollArea->setWidget(m_customPlot);

    //5.初始化stackedWidget
    m_stackedWidget = new QStackedWidget(this);
    m_stackedWidget->addWidget(dispalyPlot);
    m_stackedWidget->addWidget(m_scrollArea);

    //布局
    QSplitter *splitter = new QSplitter;
    splitter->addWidget(m_tableWidget);
    splitter->addWidget(m_stackedWidget);
    const int tableWidth = 340;
    splitter->setSizes(QList<int>()<<tableWidth<<width()-tableWidth);
    splitter->setStretchFactor(0, 0);
    splitter->setStretchFactor(1, 1);

    QVBoxLayout *vLayout = new QVBoxLayout(this);
    vLayout->setMargin(0);
    vLayout->setSpacing(0);
    vLayout->addWidget(toolBar);
    vLayout->addWidget(splitter);

    //初始化tablewidget的右击菜单
    m_menu = new QMenu(this);
    m_menu->addAction(deleteSignalStr);
    m_menu->addAction(changeValueStr);
    m_tableWidget->setContextMenuPolicy(Qt::CustomContextMenu);
    connect(m_tableWidget,&QTreeWidget::customContextMenuRequested,this,&GraphicWidget::onTableWidgetCustomContextMenu);

    //连接接收数据的信号
    connect(&AppSingleton<CanObject>::instance(),&CanObject::readyRead,this,&GraphicWidget::onDataFrameReadyRead);
}

void GraphicWidget::addSignal(const QString &chnName, const QString &sigName)
{
    const int row = m_tableWidget->rowCount();
    QColor color = getColor(row);

    //获取最大最小值，以及描述信息
    auto [ret,min,max,sigMap] = getSigLimitsAndDescriptions(chnName,sigName);
    QString minStr = "/";
    QString maxStr = "/";
    if(ret)
    {
        minStr = QString("[%1]%2").arg(QString::number(min),sigMap[min]);
        maxStr = QString("[%1]%2").arg(QString::number(max),sigMap[max]);
    }

    addTableRow(row,color,chnName,sigName,minStr,maxStr);
    addAxisRect(row,color,chnName,sigName,sigMap);

    m_stackedWidget->setCurrentIndex(1);
}

void GraphicWidget::removeSignal(int row)
{
    bool visable = static_cast<QCheckBox*>(m_tableWidget->cellWidget(row,0))->isChecked();
    const QString chnName = m_tableWidget->item(row,2)->text();
    const QString sigName = m_tableWidget->item(row,3)->text();
    const QString rName = chnName + ":" + sigName;
    auto axisRect = m_axisRectMap[rName];
    m_axisRectMap.remove(rName);

    //删除table行
    m_tableWidget->removeRow(row);

    //删除图像和坐标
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
    for(auto it = m_axisRectMap.cbegin();it!=m_axisRectMap.cend();++it)
    {
        if(it.key() != realName) continue;
        auto axisRect = it.value();
        //axisRect->
    }

}

void GraphicWidget::addTableRow(int row,const QColor &color,const QString &chnName,const QString sigName,const QString &minStr,const QString &maxStr)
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

    //Y
    QTableWidgetItem *yItem = new QTableWidgetItem;
    yItem->setText("/");
    yItem->setFlags(chnItem->flags() & (~Qt::ItemIsEditable));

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

    //设置y轴内容,格式:[数值]描述
    QMap<double, QString> ticks;
    int min = INT_MAX;
    int max = 0;
    for(auto it = sigMap.cbegin();it!=sigMap.cend();++it)
    {
        const int sigValue = it.key();
        min = qMin(min,sigValue);
        max = qMax(max,sigValue);
        ticks.insert(static_cast<double>(sigValue),QString("[%1]%2").arg(QString::number(sigValue),it.value()));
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
        plotLayout->take(element);
        element->setVisible(false);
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
}

void GraphicWidget::onAddActTriggered()
{
    AllDbcSignalSelectDialog d;
    if(!d.customExec()) return;

    QList<std::pair<QString,QString>> sigList;
    if(!d.getSelectSignal(sigList)) return;

    for(const auto &pair : sigList)
    {
        addSignal(pair.first,pair.second);
    }
}

void GraphicWidget::onStopActTriggered(bool checked)
{

}

void GraphicWidget::onUniaxialActTriggered()
{
    if(m_multiaxisMode == false) return;
    m_multiaxisMode = false;

    m_axisBtn->setIcon(QIcon(":/resource/monitorpage/single_axis_mode.png"));
    resetAxisRectToUniaxial();
}

void GraphicWidget::onMultiaxisActActTriggered()
{
    if(m_multiaxisMode == true) return;
    m_multiaxisMode = true;

    m_axisBtn->setIcon(QIcon(":/resource/monitorpage/seperate_axis_mode.png"));
    resetAxisRectToMultiaxis();
}

void GraphicWidget::xAxisSync(const QCPRange &range)
{
    for(auto rect : m_customPlot->axisRects())
    {
        rect->axis(QCPAxis::atBottom)->setRange(range);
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

        if(act->text() == deleteSignalStr)
        {
            removeSignal(row);
        }
        else if(act->text() == changeValueStr)
        {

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
}

void GraphicWidget::onDataFrameReadyRead(const std::vector<std::shared_ptr<BusDataFrame> > &dataframes)
{
    for(const auto &frame : dataframes)
    {
        for(auto it = frame->sigmap.cbegin();it!=frame->sigmap.cend();++it)
        {
            addCoordinatePoint(QString("%1:%2").arg(frame->vname).arg(it.key()),it.value(),frame->relativeTime);
        }
    }
}
