#include "PanelWindow.h"
#include "ui_PanelWindow.h"
#include<QToolBar>

PanelWindow::PanelWindow(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::PanelWindow)
{
    ui->setupUi(this);

    initToolBar();
    ui->treeWidget->expandAll();
}

PanelWindow::~PanelWindow()
{
    delete ui;
}

void PanelWindow::initToolBar()
{
    const int size = qApp->style()->pixelMetric(QStyle::PM_SmallIconSize);
    ui->toolBar->setToolButtonStyle(Qt::ToolButtonIconOnly);
    ui->toolBar->setIconSize(QSize(size, size));

    //    const int size = qApp->style()->pixelMetric(QStyle::PM_SmallIconSize);
    //    auto toolBar = new QToolBar(this);
    //    toolBar->setToolButtonStyle(Qt::ToolButtonIconOnly);
    //    toolBar->setIconSize(QSize(size, size));
    //    m_runAct = toolBar->addAction(QIcon(":/ICON/start.png"),tr("Add Signal"));
    //    connect(m_loadAct,&QAction::triggered,this,&PanelWindow::onRunActTriggered);
    //    m_loadAct = toolBar->addAction(QIcon(":/ICON/addSignal.png"),tr("Add Signal"));
    //    connect(m_loadAct,&QAction::triggered,this,&PanelWindow::onLoadActTriggered);

    //    ui->verticalLayout_main->insertWidget(0,toolBar);
}

void PanelWindow::onRunActTriggered()
{

}

void PanelWindow::onLoadActTriggered()
{

}

void PanelWindow::on_action_Show_triggered()
{
    ui->dockWidget->show();
}
