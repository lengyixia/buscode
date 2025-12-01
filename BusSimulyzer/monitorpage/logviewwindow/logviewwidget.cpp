#include "logviewwidget.h"
#include "ui_logviewwidget.h"
#include <QFileDialog>
#include <QLabel>
#include <QTimer>
#include <QMenu>
#include <QLineEdit>
#include <QComboBox>
#include <QToolBar>
#include <QToolButton>
#include "tracemodel.h"
#include "traceproxymodel.h"
#include "logviewthread.h"
#include "filtertreewidget.h"
#include <QDebug>
#include "busdataframe.h"
#include "appmessagebox.h"
#include <QMessageBox>
#include "conversion.h"

LogViewWidget::LogViewWidget(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::LogViewWidget)
{
    ui->setupUi(this);

    initLoadControl();
    initDataView();
    initToolBar();
    m_filterTreeWidget = new FilterTreeWidget(m_filterData,this);
    connect(m_filterTreeWidget,&FilterTreeWidget::filterDataChange,this,&LogViewWidget::onFilterDataChange);
    ui->splitter->addWidget(m_filterTreeWidget);
    ui->splitter->setSizes(QList<int>()<<1<<0);

    m_logViewThread = new LogViewThread("",this);
    connect(m_logViewThread,&LogViewThread::stopParse,this,&LogViewWidget::onStopParse,Qt::QueuedConnection);
    connect(m_logViewThread,&LogViewThread::getLogPage,this,&LogViewWidget::onGetLogPage,Qt::QueuedConnection);
}

LogViewWidget::~LogViewWidget()
{
    delete ui;
    if(m_logViewThread)
    {
        m_logViewThread->setRunning(false);
        m_logViewThread->wait();
    }
}

void LogViewWidget::resizeEvent(QResizeEvent *event)
{
    int x = (this->width() - m_loadLabel->width()) / 2;
    int y = (this->height() - m_loadLabel->height()) / 2;
    m_loadLabel->move(x,y);
    return QWidget::resizeEvent(event);
}

void LogViewWidget::initLoadControl()
{
    m_loadLabel = new QLabel(this);
    m_loadLabel->setFixedSize(320,30);
    m_loadLabel->setAlignment(Qt::AlignCenter);
    m_loadLabel->setText("Loading...");
    QFont f;
    f.setPixelSize(20);
    m_loadLabel->setFont(f);
    m_loadLabel->setVisible(false);

    m_loadTimer = new QTimer(this);
    m_loadTimer->setInterval(300);
    connect(m_loadTimer,&QTimer::timeout,this,&LogViewWidget::onUpdateLabel);
}

void LogViewWidget::initDataView()
{
    //设置view
    ui->treeView->setSelectionBehavior(QTreeView::SelectRows);
    //ui->treeView->setFocusPolicy(Qt::NoFocus);
    ui->treeView->setUniformRowHeights(true);
    ui->treeView->setSelectionMode(QAbstractItemView::ExtendedSelection);
    //ui->treeView->setAlternatingRowColors(true);
    //ui->treeView->setStyleSheet("alternate-background-color:#81E98B;");
    ui->treeView->header()->setStretchLastSection(true);

    //添加模型
    m_logViewModel = new TraceModel(ui->treeView,this);
    m_logViewModel->setMaxRow(10000);
    m_proxyModel = new TraceProxyModel(m_filterData,this);
    m_proxyModel->setSourceModel(m_logViewModel);
    ui->treeView->setModel(m_proxyModel);
    m_logViewModel->setViewColumnWidth();
}

