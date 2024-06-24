#include "PanelWindow.h"
#include"GlobalDefine.h"
#include "ui_PanelWindow.h"
#include<QToolBar>

PanelWindow::PanelWindow(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::PanelWindow)
{
    ui->setupUi(this);

    initToolBar();
    initDockWidget();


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

void PanelWindow::initDockWidget()
{
    //edit module
    auto comboBoxItem=new QTreeWidgetItem(QStringList()<<tr("LightDisplay"),(int)ModuleType::LightDisplay);
    ui->treeWidget->topLevelItem(0)->insertChild(0,comboBoxItem);

    //display only module
    auto progressBarItem=new QTreeWidgetItem(QStringList()<<tr("ProgressBar"),(int)ModuleType::ProgressBar);
    ui->treeWidget->topLevelItem(1)->insertChild(0,progressBarItem);

    auto lightDisplay=new QTreeWidgetItem(QStringList()<<tr("ComboBox"),(int)ModuleType::ComboBox);
    ui->treeWidget->topLevelItem(1)->insertChild(0,lightDisplay);

    auto LedDisplay = new QTreeWidgetItem(QStringList() << tr("LED"),(int)ModuleType::LED);
    ui->treeWidget->topLevelItem(1)->insertChild(0,LedDisplay);

    ui->treeWidget->expandAll();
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

void PanelWindow::on_treeWidget_itemPressed(QTreeWidgetItem *item, int column)
{
    Q_UNUSED(column);
    if(item!=nullptr)
    {
      ui->treeWidget->setCurrentItem(item);
    }

}

void PanelWindow::on_treeWidget_pressed(const QModelIndex &index)
{
    ui->treeWidget->setCurrentIndex(index);
//    ui->treeWidget->setCurrentItem()
//    if(item!=nullptr)
//    {
//      ui->treeWidget->setCurrentItem(item);
//    }
}

void PanelWindow::on_actionClearAll_triggered()
{
    ui->graphicsView_panel->scene()->clear();
}
