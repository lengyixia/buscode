#include"PanelWindow.h"
#include"GlobalDefine.h"
#include"ui_PanelWindow.h"
#include"lasaLog.h"
#include"PanelView.h"
#include"appinputdialog.h"
#include"globalconstants.h"
#include<QToolBar>
#include<QTreeWidgetItem>
#include<QMessageBox>
#include<QToolButton>
#include<QDir>
#include"someipmanager.h"
#include"SysVarTableDialog.h"

QStringList PanelWindow::sm_componentNameList;
QMap<QString, QList<PanelWidgetBase*>> PanelWindow::m_ControlAssociatedWithSignal;

PanelWindow::PanelWindow(QWidget *parent):QMainWindow(parent),
    ui(new Ui::PanelWindow)
{
    ui->setupUi(this);
    initToolBar();
    initDockWidget();
    onLoadCustomComponent();
    initTabwidget();
}

PanelWindow::~PanelWindow()
{
    if(nullptr!=m_sysVarTableDialog)
    {
        delete m_sysVarTableDialog;
        m_sysVarTableDialog=nullptr;
    }
    delete ui;
}



const QList<PanelViewInfo> &PanelWindow::getPanelViewInfoList() const
{
    return m_viewInfoList;
}

PanelView *PanelWindow::getPanelView() const
{
    return mp_currentViewInfo->mp_panelView;
}

PanelView *PanelWindow::appendPanelView(const QString &viewName)
{
    addTabWidgetPage(ui->tabWidget_main->count(),viewName);
    return mp_currentViewInfo->mp_panelView;
}

void PanelWindow::cleanContent()
{
    m_tabPressedIndex=ui->tabWidget_main->count()-1;
    if(m_tabPressedIndex<0)
    {
        return;
    }
    deleteTab();
}

int PanelWindow::getTabSeriaNumber() const
{
    return m_tabSeriaNumber;
}

void PanelWindow::setTabSerialNumber(const int &tabSerialNumber)
{
    m_tabSeriaNumber=tabSerialNumber;
}

void PanelWindow::setUserModeEnabled(const bool &designerMode)
{
    Q_UNUSED(designerMode);
    if(!m_isUserMode)
    {
        on_action_userMode_triggered();
    }
}

void PanelWindow::establishSignalControlAssociation(QString sigName, PanelWidgetBase *panelWidget)
{
    m_ControlAssociatedWithSignal[sigName].append(panelWidget);
}

void PanelWindow::destroySignalControlAssociation(QString sigName, PanelWidgetBase *panelWidget)
{
    m_ControlAssociatedWithSignal[sigName].removeAll(panelWidget);
}

QList<PanelWidgetBase *> PanelWindow::getSignalControlAssociation(QString sigName)
{
    return m_ControlAssociatedWithSignal[sigName];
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
    //QTimer::singleShot(5,this,[&](){on_action_userMode_toggled(true);});

}