void LogViewWidget::initToolBar()
{
    const int size = qApp->style()->pixelMetric(QStyle::PM_SmallIconSize);
    QToolBar *toolBar = new QToolBar(this);
    toolBar->setToolButtonStyle(Qt::ToolButtonIconOnly);
    toolBar->setIconSize(QSize(size, size));
    ui->verticalLayout->insertWidget(0,toolBar);

    //打开文件
    QAction *openAct = toolBar->addAction(QIcon(":/resource/images/monitorpage/openfile.png"),tr("Open Log"));
    connect(openAct,&QAction::triggered,this,&LogViewWidget::onOpenActTriggered);

    //文件路径lineedit
    m_pathLineEdit = new QLineEdit(this);
    m_pathLineEdit->setReadOnly(true);
    m_pathLineEdit->setFixedWidth(260);
    toolBar->addWidget(m_pathLineEdit);
    toolBar->addSeparator();

    //上一页
    m_prevPageAct = toolBar->addAction(QIcon(":/resource/images/monitorpage/tb_searchXminus.png"),tr("Prev Page"));
    m_prevPageAct->setEnabled(false);
    connect(m_prevPageAct,&QAction::triggered,this,&LogViewWidget::onPrevPageActTriggered);

    //翻页
    m_pageComboBox = new QComboBox(this);
    m_pageComboBox->setFixedWidth(150);
    connect(m_pageComboBox,QOverload<int>::of(&QComboBox::currentIndexChanged),this,&LogViewWidget::onPageCmbCurrentIndexChanged);
    toolBar->addWidget(m_pageComboBox);

    //下一页
    m_nextPageAct = toolBar->addAction(QIcon(":/resource/images/monitorpage/tb_searchXplus.png"),tr("Next Page"));
    m_nextPageAct->setEnabled(false);
    connect(m_nextPageAct,&QAction::triggered,this,&LogViewWidget::onNextPageActTriggered);
    toolBar->addSeparator();

    //搜索框
    m_searchLineEdit = new QLineEdit(this);
    m_searchLineEdit->setFixedWidth(260);
    toolBar->addWidget(m_searchLineEdit);
    connect(m_searchLineEdit,&QLineEdit::returnPressed,this,&LogViewWidget::onSearchLineEditReturnPressed);

    //查前一个
    QAction *prevSearchAct = toolBar->addAction(QIcon(":/resource/images/monitorpage/prevpage.png"),tr("Search Prev"));
    connect(prevSearchAct,&QAction::triggered,this,&LogViewWidget::onPrevSearchActTriggered);

    //查后一个
    QAction *nexSearchtAct = toolBar->addAction(QIcon(":/resource/images/monitorpage/nextpage.png"),tr("Search Next"));
    connect(nexSearchtAct,&QAction::triggered,this,&LogViewWidget::onNextSearchActTriggered);
    toolBar->addSeparator();

    //过滤
    QAction *filterAct = toolBar->addAction(QIcon(":/resource/images/monitorpage/tb_filter.png"),tr("Filter"));
    connect(filterAct,&QAction::triggered,this,&LogViewWidget::onFilterActTriggered);

    QString stylesheelt("QToolButton::menu-indicator"
                        "{"
                        "width:0px;"
                        "}");
    //控制显示的时间格式
    QToolButton *timeBtn = new QToolButton(this);
    timeBtn->setPopupMode(QToolButton::InstantPopup);
    timeBtn->setIcon(QIcon(":/resource/images/monitorpage/tb_toggleTime.png"));
    timeBtn->setToolTip(tr("Toggle Time Absolute/Relative"));
    timeBtn->setStyleSheet(stylesheelt);
    QMenu *timeMenu = new QMenu(this);
    timeBtn->setMenu(timeMenu);
    toolBar->addWidget(timeBtn);

    QStringList timeModeList = {tr("Absolute"),tr("Relative"),tr("Currently")};
    QActionGroup *timeActGroup = new QActionGroup(timeMenu);
    for(int i = 0;i < timeModeList.size();++i)
    {
        QAction *act = timeMenu->addAction(QString(tr("Toggle Time ")).append(timeModeList[i]));
        act->setCheckable(true);
        act->setChecked(i==0);
        timeActGroup->addAction(act);

        connect(act,&QAction::triggered,[this,i](){
            TraceTimeMode mode = TraceTimeMode(i);
            m_logViewModel->setTimeMode(mode);
        });
    }

    //选择需要显示的列
    QToolButton *showColumnBtn = new QToolButton(this);
    showColumnBtn->setPopupMode(QToolButton::InstantPopup);
    showColumnBtn->setIcon(QIcon(":/resource/images/monitorpage/showColumn.png"));
    showColumnBtn->setToolTip(tr("Show Column"));
    showColumnBtn->setStyleSheet(stylesheelt);
    QMenu *showColumnMenu = new QMenu(this);
    showColumnBtn->setMenu(showColumnMenu);
    toolBar->addWidget(showColumnBtn);

    QHeaderView *header = ui->treeView->header();
    for(int i =0;i<header->count();++i)
    {
        QAction *act = showColumnMenu->addAction(header->model()->headerData(i, header->orientation()).toString());
        act->setCheckable(true);
        act->setChecked(true);

        connect(act,&QAction::triggered,[i,header](bool checked){
            header->setSectionHidden(i,!checked);
        });
    }
}

void LogViewWidget::startLoadAnimation()
{
    m_pointCount = 1;
    m_loadLabel->setText("Loading");
    m_loadLabel->setVisible(true);
    m_loadTimer->start();
}

void LogViewWidget::stopLoadAnimation()
{
    m_loadLabel->setVisible(false);
    m_loadTimer->stop();
}

