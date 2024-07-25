#include"PanelWindow.h"
#include"GlobalDefine.h"
#include"ui_PanelWindow.h"
#include"lasaLog.h"
#include"PanelView.h"
#include<QToolBar>

PanelWindow::PanelWindow(msgType type,QWidget *parent):QMainWindow(parent),
    ui(new Ui::PanelWindow)
{
    ui->setupUi(this);

    initToolBar();
    initDockWidget();
    //ui->widget_view->hide();
    ui->widget_view->setMsgtype(type);

    connect(ui->widget_view,&PanelView::StopchangePicture,this,&PanelWindow::StopchangePicture);

}

PanelWindow::~PanelWindow()
{
    sabug<<"~PanelWindow()";
    delete ui;
}

const QList<PanelWidgetBase *> &PanelWindow::getAllPanelItem() const
{
    return ui->widget_view->getAllModule();
}

PanelView *PanelWindow::getPanelView() const
{
    return ui->widget_view;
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
    ui->dockWidget->setWindowTitle(tr("Toolbox"));
    //edit module
    auto comboBoxItem=new QTreeWidgetItem(QStringList()<<tr("ComboBox"),(int)ItemType::ComboBox);
    comboBoxItem->setIcon(0,QIcon(":/resource/panelIcon/combobox.png"));
    ui->treeWidget->topLevelItem(0)->insertChild(0,comboBoxItem);
    auto groupBoxItem = new QTreeWidgetItem(QStringList() << tr("SignalGroup"),(int)ItemType::GroupBox);
    groupBoxItem->setIcon(0,QIcon(":/resource/panelIcon/groupbox.png"));
    ui->treeWidget->topLevelItem(0)->insertChild(0,groupBoxItem);
    auto button=new QTreeWidgetItem(QStringList()<<tr("Button"),(int)ItemType::Button);
    button->setIcon(0,QIcon(":/resource/panelIcon/button.png"));
    ui->treeWidget->topLevelItem(0)->insertChild(0,button);
    auto spinbox=new QTreeWidgetItem(QStringList()<<tr("SpinBox"),(int)ItemType::SpinBox);
    spinbox->setIcon(0,QIcon(":/resource/panelIcon/spinbox.png"));
    ui->treeWidget->topLevelItem(0)->insertChild(0,spinbox);

    auto checkbox=new QTreeWidgetItem(QStringList()<<tr("Check Box"),(int)ItemType::CheckBox);
    checkbox->setIcon(0,QIcon(":/resource/panelIcon/checkbox.png"));
    ui->treeWidget->topLevelItem(0)->insertChild(0,checkbox);
    auto radiobutton=new QTreeWidgetItem(QStringList()<<tr("Radio Button"),(int)ItemType::RadioButton);
    radiobutton->setIcon(0,QIcon(":/resource/panelIcon/radiobt.png"));
    ui->treeWidget->topLevelItem(0)->insertChild(0,radiobutton);

    auto trackBar = new QTreeWidgetItem(QStringList()<<tr("TrackBar"),(int)ItemType::TrackBar);
    trackBar->setIcon(0,QIcon(":/resource/panelIcon/trackbar.png"));
    ui->treeWidget->topLevelItem(0)->insertChild(0,trackBar);


    //display only module
    auto progressBarItem=new QTreeWidgetItem(QStringList()<<tr("Progress Bar"),(int)ItemType::ProgressBar);
    progressBarItem->setIcon(0,QIcon(":/resource/panelIcon/progressbar.png"));
    ui->treeWidget->topLevelItem(1)->insertChild(0,progressBarItem);

    auto ledDisplay = new QTreeWidgetItem(QStringList() << tr("LED"),(int)ItemType::LED);
    ledDisplay->setIcon(0,QIcon(":/resource/panelIcon/ledLight.png"));
    ui->treeWidget->topLevelItem(1)->insertChild(0,ledDisplay);

    auto pictureDisplay=new QTreeWidgetItem(QStringList()<<tr("Picture"),(int)ItemType::Picture);
    pictureDisplay->setIcon(0,QIcon(":/resource/panelIcon/backgroundpicture.png"));
    ui->treeWidget->topLevelItem(1)->insertChild(0,pictureDisplay);


    auto lcdDisplay=new QTreeWidgetItem(QStringList()<<tr("LCD"),(int)ItemType::LCD);
    lcdDisplay->setIcon(0,QIcon(":/resource/panelIcon/LCDDisplay.png"));
    ui->treeWidget->topLevelItem(1)->insertChild(0,lcdDisplay);

    //    auto analogGauge=new QTreeWidgetItem(QStringList()<<tr("AnalogGauge"),(int)ModuleType::AnalogGauge);

    auto analogGauge=new QTreeWidgetItem(QStringList()<<tr("Analog Gauge"),(int)ItemType::AnalogGauge);
    analogGauge->setIcon(0,QIcon(":/resource/panelIcon/dashboard.png"));
    ui->treeWidget->topLevelItem(1)->insertChild(0,analogGauge);

    auto staticText=new QTreeWidgetItem(QStringList()<<tr("Static Text"),(int)ItemType::StaticText);
    staticText->setIcon(0,QIcon(":/resource/panelIcon/statictext.png"));
    ui->treeWidget->topLevelItem(1)->insertChild(0,staticText);

    auto clockcontrol=new QTreeWidgetItem(QStringList()<<tr("Clock"),(int)ItemType::Clock);
    clockcontrol->setIcon(0,QIcon(":/resource/panelIcon/clock.png"));
    ui->treeWidget->topLevelItem(1)->insertChild(0,clockcontrol);

    auto textEditor=new QTreeWidgetItem(QStringList()<<tr("TextEditor"),(int)ItemType::TextEditor);
    textEditor->setIcon(0,QIcon(":/resource/panelIcon/texteditor.png"));
    ui->treeWidget->topLevelItem(1)->insertChild(0,textEditor);


    auto imageItem=new QTreeWidgetItem(QStringList()<<tr("ImageItem"),(int)ItemType::ImageItem);
    imageItem->setIcon(0,QIcon(":/resource/panelIcon/picturecut.png"));
    ui->treeWidget->topLevelItem(1)->insertChild(0,imageItem);

    auto thermometer=new QTreeWidgetItem(QStringList()<<tr("Thermometer"),(int)ItemType::Thermometer);
    thermometer->setIcon(0,QIcon(":/resource/panelIcon/tempreture.png"));
    ui->treeWidget->topLevelItem(1)->insertChild(0,thermometer);

    //    auto mediaPlayer=new QTreeWidgetItem(QStringList()<<tr("MediaPlayer"),(int)ItemType::MediaPlayer);
    //    ui->treeWidget->topLevelItem(1)->insertChild(0,mediaPlayer);

    auto mediaPlayer=new QTreeWidgetItem(QStringList()<<tr("MediaPlayer"),(int)ItemType::MediaPlayer);
    mediaPlayer->setIcon(0,QIcon(":/resource/panelIcon/mediaplayer.png"));
    ui->treeWidget->topLevelItem(1)->insertChild(0,mediaPlayer);

    auto itemWidth=ui->treeWidget->width();
    auto itemHeight=30;
    for(int i=0;i!=ui->treeWidget->topLevelItem(0)->childCount();++i)
    {
        ui->treeWidget->topLevelItem(0)->child(i)->setSizeHint(0,QSize(itemWidth,itemHeight));
    }
    for(int i=0;i!=ui->treeWidget->topLevelItem(1)->childCount();++i)
    {
        ui->treeWidget->topLevelItem(1)->child(i)->setSizeHint(0,QSize(itemWidth,itemHeight));
    }
    ui->treeWidget->expandAll();
}

