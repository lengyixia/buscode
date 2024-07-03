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
    auto spacer = new QWidget(this);
    spacer->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    ui->toolBar->addWidget(spacer);
    ui->toolBar->addAction(ui->action_hide);

}

void PanelWindow::initDockWidget()
{
    //edit module
    auto comboBoxItem=new QTreeWidgetItem(QStringList()<<tr("ComboBox"),(int)ModuleType::ComboBox);
    ui->treeWidget->topLevelItem(0)->insertChild(0,comboBoxItem);
    auto groupBoxItem = new QTreeWidgetItem(QStringList() << tr("GroupBox"),(int)ModuleType::GroupBox);
    ui->treeWidget->topLevelItem(0)->insertChild(0,groupBoxItem);

    //display only module
    auto progressBarItem=new QTreeWidgetItem(QStringList()<<tr("Progress Bar"),(int)ModuleType::ProgressBar);
    ui->treeWidget->topLevelItem(1)->insertChild(0,progressBarItem);

    auto ledDisplay = new QTreeWidgetItem(QStringList() << tr("LED"),(int)ModuleType::LED);
    ui->treeWidget->topLevelItem(1)->insertChild(0,ledDisplay);

    auto pictureDisplay=new QTreeWidgetItem(QStringList()<<tr("Picture"),(int)ModuleType::Picture);
    ui->treeWidget->topLevelItem(1)->insertChild(0,pictureDisplay);


    auto lcdDisplay=new QTreeWidgetItem(QStringList()<<tr("LCD"),(int)ModuleType::LCD);
    ui->treeWidget->topLevelItem(1)->insertChild(0,lcdDisplay);

    //    auto analogGauge=new QTreeWidgetItem(QStringList()<<tr("AnalogGauge"),(int)ModuleType::AnalogGauge);

    auto analogGauge=new QTreeWidgetItem(QStringList()<<tr("Analog Gauge"),(int)ModuleType::AnalogGauge);
    ui->treeWidget->topLevelItem(1)->insertChild(0,analogGauge);

    auto staticText=new QTreeWidgetItem(QStringList()<<tr("Static Text"),(int)ModuleType::StaticText);
    ui->treeWidget->topLevelItem(1)->insertChild(0,staticText);

    auto clockcontrol=new QTreeWidgetItem(QStringList()<<tr("Clock"),(int)ModuleType::Clock);
    ui->treeWidget->topLevelItem(1)->insertChild(0,clockcontrol);

    auto button=new QTreeWidgetItem(QStringList()<<tr("Button"),(int)ModuleType::Button);
    ui->treeWidget->topLevelItem(1)->insertChild(0,button);

    auto textEditor=new QTreeWidgetItem(QStringList()<<tr("TextEditor"),(int)ModuleType::TextEditor);
    ui->treeWidget->topLevelItem(1)->insertChild(0,textEditor);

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


void PanelWindow::on_action_Start_triggered()
{
    m_running = !m_running;
    if(m_running)
    {
        //startFunc();
        ui->action_Start->setToolTip("Stop");
        ui->action_Start->setIcon(QIcon(":/resource/trace/stop.png"));
    }
    else
    {
        //sotpFunc();
        ui->action_Start->setToolTip("Start");
        ui->action_Start->setIcon(QIcon(":/resource/trace/start.png"));
    }
}

void PanelWindow::on_action_Save_triggered()
{

}

void PanelWindow::on_action_hide_triggered()
{
    if(m_showing)
    {
        ui->dockWidget->hide();
        ui->action_hide->setToolTip("Show WidgetBar");
        ui->action_hide->setIcon(QIcon(":/resource/monitorpage/show.png"));
    }
    else
    {
        ui->dockWidget->show();
        ui->action_hide->setToolTip("Hide WidgetBar");
        ui->action_hide->setIcon(QIcon(":/resource/monitorpage/hide.png"));
    }
    m_showing = !m_showing;
}