void LogViewWidget::setPageControl()
{
    bool preEn = (m_LogPageIdx != 0);
    bool postEn = (m_LogPageIdx+1 < m_allLogPage);
    bool cmbEn = (m_allLogPage != 0);

    m_prevPageAct->setEnabled(preEn);
    m_nextPageAct->setEnabled(postEn);
    m_pageComboBox->setEnabled(cmbEn);

    QSignalBlocker blocker(m_pageComboBox);
    if(m_allLogPage != m_pageComboBox->count())
    {
        m_pageComboBox->clear();
        for(int i =1;i<=m_allLogPage;++i)
        {
            m_pageComboBox->addItem(QString("%1/%2").arg(i).arg(m_allLogPage));
        }
    }
    m_pageComboBox->setCurrentIndex(m_LogPageIdx);
}

void LogViewWidget::setCurPageIdx(int idx)
{
    if(idx<0 || idx>=m_allLogPage) return;
    m_LogPageIdx = idx;

    m_prevPageAct->setEnabled(false);
    m_nextPageAct->setEnabled(false);
    m_pageComboBox->setEnabled(false);

    m_logViewModel->removeAllData();
    m_filterTreeWidget->removeAllData();
    m_logViewModel->updateUi();
    m_filterTreeWidget->updateUi();
    startLoadAnimation();

    m_logViewThread->setStartPageIdx(m_LogPageIdx);
    m_logViewThread->start();
}

void LogViewWidget::searchText(bool findNext)
{
    if(m_loadTimer->isActive())
    {
        AppMessageBox::information(this,tr("Tip"),tr("Please wait for the log to load before conducting a search."));
        return;
    }

    const QString text = m_searchLineEdit->text();
    QModelIndex index = m_logViewModel->searchText(text,findNext);
    if(index.isValid())
    {
        ui->treeView->setFocus();
        ui->treeView->setCurrentIndex(m_proxyModel->mapFromSource(index));
    }
}

void LogViewWidget::onGetLogPage(int page)
{
    m_allLogPage = page;
}

void LogViewWidget::onStopParse(const PDataFrames &dataframes, bool ok, const QString &reason)
{
    stopLoadAnimation();

    if(!ok)
    {
        qDebug() << reason;
        return;
    }

    //只负责插入数据
    for(size_t i =0;i<dataframes->size();++i)
    {
        (*dataframes)[i]->getFrameName();
        m_logViewModel->appendData((*dataframes)[i]);
        m_filterTreeWidget->appendData((*dataframes)[i]);
    }

    m_logViewModel->updateUi();
    m_filterTreeWidget->updateUi();
    setPageControl();
}

void LogViewWidget::onUpdateLabel()
{
    m_pointCount = m_pointCount % 4;
    QString text = QString("Loading%1").arg(QString(m_pointCount++,'.'));
    m_loadLabel->setText(text);
}

void LogViewWidget::onFilterDataChange()
{
    m_logViewModel->updateUi();
}

void LogViewWidget::onOpenActTriggered()
{
    QString logfileName = QFileDialog::getOpenFileName(this, tr("Open Log File"), "./", tr("Log (*.asc *.bin *.blf)"));
    static QRegularExpression re("[\u4e00-\u9fa5]");
    QRegularExpressionMatch match = re.match(logfileName);
    if(match.hasMatch())
    {
        QMessageBox::information(this, tr("Warning"),tr("There should be no Chinese characters in the path!"));
        return;
    }
    if(logfileName.isEmpty()) return;
    if(logfileName.contains(" "))
    {
        QMessageBox::information(this, tr("Warning"),tr("There should be no space characters in the path!"));
        return;
    }
    m_pathLineEdit->setText(logfileName);

    //清空
    m_logViewModel->removeAllData();
    m_filterTreeWidget->removeAllData();
    m_logViewModel->updateUi();
    m_filterTreeWidget->updateUi();
    startLoadAnimation();
    setPageControl();
    m_LogPageIdx = 0;
    m_allLogPage = 0;

    m_logViewThread->resetLogPath(logfileName);
    m_logViewThread->setStartPageIdx(m_LogPageIdx);
    m_logViewThread->start();
}

void LogViewWidget::onPrevPageActTriggered()
{
    setCurPageIdx(m_LogPageIdx-1);
}

void LogViewWidget::onNextPageActTriggered()
{
    setCurPageIdx(m_LogPageIdx+1);
}

void LogViewWidget::onPrevSearchActTriggered()
{
    searchText(false);
}

void LogViewWidget::onNextSearchActTriggered()
{
//    m_logViewModel->expandAllItems();
    searchText(true);
}

void LogViewWidget::onFilterActTriggered()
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

void LogViewWidget::onPageCmbCurrentIndexChanged(int index)
{
    setCurPageIdx(index);
}

void LogViewWidget::onSearchLineEditReturnPressed()
{
    searchText(true);
}

void LogViewWidget::on_treeView_collapsed(const QModelIndex &index)
{
    m_logViewModel->collapsed(m_proxyModel->mapToSource(index));
}

void LogViewWidget::on_treeView_expanded(const QModelIndex &index)
{
    m_logViewModel->expanded(m_proxyModel->mapToSource(index));
}
