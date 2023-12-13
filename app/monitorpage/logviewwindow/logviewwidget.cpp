#include "logviewwidget.h"
#include "ui_logviewwidget.h"
#include <QFileDialog>
#include <QLabel>
#include <QTimer>
#include "tracemodel.h"
#include "traceproxymodel.h"
#include "logviewthread.h"
#include "connobject.h"
#include "filtertreewidget.h"
#include <QDebug>
#include "conversion.h"
#include "busdataframe.h"
#include "appmessagebox.h"

LogViewWidget::LogViewWidget(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::LogViewWidget)
{
    ui->setupUi(this);

    initLoadControl();
    initDataView();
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
    ui->treeView->setAlternatingRowColors(true);
    ui->treeView->setStyleSheet("alternate-background-color:#81E98B;");
    ui->treeView->header()->setStretchLastSection(true);

    //添加模型
    m_logViewModel = new TraceModel(ui->treeView,this);
    m_proxyModel = new TraceProxyModel(m_filterData,this);
    m_proxyModel->setSourceModel(m_logViewModel);
    ui->treeView->setModel(m_proxyModel);
    m_logViewModel->setViewColumnWidth();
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

    ui->preBtn->setEnabled(preEn);
    ui->postBtn->setEnabled(postEn);
    ui->pageComboBox->setEnabled(cmbEn);

    QSignalBlocker blocker(ui->pageComboBox);
    if(m_allLogPage != ui->pageComboBox->count())
    {
        ui->pageComboBox->clear();
        for(int i =1;i<=m_allLogPage;++i)
        {
            ui->pageComboBox->addItem(QString("%1/%2").arg(i).arg(m_allLogPage));
        }
    }
    ui->pageComboBox->setCurrentIndex(m_LogPageIdx);
}

void LogViewWidget::setCurPageIdx(int idx)
{
    if(idx<0 || idx>=m_allLogPage) return;
    m_LogPageIdx = idx;

    ui->preBtn->setEnabled(false);
    ui->postBtn->setEnabled(false);
    ui->pageComboBox->setEnabled(false);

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
        AppMessageBox::information(this,"Tip","Please wait for the log to load before conducting a search.");
        return;
    }

    const QString text = ui->searchLineEdit->text();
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

void LogViewWidget::onStopParse(const std::vector<std::shared_ptr<BusDataFrame>> &dataframes, bool ok, const QString &reason)
{
    stopLoadAnimation();

    if(!ok)
    {
        qDebug() << reason;
        return;
    }

    //只负责插入数据
    for(int i =0;i<dataframes.size();++i)
    {
        dataframes[i]->fillSigInfo();
        m_logViewModel->appendData(dataframes[i]);
        m_filterTreeWidget->appendData(dataframes[i]);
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

void LogViewWidget::on_openBtn_clicked()
{
    QString logfileName = QFileDialog::getOpenFileName(this, tr("Open Log File"), "./", tr("Log (*.blf)"));
    if(logfileName.isEmpty() || ui->pathLineEdit->text() == logfileName) return;
    ui->pathLineEdit->setText(logfileName);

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

void LogViewWidget::on_filterBtn_clicked()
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

void LogViewWidget::on_preBtn_clicked()
{
    setCurPageIdx(m_LogPageIdx-1);
}

void LogViewWidget::on_postBtn_clicked()
{
    setCurPageIdx(m_LogPageIdx+1);
}

void LogViewWidget::on_pageComboBox_currentIndexChanged(int index)
{
    setCurPageIdx(index);
}

void LogViewWidget::on_treeView_collapsed(const QModelIndex &index)
{
    m_logViewModel->collapsed(m_proxyModel->mapToSource(index));
}

void LogViewWidget::on_treeView_expanded(const QModelIndex &index)
{
    m_logViewModel->expanded(m_proxyModel->mapToSource(index));
}

void LogViewWidget::on_prevBtn_clicked()
{
    searchText(false);
}

void LogViewWidget::on_nextBtn_clicked()
{
    searchText(true);
}

void LogViewWidget::on_searchLineEdit_returnPressed()
{
    searchText(true);
}