void PanelWindow::startFunc()
{
    ui->widget_view->startTimer(true);
}

void PanelWindow::stopFunc()
{
    ui->widget_view->startTimer(false);
}

void PanelWindow::onRunActTriggered()
{

}

void PanelWindow::onLoadActTriggered()
{

}


void PanelWindow::on_action_Start_triggered()
{
    m_running = !m_running;
    if(m_running)
    {
        startFunc();
        setRunningMode(true);
        //ui->widget_view->setInteractive(false);
        ui->action_Start->setToolTip("Stop");
        ui->action_Start->setIcon(QIcon(":/resource/trace/stop.png"));
    }
    else
    {
        stopFunc();
        setRunningMode(false);
        //ui->widget_view->setInteractive(true);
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

void PanelWindow::on_action_Start_toggled(bool arg1)
{

}

void PanelWindow::on_action_Start_changed()
{

}

void PanelWindow::StopchangePicture()
{
    if(m_running)
        on_action_Start_triggered();
}

void PanelWindow::setRunningMode(const bool mode)
{
    for(auto item:ui->widget_view->getAllModule())
    {
        item->setRunningMode(mode);
    }
    ui->widget_view->setAcceptDrops(!mode);
}

void PanelWindow::on_actiontest_triggered()
{
    if(m_sendingShowing)
    {
        ui->actiontest->setToolTip("Hide Messages");
        ui->widget_view->showDataSending(true);
    }else{
        ui->actiontest->setToolTip("Show Messages");
        ui->widget_view->showDataSending(false);
    }
    m_sendingShowing = !m_sendingShowing;
}
