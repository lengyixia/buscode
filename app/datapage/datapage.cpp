#include "datapage.h"
#include "ui_datapage.h"
#include "QFileDialog"
#include <QLabel>
#include <QTimer>
#include "monitormodel.h"
#include "monitorproxymodel.h"
#include "logviewthread.h"
#include "connobject.h"
#include "filtertreewidget.h"
#include <QDebug>
#include "conversion.h"

DataPage::DataPage(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::DataPage)
{
    ui->setupUi(this);

    initLoadControl();
    initDataView();
    m_filterTreeWidget = new FilterTreeWidget(m_filterData,this);
    connect(m_filterTreeWidget,&FilterTreeWidget::filterDataChange,this,&DataPage::onFilterDataChange);
    ui->splitter->addWidget(m_filterTreeWidget);
    ui->splitter->setSizes(QList<int>()<<1<<0);

    m_logViewThread = new LogViewThread("",this);
    connect(m_logViewThread,&LogViewThread::stopParse,this,&DataPage::onStopParse,Qt::QueuedConnection);
    connect(m_logViewThread,&LogViewThread::getLogPage,this,&DataPage::onGetLogPage,Qt::QueuedConnection);
    //connect(m_logViewThread,&LogViewThread::updateProgress,this,&DataPage::onUpdateProgress,Qt::QueuedConnection);
}

DataPage::~DataPage()
{
    delete ui;
    if(m_logViewThread)
    {
        m_logViewThread->setRunning(false);
        m_logViewThread->wait();
    }
}

void DataPage::resizeEvent(QResizeEvent *event)
{
    int x = (this->width() - m_loadLabel->width()) / 2;
    int y = (this->height() - m_loadLabel->height()) / 2;
    m_loadLabel->move(x,y);
    return QWidget::resizeEvent(event);
}

void DataPage::initLoadControl()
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
    connect(m_loadTimer,&QTimer::timeout,this,&DataPage::onUpdateLabel);
}

void DataPage::initDataView()
{
    //设置view
    ui->treeView->setSelectionBehavior(QTreeView::SelectRows);
    ui->treeView->setFocusPolicy(Qt::NoFocus);
    ui->treeView->setAlternatingRowColors(true);
    ui->treeView->setStyleSheet("alternate-background-color:#81E98B;");

    ui->treeView->header()->setStretchLastSection(true);

    //添加模型
    m_showModel = new MonitorModel(ui->treeView,this);
    m_proxyModel = new MonitorProxyModel(m_filterData,this);
    m_proxyModel->setSourceModel(m_showModel);
    ui->treeView->setModel(m_proxyModel);
    m_showModel->setViewColumnWidth();
}

void DataPage::startLoadAnimation()
{
    m_pointCount = 1;
    m_loadLabel->setText("Loading");
    m_loadLabel->setVisible(true);
    m_loadTimer->start();
}

void DataPage::stopLoadAnimation()
{
    m_loadLabel->setVisible(false);
    m_loadTimer->stop();
}

void DataPage::setPageControl()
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

void DataPage::setCurPageIdx(int idx)
{
    if(idx<0 || idx>=m_allLogPage) return;
    m_LogPageIdx = idx;

    ui->preBtn->setEnabled(false);
    ui->postBtn->setEnabled(false);
    ui->pageComboBox->setEnabled(false);

    m_showModel->removeAllData();
    m_filterTreeWidget->removeAllData();
    m_showModel->updateUi();
    m_filterTreeWidget->updateUi();
    startLoadAnimation();

    m_logViewThread->setStartPageIdx(m_LogPageIdx);
    m_logViewThread->start();
}

void DataPage::onGetLogPage(int page)
{
    m_allLogPage = page;
}

void DataPage::onStopParse(const QList<QVariant> &datas,bool ok,const QString &reason)
{
    stopLoadAnimation();

    if(!ok)
    {
        qDebug() << reason;
        return;
    }

    //只负责插入数据
    for(int i =0;i<datas.size();++i)
    {
        QList<QVariant> data = datas[i].toList();
        m_showModel->appendData(data);
        m_filterTreeWidget->appendData(data);
    }

    m_showModel->updateUi();
    m_filterTreeWidget->updateUi();
    setPageControl();
}

void DataPage::onUpdateLabel()
{
    m_pointCount = m_pointCount % 4;
    QString text = QString("Loading%1").arg(QString(m_pointCount++,'.'));
    m_loadLabel->setText(text);
}

void DataPage::onFilterDataChange()
{
    m_showModel->updateUi();
}

//void DataPage::onUpdateProgress(int value)
//{
//    m_loadProgress->setValue(value);
//}

void DataPage::on_openBtn_clicked()
{
    QString logfileName = QFileDialog::getOpenFileName(this, tr("Open Log File"), "./", tr("Log (*.blf)"));
    if(logfileName.isEmpty() || ui->pathLineEdit->text() == logfileName) return;
    ui->pathLineEdit->setText(logfileName);

    //清空
    m_showModel->removeAllData();
    m_filterTreeWidget->removeAllData();
    m_showModel->updateUi();
    m_filterTreeWidget->updateUi();
    startLoadAnimation();
    setPageControl();
    m_LogPageIdx = 0;
    m_allLogPage = 0;

    m_logViewThread->resetLogPath(logfileName);
    m_logViewThread->setStartPageIdx(m_LogPageIdx);
    m_logViewThread->start();
}

void DataPage::on_filterBtn_clicked()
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

void DataPage::on_preBtn_clicked()
{
    setCurPageIdx(m_LogPageIdx-1);
}

void DataPage::on_postBtn_clicked()
{
    setCurPageIdx(m_LogPageIdx+1);
}

void DataPage::on_pageComboBox_currentIndexChanged(int index)
{
    setCurPageIdx(index);
}
