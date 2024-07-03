#include"PanelWindow.h"
#include"GlobalDefine.h"
#include"ui_PanelWindow.h"
#include<QToolBar>

PanelWindow::PanelWindow(QWidget *parent):QMainWindow(parent),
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
}

void PanelWindow::initDockWidget()
{
    //edit module
    auto comboBoxItem=new QTreeWidgetItem(QStringList()<<tr("ComboBox"),(int)ModuleType::ComboBox);
    ui->treeWidget->topLevelItem(0)->insertChild(0,comboBoxItem);

    //display only module
    auto progressBarItem=new QTreeWidgetItem(QStringList()<<tr("ProgressBar"),(int)ModuleType::ProgressBar);
    ui->treeWidget->topLevelItem(1)->insertChild(0,progressBarItem);

    auto ledDisplay = new QTreeWidgetItem(QStringList() << tr("LED"),(int)ModuleType::LED);
    ui->treeWidget->topLevelItem(1)->insertChild(0,ledDisplay);

    auto pictureDisplay=new QTreeWidgetItem(QStringList()<<tr("Picture"),(int)ModuleType::Picture);
    ui->treeWidget->topLevelItem(1)->insertChild(0,pictureDisplay);


    auto lcdDisplay=new QTreeWidgetItem(QStringList()<<tr("LCD"),(int)ModuleType::LCD);
    ui->treeWidget->topLevelItem(1)->insertChild(0,lcdDisplay);

    auto clockDisplay=new QTreeWidgetItem(QStringList()<<tr("Clock"),(int)ModuleType::Clock);
    ui->treeWidget->topLevelItem(1)->insertChild(0,clockDisplay);

    auto checkBoxDisplay=new QTreeWidgetItem(QStringList()<<tr("CheckBox"),(int)ModuleType::CheckBox);
    ui->treeWidget->topLevelItem(1)->insertChild(0,checkBoxDisplay);

    auto radiobuttonDisplay=new QTreeWidgetItem(QStringList()<<tr("RadioButton"),(int)ModuleType::RadioButton);
    ui->treeWidget->topLevelItem(1)->insertChild(0,radiobuttonDisplay);

    auto analogGauge=new QTreeWidgetItem(QStringList()<<tr("AnalogGauge"),(int)ModuleType::AnalogGauge);
    ui->treeWidget->topLevelItem(1)->insertChild(0,analogGauge);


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

void PanelWindow::on_actionClearAll_triggered()
{
    ui->graphicsView_panel->scene()->clear();
}