void PanelWindow::initDockWidget()
{
    ui->treeWidget->setContextMenuPolicy(Qt::CustomContextMenu);
    ui->dockWidget->setWindowTitle(tr("Toolbox"));
    //edit module
    auto comboBoxItem=new QTreeWidgetItem(QStringList()<<tr("Combo Box"),(int)ItemType::ComboBox);
    comboBoxItem->setIcon(0,QIcon(":/resource/images/panelIcon/combobox.png"));
    ui->treeWidget->topLevelItem(0)->insertChild(0,comboBoxItem);
    //sm_componentNameList.insert("Combo Box");

    auto groupBoxItem = new QTreeWidgetItem(QStringList() << tr("Signal Group"),(int)ItemType::GroupBox);
    groupBoxItem->setIcon(0,QIcon(":/resource/images/panelIcon/groupbox.png"));
    ui->treeWidget->topLevelItem(0)->insertChild(0,groupBoxItem);
    //sm_componentNameList.insert("Signal Group");

    auto button=new QTreeWidgetItem(QStringList()<<tr("Button"),(int)ItemType::Button);
    button->setIcon(0,QIcon(":/resource/images/panelIcon/button.png"));
    ui->treeWidget->topLevelItem(0)->insertChild(0,button);
    //sm_componentNameList.insert("Button");

    auto spinbox=new QTreeWidgetItem(QStringList()<<tr("Spin Box"),(int)ItemType::SpinBox);
    spinbox->setIcon(0,QIcon(":/resource/images/panelIcon/spinbox.png"));
    ui->treeWidget->topLevelItem(0)->insertChild(0,spinbox);
    //sm_componentNameList.insert("Spin Box");

    auto checkbox=new QTreeWidgetItem(QStringList()<<tr("Check Box"),(int)ItemType::CheckBox);
    checkbox->setIcon(0,QIcon(":/resource/images/panelIcon/checkbox.png"));
    ui->treeWidget->topLevelItem(0)->insertChild(0,checkbox);
    //sm_componentNameList.insert("Check Box");

    auto radiobutton=new QTreeWidgetItem(QStringList()<<tr("Radio Button"),(int)ItemType::RadioButton);
    radiobutton->setIcon(0,QIcon(":/resource/images/panelIcon/radiobt.png"));
    ui->treeWidget->topLevelItem(0)->insertChild(0,radiobutton);
    //sm_componentNameList.insert("Radio Button");

    auto trackBar = new QTreeWidgetItem(QStringList()<<tr("Track Bar"),(int)ItemType::TrackBar);
    trackBar->setIcon(0,QIcon(":/resource/images/panelIcon/trackbar.png"));
    ui->treeWidget->topLevelItem(0)->insertChild(0,trackBar);

    auto verticakTrackBar = new QTreeWidgetItem(QStringList()<<tr("Vertical Track Bar"),(int)ItemType::VerticalTrackBar);
    verticakTrackBar->setIcon(0,QIcon(":/resource/images/panelIcon/verticalTrackbar.png"));
    ui->treeWidget->topLevelItem(0)->insertChild(0,verticakTrackBar);


    //display only module
    auto progressBarItem=new QTreeWidgetItem(QStringList()<<tr("Progress Bar"),(int)ItemType::ProgressBar);
    progressBarItem->setIcon(0,QIcon(":/resource/images/panelIcon/progressbar.png"));
    ui->treeWidget->topLevelItem(1)->insertChild(0,progressBarItem);
    //sm_componentNameList.insert("Progress Bar");

    auto ledDisplay = new QTreeWidgetItem(QStringList() << tr("LED"),(int)ItemType::LED);
    ledDisplay->setIcon(0,QIcon(":/resource/images/panelIcon/ledLight.png"));
    ui->treeWidget->topLevelItem(1)->insertChild(0,ledDisplay);
    //sm_componentNameList.insert("LED");

    auto pictureDisplay=new QTreeWidgetItem(QStringList()<<tr("Picture"),(int)ItemType::Picture);
    pictureDisplay->setIcon(0,QIcon(":/resource/images/panelIcon/backgroundpicture.png"));
    ui->treeWidget->topLevelItem(1)->insertChild(0,pictureDisplay);
    //sm_componentNameList.insert("Picture");


    auto lcdDisplay=new QTreeWidgetItem(QStringList()<<tr("LCD"),(int)ItemType::LCD);
    lcdDisplay->setIcon(0,QIcon(":/resource/images/panelIcon/LCDDisplay.png"));
    ui->treeWidget->topLevelItem(1)->insertChild(0,lcdDisplay);
    //sm_componentNameList.insert("LCD");

    auto analogGauge=new QTreeWidgetItem(QStringList()<<tr("Analog Gauge"),(int)ItemType::AnalogGauge);
    analogGauge->setIcon(0,QIcon(":/resource/images/panelIcon/dashboard.png"));
    ui->treeWidget->topLevelItem(1)->insertChild(0,analogGauge);
    //sm_componentNameList.insert("Analog Gauge");

    auto displayValue=new QTreeWidgetItem(QStringList()<<tr("Text Display"),(int)ItemType::DisplayValue);
    displayValue->setIcon(0,QIcon(":/resource/images/panelIcon/statictext.png"));
    ui->treeWidget->topLevelItem(1)->insertChild(0,displayValue);
    //sm_componentNameList.insert("Text Display");

    auto clockcontrol=new QTreeWidgetItem(QStringList()<<tr("Clock"),(int)ItemType::Clock);
    clockcontrol->setIcon(0,QIcon(":/resource/images/panelIcon/clock.png"));
    ui->treeWidget->topLevelItem(1)->insertChild(0,clockcontrol);
    //sm_componentNameList.insert("Clock");

    auto textEditor=new QTreeWidgetItem(QStringList()<<tr("Text Editor"),(int)ItemType::TextEditor);
    textEditor->setIcon(0,QIcon(":/resource/images/panelIcon/texteditor.png"));
    ui->treeWidget->topLevelItem(1)->insertChild(0,textEditor);
    //sm_componentNameList.insert("Text Editor");


    auto imageItem=new QTreeWidgetItem(QStringList()<<tr("Image Item"),(int)ItemType::ImageItem);
    imageItem->setIcon(0,QIcon(":/resource/images/panelIcon/picturecut.png"));
    ui->treeWidget->topLevelItem(1)->insertChild(0,imageItem);
    // sm_componentNameList.insert("Image Item");

    auto thermometer=new QTreeWidgetItem(QStringList()<<tr("Thermometer"),(int)ItemType::Thermometer);
    thermometer->setIcon(0,QIcon(":/resource/images/panelIcon/tempreture.png"));
    ui->treeWidget->topLevelItem(1)->insertChild(0,thermometer);
    //sm_componentNameList.insert("Thermometer");

    auto mediaPlayer=new QTreeWidgetItem(QStringList()<<tr("Media Player"),(int)ItemType::MediaPlayer);
    mediaPlayer->setIcon(0,QIcon(":/resource/images/panelIcon/mediaplayer.png"));
    ui->treeWidget->topLevelItem(1)->insertChild(0,mediaPlayer);
    //sm_componentNameList.insert("Media Player");

    auto itemWidth=ui->treeWidget->width();
    auto itemHeight=30;
    ui->treeWidget->topLevelItem(0)->setSizeHint(0,QSize(itemWidth,itemHeight-5));
    ui->treeWidget->topLevelItem(1)->setSizeHint(0,QSize(itemWidth,itemHeight-5));
    ui->treeWidget->topLevelItem(2)->setSizeHint(0,QSize(itemWidth,itemHeight-5));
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

void PanelWindow::addCustomComponent(const QString &name, const ItemType &type)
{
    auto componentItem=new QTreeWidgetItem(QStringList()<<name,(int)type);
    switch (type)
    {
    case ItemType::ProgressBar:
    {
        componentItem->setIcon(0,QIcon(":/resource/images/panelIcon/progressbar.png"));
        break;
    }
    case ItemType::ComboBox:
    {
        componentItem->setIcon(0,QIcon(":/resource/images/panelIcon/combobox.png"));
        break;
    }
    case ItemType::LED:
    {
        componentItem->setIcon(0,QIcon(":/resource/images/panelIcon/ledLight.png"));
        break;
    }
    case ItemType::Picture:
    {
        componentItem->setIcon(0,QIcon(":/resource/images/panelIcon/backgroundpicture.png"));
        break;
    }
    case ItemType::LCD:
    {
        componentItem->setIcon(0,QIcon(":/resource/images/panelIcon/LCDDisplay.png"));
        break;
    }
    case ItemType::AnalogGauge:
    {
        componentItem->setIcon(0,QIcon(":/resource/images/panelIcon/dashboard.png"));
        break;
    }
    case ItemType::DisplayValue:
    {
        componentItem->setIcon(0,QIcon(":/resource/images/panelIcon/statictext.png"));
        break;
    }
    case ItemType::Clock:
    {
        componentItem->setIcon(0,QIcon(":/resource/images/panelIcon/clock.png"));
        break;
    }
    case ItemType::CheckBox:
    {
        componentItem->setIcon(0,QIcon(":/resource/images/panelIcon/checkbox.png"));
        break;
    }
    case ItemType::RadioButton:
    {
        componentItem->setIcon(0,QIcon(":/resource/images/panelIcon/radiobt.png"));
        break;
    }
    case ItemType::ImageItem:
    {
        componentItem->setIcon(0,QIcon(":/resource/images/panelIcon/picturecut.png"));
        break;
    }
    case ItemType::Thermometer:
    {
        componentItem->setIcon(0,QIcon(":/resource/images/panelIcon/tempreture.png"));
        break;
    }
    case ItemType::GroupBox:
    {
        componentItem->setIcon(0,QIcon(":/resource/images/panelIcon/groupbox.png"));
        break;
    }
    case ItemType::Button:
    {
        componentItem->setIcon(0,QIcon(":/resource/images/panelIcon/button.png"));
        break;
    }
    case ItemType::TextEditor:
    {
        componentItem->setIcon(0,QIcon(":/resource/images/panelIcon/texteditor.png"));
        break;
    }
    case ItemType::SpinBox:
    {
        componentItem->setIcon(0,QIcon(":/resource/images/panelIcon/spinbox.png"));
        break;
    }
    case ItemType::TrackBar:
    {
        componentItem->setIcon(0,QIcon(":/resource/images/panelIcon/trackbar.png"));
        break;
    }
    case ItemType::VerticalTrackBar:
    {
        componentItem->setIcon(0,QIcon(":/resource/images/panelIcon/verticalTrackbar.png"));
        break;
    }
    case ItemType::MediaPlayer:
    {
        componentItem->setIcon(0,QIcon(":/resource/images/panelIcon/mediaplayer.png"));
        break;
    }
    case ItemType::ControlGroupBox:
    {
        componentItem->setIcon(0,QIcon(":/resource/images/panelIcon/controlGroupBox.svg"));
        break;
    }
    default:
        break;
    }

    ui->treeWidget->topLevelItem(2)->insertChild(0,componentItem);
}

void PanelWindow::startFunc()
{
    for(auto &viewInfo:m_viewInfoList)
    {
        viewInfo.mp_panelView->startTimer(true);
    }
    //ui->widget_view->startTimer(true);
}

void PanelWindow::stopFunc()
{
    for(auto &viewInfo:m_viewInfoList)
    {
        viewInfo.mp_panelView->startTimer(false);
    }
    //ui->widget_view->startTimer(false);
}

void PanelWindow::initTabwidget()
{
    ui->tabWidget_main->setTabsClosable(true);
    connect(ui->tabWidget_main,&QTabWidget::tabCloseRequested,this,[&](int pressedIndex){
        m_tabPressedIndex=pressedIndex;
        if(ui->tabWidget_main->count()<2)
        {
            QMessageBox::information(this,tr("Information"),tr("The last one can't be deleted."));
            return;
        }
        auto toBeDeletedViewName{ui->tabWidget_main->widget(m_tabPressedIndex)->windowTitle()};
        if(QMessageBox::No==QMessageBox::question(nullptr,tr("Confirm"),tr("Are you sure delete %1?").arg(toBeDeletedViewName)))
        {
            return;
        }
        deleteTab();
    });
    ui->tabWidget_main->tabBar()->setContextMenuPolicy(Qt::CustomContextMenu);
    m_tabMenu = new QMenu(this);
    QAction *m_actionRename = m_tabMenu->addAction(tr("Rename"));
    connect(m_actionRename,&QAction::triggered,this,&PanelWindow::renameTab);
    connect(ui->tabWidget_main->tabBar(),&QTabBar::customContextMenuRequested,this,&PanelWindow::onTabCustomContextMenuRequested);

    mp_addTabButton=new QToolButton{ui->tabWidget_main->tabBar()};
    mp_addTabButton->setIcon(QIcon{":/resource/images/panelIcon/newWorkSpace.svg"});
    mp_addTabButton->setStyleSheet("border:none;");
    mp_addTabButton->setToolTip(tr("Add New Panel"));
    connect(mp_addTabButton,&QToolButton::clicked,this,[&]()
    {
        auto count{ui->tabWidget_main->count()};
        addTabWidgetPage(count,tr("Panel %1").arg(m_tabSeriaNumber));
    });
    ui->tabWidget_main->setCornerWidget(mp_addTabButton,Qt::TopLeftCorner);
    addTabWidgetPage(ui->tabWidget_main->count(),tr("Panel %1").arg(m_tabSeriaNumber));
}

void PanelWindow::addTabWidgetPage(int idx, const QString &name)
{
    auto workSpaceName{name};
    while(isTheWorkNameExist(workSpaceName))
    {
        ++m_tabSeriaNumber;
        workSpaceName=tr("Panel %1").arg(m_tabSeriaNumber);
    }
    if(workSpaceName==name)
    {
        ++m_tabSeriaNumber;
    }
    auto newView{new PanelView{this,ui->tabWidget_main}};
    newView->setWindowTitle(workSpaceName);
    newView->configMsgWidget();
    connect(newView,&PanelView::StopchangePicture,this,&PanelWindow::StopchangePicture);
    connect(newView,&PanelView::sigReloadCustomComponent,this,&PanelWindow::onLoadCustomComponent);
    PanelViewInfo info;
    info.mp_panelView=newView;
    info.m_viewName=workSpaceName;
    m_viewInfoList.append(info);
    mp_currentViewInfo=&m_viewInfoList.back();
    ui->tabWidget_main->insertTab(idx,newView,workSpaceName);
    ui->tabWidget_main->blockSignals(true);
    ui->tabWidget_main->setCurrentIndex(idx);
    ui->tabWidget_main->blockSignals(false);
}

bool PanelWindow::isTheWorkNameExist(const QString &name)
{
    for(auto workName:m_viewInfoList)
    {
        if(workName.m_viewName==name)
        {
            return true;
        }
    }
    return false;
}

void PanelWindow::renameTab()
{
    bool ok = false;
    PanelViewInfo *pressedViewInfo{nullptr};
    auto pressedTabText{ui->tabWidget_main->tabText(m_tabPressedIndex)};
    for(auto &viewInfo:m_viewInfoList)
    {
        if(pressedTabText==viewInfo.mp_panelView->windowTitle())
        {
            pressedViewInfo=&viewInfo;
            break;
        }
    }
    bool isTheNameExist{false};
    QString name;
    do{
        isTheNameExist=false;
        name = AppInputDialog::getText(this,
                                       tr("Rename Panel"),
                                       tr("Please enter a new name of the Panel."),
                                       ui->tabWidget_main->tabText(m_tabPressedIndex),
                                       &ok);
        if(!ok||name==ui->tabWidget_main->tabText(m_tabPressedIndex))
        {
            return;
        }

        for(auto const &item:m_viewInfoList)
        {
            if(item.m_viewName==name)
            {
                isTheNameExist=true;
                QMessageBox::information(this,tr("Information"),tr("There are already a same name exists."));
                break;
            }
        }
    }while (isTheNameExist) ;
    ui->tabWidget_main->setTabText(m_tabPressedIndex,name);
    pressedViewInfo->mp_panelView->setWindowTitle(name);
    pressedViewInfo->m_viewName=name;
}

void PanelWindow::deleteTab()
{
    auto toBeDeletedViewName{ui->tabWidget_main->widget(m_tabPressedIndex)->windowTitle()};
    deleteTabWidgetPage(m_tabPressedIndex,toBeDeletedViewName);
}

void PanelWindow::deleteTabWidgetPage(int index, const QString &toBeDeletedViewName)
{
    PanelViewInfo *tobeDeleted{nullptr};
    for(auto &item:m_viewInfoList)
    {
        if(item.m_viewName==toBeDeletedViewName)
        {
            tobeDeleted=&item;
            break;
        }
    }
    if(nullptr==tobeDeleted)
    {
        sawarn<<tr("View %1 not exist.").arg(toBeDeletedViewName);
        return;
    }
    ui->tabWidget_main->removeTab(index);
    tobeDeleted->mp_panelView->deleteLater();
    m_viewInfoList.removeAll(*tobeDeleted);
}

void PanelWindow::onLoadCustomComponent()
{
    sm_componentNameList.clear();
    for(auto &item:ui->treeWidget->topLevelItem(2)->takeChildren())
    {
        delete item;
    }
    const QString fileName = QDir::homePath() + Constants::APP_CONFIG_PATH+Constants::CONFIG_FILENAME;
    QSettings settings{fileName,QSettings::IniFormat};
    sm_componentNameList=settings.value("panelComponentList","").toStringList();
    sm_componentNameList.removeAll("");//去掉空字符串
    if(sm_componentNameList.length()==0)
    {
        return;
    }
    for(auto const &componentName:sm_componentNameList)
    {
        settings.beginGroup(componentName);
        ItemType componentType{ItemType::ProgressBar};
        componentType=(ItemType)settings.value("itemType").toInt();
        settings.endGroup();
        addCustomComponent(componentName,componentType);
    }
    auto itemWidth=ui->treeWidget->width();
    auto itemHeight=30;
    for(int i=0;i!=ui->treeWidget->topLevelItem(2)->childCount();++i)
    {
        ui->treeWidget->topLevelItem(2)->child(i)->setSizeHint(0,QSize(itemWidth,itemHeight));
    }
}

void PanelWindow::onRunActTriggered()
{

}

void PanelWindow::onLoadActTriggered()
{

}


void PanelWindow::on_action_Start_triggered()
{
    if(!m_isUserMode&&!m_running)
    {
        ui->action_userMode->trigger();
    }
    m_running = !m_running;
    if(m_running)
    {
        startFunc();
        ui->tabWidget_main->setTabsClosable(false);
        ui->action_Start->setToolTip("Stop");
        ui->action_Start->setIcon(QIcon(":/resource/images/allused/stop.png"));
    }
    else
    {
        stopFunc();
        ui->action_Start->setToolTip("Start");
        ui->action_Start->setIcon(QIcon(":/resource/images/allused/start.png"));
    }
    setRunningMode(m_running);
}

void PanelWindow::on_action_Save_triggered()
{

}

void PanelWindow::on_action_hide_toggled(bool arg1)
{
    if(arg1)
    {
        ui->dockWidget->hide();
        ui->action_hide->setToolTip("Show Toolbox");
        ui->action_hide->setIcon(QIcon(":/resource/monitorpage/show.png"));
        ui->action_hide->setChecked(arg1);
    }
    else
    {
        ui->dockWidget->show();
        ui->action_hide->setToolTip("Hide Toolbox");
        ui->action_hide->setIcon(QIcon(":/resource/images/monitorpage/hide.png"));
        ui->action_hide->setChecked(arg1);
    }
}

void PanelWindow::StopchangePicture()
{
    if(m_running)
        on_action_Start_triggered();
}

void PanelWindow::setRunningMode(const bool mode)
{
    for(auto &viewInfo:m_viewInfoList)
    {
        for(auto item:viewInfo.mp_panelView->getAllModule())
        {
            item->setRunningMode(mode);
        }
    }
}

void PanelWindow::setUserMode(const bool mode)
{
    for(auto &viewInfo:m_viewInfoList)
    {
        for(auto item:viewInfo.mp_panelView->getAllModule())
        {
            item->setUserMode(mode);
        }
        viewInfo.mp_panelView->setAcceptDrops(!mode);
        viewInfo.mp_panelView->setUserModeEnabled(mode);
    }
}

void PanelWindow::on_actiontest_triggered()
{
    auto visible{mp_currentViewInfo->mp_panelView->sendDataWidgetIsVisible()};
    if(visible)
    {
        ui->actiontest->setToolTip("Show Messages");
        mp_currentViewInfo->mp_panelView->showDataSending(false);
    }
    else
    {
        ui->actiontest->setToolTip("Hide Messages");
        mp_currentViewInfo->mp_panelView->showDataSending(true);
    }
}

void PanelWindow::onTabCustomContextMenuRequested(const QPoint &pos)
{
    m_tabPressedIndex = ui->tabWidget_main->tabBar()->tabAt(pos);
    m_tabMenu->exec(QCursor::pos());
}

bool PanelViewInfo::operator==(const PanelViewInfo &other) const
{
    return this->m_viewName==other.m_viewName;
}

void PanelWindow::on_tabWidget_main_currentChanged(int index)
{
    if(index>=0&&index<m_viewInfoList.length())
    {
        mp_currentViewInfo=&m_viewInfoList[index];
        auto visible{mp_currentViewInfo->mp_panelView->sendDataWidgetIsVisible()};
        if(visible)
        {
            ui->actiontest->setToolTip("Hide Messages");
        }
        else
        {
            ui->actiontest->setToolTip("Show Messages");
        }
    }
}

//void PanelWindow::on_action_userMode_toggled(bool arg1)
//{
//    m_isUserMode=arg1;
//    if(arg1)
//    {
//        ui->action_userMode->setToolTip("Designer Mode");
//    }
//    else
//    {
//        ui->action_userMode->setToolTip("User Mode");
//    }
//    ui->action_userMode->setChecked(arg1);

//    on_action_hide_toggled(arg1);
//    ui->tabWidget_main->setTabsClosable(!arg1);
//    if(!m_running)
//    {
//        setRunningMode(arg1);
//    }
//    mp_addTabButton->setEnabled(!arg1);
//    for(auto &view:m_viewInfoList)
//    {
//        view.mp_panelView->setUserModeEnabled(arg1);
//    }
//}

void PanelWindow::on_treeWidget_customContextMenuRequested(const QPoint &pos)
{
    auto item{ui->treeWidget->itemAt(pos)};
    if(nullptr==item||(0==item->type()))
    {
        return;
    }
    if(item->parent()!=ui->treeWidget->topLevelItem(2))
    {
        return;
    }
    QMenu menu;
    menu.addAction(tr("Delete"),[&](){
        const QString fileName = QDir::homePath() + Constants::APP_CONFIG_PATH+Constants::CONFIG_FILENAME;
        QSettings settings{fileName,QSettings::IniFormat};
        sm_componentNameList=settings.value("panelComponentList","").toStringList();
        if(sm_componentNameList.length()>0)
        {
            sm_componentNameList.removeAll(item->text(0));
        }
        settings.setValue("panelComponentList",sm_componentNameList);
        settings.remove(item->text(0));
        ui->treeWidget->topLevelItem(2)->removeChild(item);
        delete item;
    });
    menu.exec(QCursor::pos());
}


void PanelWindow::on_action_userMode_triggered()
{
    m_isUserMode=!m_isUserMode;
    if(!m_isUserMode&&m_running)
    {
        ui->action_Start->trigger();
        //m_isUserMode=true;
    }
    if(m_isUserMode)
    {
        ui->action_userMode->setToolTip("Designer Mode");
        ui->action_userMode->setIcon(QIcon{":/resource/images/panelIcon/designerMode.svg"});
    }
    else
    {
        ui->action_userMode->setToolTip("User Mode");
        ui->action_userMode->setIcon(QIcon{":/resource/images/panelIcon/disableDesignerMode.svg"});

    }
    ui->tabWidget_main->setTabsClosable(!m_isUserMode);
    on_action_hide_toggled(m_isUserMode);
    mp_addTabButton->setEnabled(!m_isUserMode);
    setUserMode(m_isUserMode);
}

void PanelWindow::on_actionSystem_Variable_triggered()
{
    if(nullptr==m_sysVarTableDialog)
    {
        m_sysVarTableDialog=new SysVarTableDialog{this};
        connect(m_sysVarTableDialog,&SysVarTableDialog::destroyed,this,[&](){m_sysVarTableDialog=nullptr;});
    }
    m_sysVarTableDialog->exec();
}

