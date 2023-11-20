#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QDebug>
#include <QButtonGroup>

#include "projectobject.h"
#include "monitorpage.h"
#include "simulationpage.h"
#include "diagnosispage.h"
#include "logviewwidget.h"
#include "tracepage.h"
#include "graphicpage.h"
#include "datawindow.h"
#include "sendcanmsgwidget.h"
#include "replaycanwidget.h"
#include "paneldialog.h"
#include "simulationpage.h"
#include "busloadpage.h"
#include "canreceivethread.h"
#include "canobject.h"
#include "connobject.h"

#include "wizbus_basic.h"
#include "wizbus_basic_c++.h"
#include <QMdiArea>

#include <QInputDialog>
#include <QTabBar>
#include <QMap>
#include "qtmaterialflatbutton.h"


Myproxystyle::Myproxystyle():QProxyStyle(QStyleFactory::create("Fusion"))
{

}

void Myproxystyle::drawComplexControl(QStyle::ComplexControl cc,const QStyleOptionComplex *opt,QPainter *p, const QWidget *w) const
{

    if(cc == QStyle::CC_TitleBar)
    {
        const QStyleOptionTitleBar* styleOpt = qstyleoption_cast<const QStyleOptionTitleBar*>(opt);
        QStyleOptionTitleBar editOpt = *styleOpt;
        QPixmap ico = QPixmap(3,3);
        ico.fill(QColor("transparent"));
        editOpt.icon = QIcon(ico);
        //取出自定义属性值
        QColor newColor = QColor(w->property("_titleBackColor").toString());
        //窗口激活中
        editOpt.palette.setBrush(QPalette::Active,QPalette::Highlight,QBrush(QColor("#D3D3D3")));//newColor
        //按钮背景颜色
        editOpt.palette.setBrush(QPalette::Active,QPalette::Button,QBrush(QColor("#D3D3D3")));
        editOpt.palette.setBrush(QPalette::Active,QPalette::Base,QBrush(QColor("transparent")));
        editOpt.titleBarFlags.setFlag(Qt::FramelessWindowHint,true);
        editOpt.text = "shebei";


        return QProxyStyle::drawComplexControl(cc,&editOpt,p,w);


    }
//    QProxyStyle::drawComplexControl(cc,opt,p,w);
    if(cc == CC_ToolButton)
    {
        const QStyleOptionToolButton * styleOptionToolButton = qstyleoption_cast<const QStyleOptionToolButton *>(opt);

        QStyleOptionToolButton OptionToolButton = *styleOptionToolButton;
        OptionToolButton.features = QStyleOptionToolButton::MenuButtonPopup;//None
        OptionToolButton.arrowType = Qt::NoArrow;
        OptionToolButton.toolButtonStyle = Qt::ToolButtonTextBesideIcon;//文字在图标后面

        QFont f;
        f.setFamily("等线");
        f.setPointSizeF(9);
        OptionToolButton.font = f;
        OptionToolButton.iconSize = QSize(10,10);//图标大小
        p->drawText(OptionToolButton.rect,OptionToolButton.text);
        return QProxyStyle::drawComplexControl(cc, &OptionToolButton, p, w);

    }
}

void initToolBtn(QToolButton *btn,QMenu **menu,QWidget *w, const char *member)
{
    *menu = new QMenu(w);
    QAction *act = new QAction(btn->text(),*menu);

    btn->setPopupMode(QToolButton::MenuButtonPopup);
//    btn->setToolButtonStyle(Qt::ToolButtonTextBesideIcon);
    btn->setToolButtonStyle(Qt::ToolButtonTextUnderIcon);

    btn->setDefaultAction(act);

    QObject::connect(act,SIGNAL(triggered(bool)),w,member);
}

template <typename T>
QMdiSubWindow *MainWindow::createWorkWidnow(QWidget *parent,MyMdiArea *area,QMenu *menu,QToolButton *btn,QString defaultText)
{
    QString name = QInputDialog::getText(parent,"Input Dialog","Please input Window name",QLineEdit::Normal,defaultText);
    if(name.isEmpty()) return nullptr;

    QMdiSubWindow *sub = new QMdiSubWindow(dynamic_cast<MyMdiArea *>(ui->tabWidget->currentWidget()));
//    sub->setWindowIcon( QIcon(QPixmap(1,1)));

//    sub->setStyleSheet( "QMdiSubWindow { border: 1px solid #000000;}");//background: transparent ;
               //"QMdiSubWindow:title { background-color: #ff00aa ;}" );//"width: 5px;// border: 1px solid #000000;

//    sub->setWindowFlags(Qt::Window |Qt::CustomizeWindowHint |  Qt::WindowSystemMenuHint| Qt::WindowMinimizeButtonHint|Qt::WindowMaximizeButtonHint|Qt::WindowCloseButtonHint);
//    sub->setStyleSheet("QMdiSubWindow:title{background: rgb(0, 255, 255) ; border:1px solid #000000;color:red;}"
//                       "QPushButton#WindowCloseButton{background:#ff625f;border-radius:10px;}"
//                                   "QPushButton#WindowCloseButton:hover{background:#eb4845;}"
//                       "QMdiSubWindow{border: 2px solid green;}"
//                       );
    sub->setStyle(new Myproxystyle);
    /*border: 1px solid #FFFFFF*/

    T *subwidget = new T;
    sub->setWidget(subwidget);
//    area->addSubWindow(sub);
    sub->resize(1000,700);
    sub->show();
    sub->widget()->show();

    auto mdi=dynamic_cast<MyMdiArea*>(ui->tabWidget->currentWidget());

    if(!mdi->subWidgetList.contains(sub))
    {
        mdi->subWidgetList.append(sub);
        mdi->m_funcitonsession.append(subwidget);
    }


    QMenu *m_actmenu=new QMenu(name);
    QAction *option = new QAction(name,menu);
    menu->addAction(option);
    option->setMenu(m_actmenu);

    m_actmenu->addAction(name,[=]()
    {
        auto temp_mdi = dynamic_cast<MyMdiArea*>(ui->tabWidget->currentWidget());
        if (dynamic_cast<MyMdiArea *>(sub->mdiArea()) != temp_mdi)
        {
            temp_mdi->addSubWindow(sub);
            temp_mdi->activeSubWindow();
            sub->show();
            sub->widget()->show();
        }
        else
        {
            sub->show();
            sub->widget()->show();
        }
        if(!temp_mdi->subWidgetList.contains(sub))
        {
            temp_mdi->subWidgetList.append(sub);
            temp_mdi->m_funcitonsession.append(subwidget);
        }
    });
    m_actmenu->addAction("delete",[=]()
    {
        for (int i = 0;i<ui->tabWidget->count();i++)
        {
            auto mdi=dynamic_cast<MyMdiArea*>(ui->tabWidget->widget(i));
            if(mdi->m_funcitonsession.contains(subwidget))
            {
                mdi->removeSubWindow(sub);
                mdi->subWidgetList.removeOne(sub);
                mdi->m_funcitonsession.removeOne(subwidget);
            }
        }
        delete subwidget;
        delete sub;
        menu->removeAction(option);
    });

    btn->setMenu(menu);

    sub->move(0,0);
    sub->show();
    return sub;
}

extern int m_udsResult;
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    //初始化左部按钮组
    m_leftBtnGroup = new QButtonGroup(this);
    m_leftBtnGroup->addButton(ui->configureBtn,0);
    m_leftBtnGroup->addButton(ui->monitorBtn,1);
    m_leftBtnGroup->addButton(ui->simulationBtn,2);
    m_leftBtnGroup->addButton(ui->diagnosisBtn,3);
    m_leftBtnGroup->addButton(ui->dataBtn,4);
    connect(m_leftBtnGroup,QOverload<int>::of(&QButtonGroup::buttonClicked),this,&MainWindow::onLeftBtnsClicked);

    ui->traceWBtn->setStyle(new Myproxystyle);
    ui->graphicWBtn->setStyle(new Myproxystyle);
    ui->dataWBtn->setStyle(new Myproxystyle);
    ui->busloadWBtn->setStyle(new Myproxystyle);
    ui->logviewWBtn->setStyle(new Myproxystyle);
    ui->m_diagbtn->setStyle(new Myproxystyle);
    ui->m_pythonbtn->setStyle(new Myproxystyle);
    ui->ecuWBtn->setStyle(new Myproxystyle);
    ui->sendMsgWBtn->setStyle(new Myproxystyle);
    ui->replayWBtn->setStyle(new Myproxystyle);
    ui->panelWBtn->setStyle(new Myproxystyle);
    ui->m_pythonbtn->setStyle(new Myproxystyle);
    QToolButton *mtemp = new QToolButton();
    mtemp->setStyle(new Myproxystyle);
    mtemp->setToolButtonStyle(Qt::ToolButtonTextUnderIcon);

    m_windowgroup = new QButtonGroup(this);
    m_windowgroup->addButton(ui->cascadeSubWindow,0);
    m_windowgroup->addButton(ui->tileSubWindow,1);

//    background-color: qlineargradient(x1: 0, y1: 0, x2: 0, y2: 1,\
//    stop: 0 #f6f7fa, stop: 1 #dadbde);
//    ui->canWBtn->setStyleSheet(
//                               "QToolButton :hover{ background-color: #a1a3a6;}"
//                               );
//                               "/* all types of tool button */\
//                                border: 1px solid #ffffff;\
//                                border-radius: 3px;}\
//                                QToolButton::menu-button {\
//                                border: 1px solid #ffffff;\
//                                border-top-right-radius: 6px;\
//                                border-bottom-right-radius: 6px;\
//                                }\
//                                QToolButton::menu-arrow:open {\
//                                top: 1px; left: 1px; /* shift it a bit */\
//                                }");
    ui->projectStartBtn->setStyleSheet("QPushButton{border: 0px solid #ffffff;border-width:0px;}");
    ui->projectStartBtn->setIcon(QIcon(":/resource/mainwindow/start.png"));
    ui->projectStopBtn->setStyleSheet("QPushButton{border: 0px solid #ffffff;border-width:0px;}");
    ui->projectStopBtn->setIcon(QIcon(":/resource/mainwindow/stop.png"));
    //    ui->configureBtn->setBackgroundColor(QColor(39,81,76));
//    ui->configureBtn->setBackgroundMode(Qt::BGMode::OpaqueMode);
    ui->configureBtn->setForegroundColor(QColor(28,28,28));
    ui->configureBtn->setOverlayColor(QColor(238,180,34));
    ui->configureBtn->setBackgroundColor(QColor(238,180,34));
    ui->monitorBtn->setForegroundColor(QColor(28,28,28));
    ui->monitorBtn->setOverlayColor(QColor(238,180,34));
    ui->monitorBtn->setBackgroundColor(QColor(238,180,34));
    ui->simulationBtn->setForegroundColor(QColor(28,28,28));
    ui->simulationBtn->setOverlayColor(QColor(238,180,34));
    ui->simulationBtn->setBackgroundColor(QColor(238,180,34));
    ui->diagnosisBtn->setForegroundColor(QColor(28,28,28));
    ui->diagnosisBtn->setOverlayColor(QColor(238,180,34));
    ui->diagnosisBtn->setBackgroundColor(QColor(238,180,34));
    ui->dataBtn->setForegroundColor(QColor(28,28,28));
    ui->dataBtn->setOverlayColor(QColor(238,180,34));
    ui->dataBtn->setBackgroundColor(QColor(238,180,34));



//    ui->configureBtn->setIcon(QIcon(":/resource/mainwindow/project.png"));
//    ui->monitorBtn->setIcon(QIcon(":/resource/mainwindow/trace.png"));
//    ui->simulationBtn->setIcon(QIcon(":/resource/mainwindow/simulation.png"));
//    ui->diagnosisBtn->setIcon(QIcon(":/resource/mainwindow/diagnose.png"));
//    ui->dataBtn->setIcon(QIcon(":/resource/mainwindow/python.png"));


    ui->configureBtn->setTextAlignment(Qt::AlignLeft);
    ui->monitorBtn->setTextAlignment(Qt::AlignLeft);
    ui->simulationBtn->setTextAlignment(Qt::AlignLeft);
    ui->diagnosisBtn->setTextAlignment(Qt::AlignLeft);
    ui->dataBtn->setTextAlignment(Qt::AlignLeft);

    QFont font;
    font.setFamily("等线");
    font.setPointSize(9);
    ui->configureBtn->setFont(font);
    ui->monitorBtn->setFont(font);
    ui->simulationBtn->setFont(font);
    ui->diagnosisBtn->setFont(font);
    ui->dataBtn->setFont(font);


    ui->cascadeSubWindow->setForegroundColor(QColor(28,28,28));
    ui->cascadeSubWindow->setOverlayColor(QColor(238,180,34));
    ui->cascadeSubWindow->setBackgroundColor(QColor(238,180,34));
    ui->tileSubWindow->setForegroundColor(QColor(28,28,28));
    ui->tileSubWindow->setOverlayColor(QColor(238,180,34));
    ui->tileSubWindow->setBackgroundColor(QColor(238,180,34));
    ui->m_devbtn->setForegroundColor(QColor(28,28,28));
    ui->m_devbtn->setOverlayColor(QColor(238,180,34));
    ui->m_devbtn->setBackgroundColor(QColor(238,180,34));
    ui->mapping->setForegroundColor(QColor(28,28,28));
    ui->mapping->setOverlayColor(QColor(238,180,34));
    ui->mapping->setBackgroundColor(QColor(238,180,34));
    ui->loaddatabase->setForegroundColor(QColor(28,28,28));
    ui->loaddatabase->setOverlayColor(QColor(238,180,34));
    ui->loaddatabase->setBackgroundColor(QColor(238,180,34));
    ui->m_interface->setForegroundColor(QColor(28,28,28));
    ui->m_interface->setOverlayColor(QColor(238,180,34));
    ui->m_interface->setBackgroundColor(QColor(238,180,34));

    ui->cascadeSubWindow->setIcon(QIcon(":/resource/mainwindow/cascades.png"));
    ui->tileSubWindow->setIcon(QIcon(":/resource/mainwindow/tiled.png"));
    ui->m_devbtn->setIcon(QIcon(":/resource/mainwindow/setting.png"));
    ui->mapping->setIcon(QIcon(":/resource/mainwindow/mapping.png"));
    ui->loaddatabase->setIcon(QIcon(":/resource/mainwindow/database.png"));
    ui->m_interface->setIcon(QIcon(":/resource/mainwindow/interface.png"));


    ui->cascadeSubWindow->setTextAlignment(Qt::AlignLeft);
    ui->tileSubWindow->setTextAlignment(Qt::AlignLeft);
    ui->m_devbtn->setTextAlignment(Qt::AlignLeft);
    ui->mapping->setTextAlignment(Qt::AlignLeft);
    ui->loaddatabase->setTextAlignment(Qt::AlignLeft);
    ui->m_interface->setTextAlignment(Qt::AlignLeft);

    QFont font1;
    font.setFamily("等线");
    font.setPointSize(9);
    ui->cascadeSubWindow->setFont(font1);
    ui->tileSubWindow->setFont(font1);
    ui->m_devbtn->setFont(font1);
    ui->mapping->setFont(font1);
    ui->loaddatabase->setFont(font1);
    ui->m_interface->setFont(font1);

    ui->stackedWidget->setStyleSheet("border-width: 1px;border-style:solid");

    ui->frame->setStyleSheet(".QFrame{border-width: 1px;border-style:solid}");
    ui->frame_2->setStyleSheet(".QFrame{border-width: 1px;border-style:solid}");



//    QColor color(58,41,30);
//    QPalette palette;
//    palette.setBrush(QPalette::Window, color);
//    ui->leftWidget->setPalette(palette);
//    ui->widget->setPalette(palette);

//    ui->leftWidget->setStyleSheet("background-color:#f2e8e0;");
//    ui->widget->setStyleSheet("background-color:#f2e8e0;");
//    ui->centralwidget->setStyleSheet("background-color:#FDF5E6;");
//    ui->leftWidget->show();
//    ui->widget->show();

    //新建诊断按钮
    m_diagMenu=new QMenu(this); //创建弹出式菜单
    QAction *m_diagSetting = new QAction("NewSession",m_diagMenu);

    ui->m_diagbtn->setPopupMode(QToolButton::MenuButtonPopup);
    ui->m_diagbtn->setToolButtonStyle(Qt::ToolButtonTextUnderIcon);
    ui->m_diagbtn->setDefaultAction(m_diagSetting);//关联Action

    connect(m_diagSetting,&QAction::triggered,this,&MainWindow::newDiagsession);

    initToolBtn(ui->traceWBtn,&m_traceMenu,this,SLOT(newTraceWindow()));
    initToolBtn(ui->graphicWBtn,&m_graphicMenu,this,SLOT(newGraphicWindow()));
    initToolBtn(ui->dataWBtn,&m_dataMenu,this,SLOT(newDataWindow()));
    initToolBtn(ui->busloadWBtn,&m_busLoadMenu,this,SLOT(newBusLoadWindow()));
    initToolBtn(ui->logviewWBtn,&m_logViewMenu,this,SLOT(newLogViewWindow()));
    initToolBtn(ui->ecuWBtn,&m_ecuMenu,this,SLOT(newEcuWindow()));
    initToolBtn(ui->sendMsgWBtn,&m_sendMsgMenu,this,SLOT(newSendMsgWindow()));
    initToolBtn(ui->replayWBtn,&m_replayMenu,this,SLOT(newReplayWindow()));
    initToolBtn(ui->panelWBtn,&m_panelMenu,this,SLOT(newPanelWindow()));

    ui->traceWBtn->setIcon(QIcon(":/resource/mainwindow/List.png"));
    ui->graphicWBtn->setIcon(QIcon(":/resource/mainwindow/graphic.png"));
    ui->dataWBtn->setIcon(QIcon(":/resource/mainwindow/datafill.png"));
    ui->busloadWBtn->setIcon(QIcon(":/resource/mainwindow/bus.png"));
    ui->logviewWBtn->setIcon(QIcon(":/resource/mainwindow/log.png"));


    ui->m_diagbtn->setIcon(QIcon(":/resource/mainwindow/diagsession.png"));

    ui->m_pythonbtn->setIcon(QIcon(":/resource/mainwindow/Python2.png"));
//    ui->m_pythonbtn->setIconSize(QSize(32,32));
////    ui->m_pythonbtn->setToolButtonStyle(Qt::ToolButtonTextUnderIcon);
//    ui->m_pythonbtn->setStyleSheet("QPushButton {background-position:top center; text-align: bottom center;padding:2px}");
    ui->ecuWBtn->setIcon(QIcon(":/resource/mainwindow/ecu.png"));
    ui->sendMsgWBtn->setIcon(QIcon(":/resource/mainwindow/SMS.png"));
    ui->replayWBtn->setIcon(QIcon(":/resource/mainwindow/replay.png"));
    ui->panelWBtn->setIcon(QIcon(":/resource/mainwindow/panel.png"));

    //ui->canWBtn->setIcon(QIcon(":/resource/mainwindow/sim.png"));

    QFont font2;
    font.setFamily("等线");
    font.setPointSize(9);
    ui->traceWBtn->setFont(font2);
    ui->graphicWBtn->setFont(font2);
    ui->dataWBtn->setFont(font2);
    ui->busloadWBtn->setFont(font2);
    ui->logviewWBtn->setFont(font2);
    //ui->canWBtn->setFont(font2);


    m_mdiArea = new MyMdiArea();
    m_mdiArea->setBackground(Qt::NoBrush);
//    m_mdiArea->setStyleSheet("background-color:#EEE5DE;");
    ui->tabWidget->addTab(m_mdiArea,"default");
    ui->tabWidget->setStyleSheet(".QTabWidget::pane{border: 1px solid black;}");
    ui->tabWidget->currentWidget()->setStyleSheet(".QTabWidget{background-color:#FFFAFA;}");

    ui->tabWidget->tabBar()->setContextMenuPolicy(Qt::CustomContextMenu);

    m_menu = new QMenu(this);
//    QAction *m_actionAdd = new QAction("添加",m_menu);
//    connect(m_actionAdd,&QAction::triggered,this,&MainWindow::slotAdd);
    QAction *m_actionDel = new QAction("Delete",m_menu);
    connect(m_actionDel,&QAction::triggered,this,&MainWindow::slotDel);
//    m_menu->addAction(m_actionAdd);
    m_menu->addAction(m_actionDel);
    connect(ui->tabWidget->tabBar(),&QTabBar::customContextMenuRequested,this,&MainWindow::slotPopMenu);


//    ui->tabWidget->widget(0)->hide();
//    ui->tabWidget->widget(0)->findChi


//    m_mdiArea1 = new MyMdiArea();
//    ui->tabWidget->addTab(m_mdiArea1,"default");
    m_addPagebtn = new QtMaterialFlatButton(tr("+ NewPage"), this);
    QFont font3;
    font3.setFamily("等线");
    font3.setPointSize(8);
    m_addPagebtn->setFont(font3);
    m_addPagebtn->setFixedSize(90,28);

    m_addPagebtn->setStyleSheet("background-color:#efcdd0");
    ui->tabWidget->setCornerWidget(m_addPagebtn,Qt::BottomLeftCorner);
    connect(m_addPagebtn,SIGNAL(clicked()),this,SLOT(on_m_addPagebtn_clicked()));
    connect(ui->tabWidget, &QTabWidget::tabBarClicked, this, [=](int index)
        {
            ui->tabWidget->setCurrentIndex(index);
        });

    connect(ui->tabWidget, &QTabWidget::currentChanged, this, [=](int index)
        {
//            ui->tabWidget->setCurrentIndex(index);
//            auto mdi=dynamic_cast<MyMdiArea*>(ui->tabWidget->widget(0));
//            mdi->addSubWindow(dynamic_cast<QMdiSubWindow*>(mdi->subWidgetList[0]));
//                m_mdiwindow->setParent(mdi);
//            dynamic_cast<QMdiSubWindow*>(m_mdiwindow)->setWidget(mdi->m_funcitonsession[0]);
//            i +=1;
//            m_mdiwindow->show();
//            dynamic_cast<QMdiSubWindow*>(m_mdiwindow)->widget()->show();
//            mdi->activeSubWindow();
            auto mdi=dynamic_cast<MyMdiArea*>(ui->tabWidget->currentWidget());

            int i = 0;
            mdi->closeAllSubWindows();
            foreach (auto m_mdiwindow, mdi->subWidgetList)
            {
//                auto newmdiwindow = m_mdiwindow;
//                auto newmdiwindow = new QMdiSubWindow(dynamic_cast<MyMdiArea *>(ui->tabWidget->currentWidget()));
//                mdi->subWidgetList.replace(i,newmdiwindow);
//                m_mdiwindow->setParent(mdi);
//                m_mdiwindow = mdi->subWidgetList[i];


                mdi->addSubWindow(dynamic_cast<QMdiSubWindow*>(m_mdiwindow));
//                m_mdiwindow->setParent(mdi);
                dynamic_cast<QMdiSubWindow*>(m_mdiwindow)->setWidget(mdi->m_funcitonsession[i]);
                i +=1;
                m_mdiwindow->show();
                dynamic_cast<QMdiSubWindow*>(m_mdiwindow)->widget()->show();
                mdi->activeSubWindow();
//                mdi->removeSubWindow(m_mdiwindow);
//                mdi->m_funcitonsession[i] = newmdiwindow;
//                delete m_mdiwindow;
//                QList<QWidget*> mm = mdi->subWidgetList;
            }
////            ui->tabWidget->setTabEnabled(0,true);
//            ui->tabWidget->setCurrentIndex(0);
////            ui->tabWidget->setTabEnabled(0,false);
//            ui->tabWidget->setCurrentIndex(index);

        });

//    connect(dynamic_cast<MyMdiArea*>(ui->tabWidget->currentWidget()),&MyMdiArea::subWindowActivated,this,[=](QMdiSubWindow* m_mdiwindow)
//        {
////            auto mdi=dynamic_cast<MyMdiArea*>(ui->tabWidget->currentWidget());
////            auto m_mdiwindow = dynamic_cast<QMdiSubWindow*> (mdi->activeSubWindow());
//            if (!dynamic_cast<MyMdiArea*>(ui->tabWidget->currentWidget())->subWindowList().isEmpty()&&m_mdiwindow!=nullptr)
//            {
//                Qt::WindowFlags m_flags = windowFlags();
//                m_mdiwindow->setWindowFlags(m_flags | Qt::WindowStaysOnTopHint);
//                m_mdiwindow->show();
//                dynamic_cast<QMdiSubWindow*>(m_mdiwindow)->widget()->show();
//            }

//        });


//    ui->tabWidget->setStyleSheet("QTabWidget:pane{ \
//                           border: 1px solid red; top: -1px;background-color:grey;}\
//                           QTabBar::tab{height:22px; background-color:grey; margin-right: 2px; margin-bottom:-2px;}\
//                           QTabBar::tab:selected{border:1px solid red;border-bottom-color: none;}\
//                           QTabBar::tab:!selected{border-bottom: 3px solid red;}\
//                           ");


    //样式表，设置tab宽度间
    ui->tabWidget->tabBar()->setStyleSheet(
                                           "QTabBar::tab { color: black; "
                                           "font-family:等线;"
                                           "font-size:8pt;"
                                           "background-color: #EEE5DE;"
                                           "height: 28px; width: 90px; "
                                           "border:1px solid #333333;"
                                           "border-radius:5px;"
                                           " margin-right: 1px; }");
    ui->tabWidget->tabBar()->setMovable(true);
    ui->tabWidget->setTabShape(QTabWidget::Triangular);

    //增加默认页，否则界面有拖影
    QWidget *tempw = new QWidget;
    QMdiSubWindow *tempsub = m_mdiArea->addSubWindow(tempw);
//    auto mdi=dynamic_cast<MyMdiArea*>(ui->tabWidget->currentWidget());
//    if(!mdi->subWidgetList.contains(tempsub))
//    {
//        mdi->subWidgetList.append(tempsub);
//        mdi->m_funcitonsession.append(tempsub);
//    }
    tempsub->show();// 可删除
    tempsub->hide();

    ui->stackedWidget->setCurrentIndex(0);


    //开启接收数据的线程
    m_canRecvThread = new CanReceiveThread(this);
    m_canRecvThread->start(QThread::HighPriority);
    connect(m_canRecvThread,&CanReceiveThread::recvNewMsg,&AppSingleton<CanObject>::instance(),&CanObject::onRecvNewMsg,Qt::QueuedConnection);
    ui->stackedWidget->setCurrentIndex(0);

    ProjectObject &obj = AppSingleton<ProjectObject>::instance();
    connect(&obj,&ProjectObject::canNumChange,this,&MainWindow::getCANnum);
//    ui->tabWidget->setTabsClosable(true);
//    connect(ui->tabWidget, SIGNAL(tabCloseRequested(int)), this, SLOT(closeTab(int)));

//    QObject::connect(dynamic_cast<MyMdiArea *>(ui->tabWidget->currentWidget()), &MyMdiArea::subWindowActivated, this, &MainWindow::subWindowAct);
//    QWidgetAction *myAction = new QWidgetAction(this);
//    myAction->setText("My Action");
//    QMenu *pmenu = new QMenu(this);
//    QAction *qq = new QAction("1",this);
//    pmenu->addAction(qq);
//    myAction->setMenu(pmenu);
//    myAction->setDefaultWidget(ui->pushButton);


//    connect(ui->pushButton,&QPushButton::clicked,this,&MainWindow::showCustomMenu);
//    m_pMyMenu=new QMenu(this);
//    QWidgetAction *m_pShowWidgetAction=new QWidgetAction(this);

//    QWidget *widget=new QWidget(this);
//    QPushButton *push = new QPushButton("xinjian",widget);
//    QPushButton *push1 = new QPushButton(widget);
//    widget->setFixedSize(400,350);
//    m_pShowWidgetAction->setDefaultWidget(widget);
//    m_pMyMenu->addAction(m_pShowWidgetAction);
//    auto m_diag = new DiagnosticWindow("tempName",cannums);
//    QAction *ac = new QAction("this",m_diag);
//    m_pMyMenu->addAction("111",ac);
//    QtMaterialFlatButton *mop = ui->pushButton;
//    QMenu *mm = new QMenu();
//    QAction *aa = new QAction();
//    mm->addAction(aa);
//    mop->setMenu(mm);


    //实例化ConnObject
    AppSingleton<ConnObject>::instance();

    //初始化interfacepage并设置默认接口数量
    interfacepage = new InterfacePage(this);
    interfacepage->setModal(false);
    interfacepage->resize(400,300);
    interfacepage->setChannelNum(Channel::CanChannel,2);
}

void MainWindow::showCustomMenu()
{
    //Q_UNUSED(pos);
    QWidget *pWindow = this->window();
    int x=pWindow->geometry().x()+this->geometry().x();
    int y=pWindow->geometry().y()+this->height()+3;
    QPoint pos(x,y);
    m_pMyMenu->exec(pos);
}


void MainWindow::slotDel()
{
    if (ui->tabWidget->currentIndex() != 0)
    {
        ui->tabWidget->removeTab(ui->tabWidget->currentIndex());
    }
}

void MainWindow::slotPopMenu(const QPoint &pos)
{
    m_menu->exec(mapFromGlobal(QCursor::pos()));
}
//void MainWindow::subWindowAct(QMdiSubWindow* subWindow)
//{
//    if (subWindow)
//    {
//        subWindow->activateWindow();
////        dynamic_cast<MyMdiArea *>(ui->tabWidget->currentWidget())->setActiveSubWindow(subWindow);

////        dynamic_cast<MyMdiArea *>(ui->tabWidget->currentWidget())->setViewMode(QMdiArea::SubWindowView);

//        subWindow->setWindowFlags(dynamic_cast<QMdiSubWindow *>(subWindow)->windowFlags()| Qt::Dialog);
////        subWindow->showNormal();
//        int a = QMdiArea::ActivationHistoryOrder;
//    }
//}
void MainWindow::closeTab(const int& index)
{
    if (index == -1 || index == 0) {
        return;
    }

    QWidget* tabItem = ui->tabWidget->widget(index);
    // Removes the tab at position index from this stack of widgets.
    // The page widget itself is not deleted.
    ui->tabWidget->removeTab(index);//会内存泄露 删除页面   移除subwindow

//    delete(tabItem);
//    tabItem = nullptr;
}

MainWindow::~MainWindow()
{
    delete ui;
    if(m_canRecvThread)
    {
        m_canRecvThread->stopReceive();
        m_canRecvThread->wait();
    }
}

void MainWindow::on_m_addPagebtn_clicked()
{
    QWidget *tempw = new QWidget;
    MyMdiArea *m_temp= new MyMdiArea();
    QMdiSubWindow *tempsub = m_temp->addSubWindow(tempw);
    tempsub->show();
    tempsub->hide();
    curTabIndex += 1;

//    m_mdiArea = m_temp;

    bool isOK;
    QString tempName = QInputDialog::getText(NULL, "Input Dialog",
                                                "Please input your name",
                                                QLineEdit::Normal,
                                                "your comment",
                                                &isOK,
                                                Qt::WindowFlags(0),
                                                Qt::ImhHiddenText);

    if (!isOK)
    {
        return;
    }
    m_temp->setBackground(Qt::NoBrush);
//    m_mdiArea->setStyleSheet("background-color:#EEE5DE;")
    ui->tabWidget->addTab(m_temp,tempName);
//    m_temp->setStyleSheet("background-color:#EEE5DE;");
    ui->tabWidget->setCurrentIndex(curTabIndex);
    ui->tabWidget->currentWidget()->setStyleSheet("background-color:#FFFAFA;");
//    QFont font3;
//    font3.setFamily("等线");
//    font3.setPointSize(8);
//    QFontMetrics metrics(font3); // 创建字体度量对象
//    int width = metrics.horizontalAdvance(tempName)+30; // 获取字符串的宽度（像素）
//    ui->tabWidget->tabBar()->setStyleSheet("height: 100px; ");
//    ui->tabWidget->tabBar()->setStyleSheet(QString("width: %1px; ").arg(width));
//    ui->tabWidget->tabBar()->setStyleSheet("QTabBar::tab { color: black; "
//                "font:等线;"
//                "font-size:8;"
//                "background-color: #EEE5DE;"
//                "border:1px solid #333333;"
//                "border-radius:5px;"
//                " margin-right: 1px; }"
//                );
}

void MainWindow::onLeftBtnsClicked(int idx)
{
    ui->stackedWidget->setCurrentIndex(idx);
}

void MainWindow::newTraceWindow()
{
    createWorkWidnow<TracePage>(this,m_mdiArea,m_traceMenu,ui->traceWBtn);
}

void MainWindow::newGraphicWindow()
{
    createWorkWidnow<GraphicPage>(this,m_mdiArea,m_graphicMenu,ui->graphicWBtn);
}

void MainWindow::newDataWindow()
{
    createWorkWidnow<DataWindow>(this,m_mdiArea,m_dataMenu,ui->dataWBtn);
}

void MainWindow::newBusLoadWindow()
{
    createWorkWidnow<BusLoadPage>(this,m_mdiArea,m_busLoadMenu,ui->busloadWBtn);
}

void MainWindow::newLogViewWindow()
{
    createWorkWidnow<LogViewWidget>(this,m_mdiArea,m_logViewMenu,ui->logviewWBtn);
}

void MainWindow::newEcuWindow()
{
    createWorkWidnow<SimulationPage>(this,m_mdiArea,m_ecuMenu,ui->ecuWBtn);
}

void MainWindow::newSendMsgWindow()
{
    bool ok = false;
    QString type = QInputDialog::getItem(this,"Title","Bus Type",QStringList()<<"CAN",0,false,&ok);
    if(!ok) return;

    if(type == "CAN")
    {
        createWorkWidnow<SendCanMsgWidget>(this,m_mdiArea,m_sendMsgMenu,ui->sendMsgWBtn,"Send CAN Message");
    }
}

void MainWindow::newReplayWindow()
{
    bool ok = false;
    QString type = QInputDialog::getItem(this,"Title","Bus Type",QStringList()<<"CAN",0,false,&ok);
    if(!ok) return;

    QMdiSubWindow *sub = nullptr;
    if(type == "CAN")
    {
        sub = createWorkWidnow<ReplayCanWidget>(this,m_mdiArea,m_replayMenu,ui->replayWBtn,"Replay CAN Log");
    }
    if(!sub) return;

    sub->setWindowFlags(sub->windowFlags() & ~Qt::WindowMaximizeButtonHint);
    sub->setFixedSize(634,423);
}

void MainWindow::newPanelWindow()
{
    createWorkWidnow<PanelDialog>(this,m_mdiArea,m_panelMenu,ui->panelWBtn);
}

//新建诊断会话
void MainWindow::newDiagsession()
{
    bool isOK;
    QString tempName = QInputDialog::getText(NULL, "Input Dialog",
                                                "Please input your name",
                                                QLineEdit::Normal,
                                                "your comment",
                                                &isOK,
                                                Qt::WindowFlags(0),
                                                Qt::ImhHiddenText);

    if (!isOK)
    {
        return;
    }
    m_diagNameNum +=1;

    auto m_mdiwindow = new QMdiSubWindow(dynamic_cast<MyMdiArea *>(ui->tabWidget->currentWidget()));
//    m_mdiwindow->setWindowIcon( QIcon(QPixmap(1,1)) );
    m_mdiwindow->setParent(dynamic_cast<MyMdiArea *>(ui->tabWidget->currentWidget()));
    m_mdiwindow->setStyle(new Myproxystyle);
    auto m_diag = new DiagnosticWindow(tempName,cannums);
    connect(m_diag,&DiagnosticWindow::destroyed,this,[](){
        qDebug()<<"m_diag";
    });

    QString nname = "CAN3" ;
    wb_uint16_t m_len =1000;
    wbOpenChannel((wb_int8_t*)nname.toLatin1().data(),m_len);
//    connect(m_diag,&DiagnosticWindow::updaterecdata,m_diag,&DiagnosticWindow::updateline,Qt::QueuedConnection);
    m_udsResult = wbSetDoCanRecvDataCallBackObj((const wb_int8_t *)nname.toLatin1().data(),std::bind(&DiagnosticWindow::updatedata,m_diag,std::placeholders::_1,std::placeholders::_2));

    m_mdiwindow->setWidget(m_diag);

    m_mdiwindow->resize(1000,700);

    m_mdiwindow->show();



    auto mdi=dynamic_cast<MyMdiArea*>(ui->tabWidget->currentWidget());
    if(!mdi->subWidgetList.contains(m_mdiwindow))
    {
        mdi->subWidgetList.append(m_mdiwindow);
        mdi->m_funcitonsession.append(m_diag);
    }

    QMenu *m_actmenu=new QMenu(tempName);
    QAction *option = new QAction(tempName,m_diagMenu);
    m_diagMenu->addAction(option);
    option->setMenu(m_actmenu);

    m_actmenu->addAction(tempName,[=]()
    {
        auto temp_mdi = dynamic_cast<MyMdiArea *>(ui->tabWidget->currentWidget());

        if (dynamic_cast<MyMdiArea *>(m_mdiwindow->mdiArea()) != temp_mdi)
        {
//            m_mdiwindow->mdiArea()->removeSubWindow(m_mdiwindow);

//            m_mdiwindow->setParent(temp_mdi);
            m_mdiwindow->setWidget(m_diag);
            temp_mdi->addSubWindow(m_mdiwindow);
            m_mdiwindow->show();
            m_mdiwindow->widget()->show();
            temp_mdi->activeSubWindow();

        }
        else
        {

//            m_mdiwindow->setWidget(m_diag);
            m_mdiwindow->show();
            m_mdiwindow->widget()->show();

        }
//        auto mdi=static_cast<MyMdiArea*>(ui->tabWidget->currentWidget());

        if(!temp_mdi->m_funcitonsession.contains(m_diag))
        {
            temp_mdi->subWidgetList.append(m_mdiwindow);
            temp_mdi->m_funcitonsession.append(m_diag);
        }

    });
    m_actmenu->addAction("delete",this,[=]()
    {
//        m_mdiwindow->setParent(dynamic_cast<MyMdiArea *>(ui->tabWidget->currentWidget()));


        for (int i = 0;i<ui->tabWidget->count();i++)
        {
            auto mdi=dynamic_cast<MyMdiArea*>(ui->tabWidget->widget(i));
            if(mdi->m_funcitonsession.contains(m_diag))
            {
                mdi->removeSubWindow(m_mdiwindow);
                mdi->subWidgetList.removeOne(m_mdiwindow);
                mdi->m_funcitonsession.removeOne(m_diag);

            }
        }
        //delete m_diag;
        delete m_mdiwindow;
        m_diagMenu->removeAction(option);
    });

    ui->m_diagbtn->setMenu(m_diagMenu); //设置下拉菜单
}


//获取通道数
void MainWindow::getCANnum(int num)
{
    cannums = num;
}

void MainWindow::on_m_devbtn_clicked()
{
    if (m_devConfig == nullptr)
    {

        m_devConfig = new DeviceConfig(this,cannums);
        m_devConfig->setModal(false);
        ProjectObject &obj = AppSingleton<ProjectObject>::instance();
        connect(&obj,&ProjectObject::canNumChange,m_devConfig,&DeviceConfig::onUpdatecanChnList);
        m_devConfig->initAndShow();
    }
    else
    {
        m_devConfig->initAndShow();
    }
    m_devConfig->resize(920,620);
}

void MainWindow::on_m_interface_clicked()
{
    interfacepage->show();
}

void MainWindow::on_mapping_clicked()
{
    if (mappingpage == nullptr)
    {
        mappingpage = new MappingPage(this);
        mappingpage->setModal(false);
        mappingpage->resize(600,300);
    }
    mappingpage->show();
}

void MainWindow::on_loaddatabase_clicked()
{
    if (databasepage == nullptr)
    {
        databasepage = new DatabasePage(this);
        databasepage->setModal(false);
        databasepage->resize(600,300);
    }
    databasepage->show();
}

MyMdiArea::MyMdiArea(QWidget *parent):QMdiArea(parent)
{

}

//void MyMdiArea:: paintEvent(QPaintEvent *e)
//{
////    Q_UNUSED(e);
//    QStyleOption opt;
//    opt.init(this);
//    QPainter p(this);
//    style()->drawPrimitive(QStyle::PE_Widget, &opt, &p, this);
//}

//MyMdiArea::~MyMdiArea()
//{

//}

void MainWindow::on_cascadeSubWindow_clicked()
{
    MyMdiArea *mdi = dynamic_cast<MyMdiArea*>(ui->tabWidget->currentWidget());
    mdi->cascadeSubWindows();
    foreach (auto m_mdi,mdi->subWidgetList)
    {
        dynamic_cast<QMdiSubWindow*>(m_mdi)->resize(500,500);
    }
}

void MainWindow::on_tileSubWindow_clicked()
{
    MyMdiArea *mdi = dynamic_cast<MyMdiArea*>(ui->tabWidget->currentWidget());
    mdi->tileSubWindows();
    dynamic_cast<QAbstractScrollArea *>(mdi)->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
}

void MainWindow::on_actionMessage_Sender_triggered()
{
    m_msgsend = new MsgSenderDialog(this);
    m_msgsend->show();
}

void MainWindow::on_actionCar_Config_Window_triggered()
{
    if (m_carconfig == nullptr) {
        m_carconfig = new CarConfigWindow(this);
    }
    m_carconfig->showNormal();
}

void MainWindow::on_actionOn_board_Application_triggered()
{
    if (!m_sscreenConfigDialog) {
        m_sscreenConfigDialog = new SScreenConfigDialog(this);
        m_sscreenConfigDialog->setModal(false);
    }

    m_sscreenConfigDialog->initAndShow();
}


void MainWindow::on_actionFirmware_Upgrade_triggered()
{
    //待开发
}

void MainWindow::on_actionReboot_Device_triggered()
{
    //下位机已有指令待开发


//	if (!currentProject->getHwReady()) {
//		QMessageBox::warning(NULL,
//				tr("Warning"),
//				tr("The device has not been connected."),
//				QMessageBox::Cancel,
//				QMessageBox::Cancel);
//		return;
//	}

//	int ret = QMessageBox::warning(NULL,
//			tr("Warning"),
//			tr("Reset device will cause all data which has not been saved lost, are you sure?"),
//			QMessageBox::Yes | QMessageBox::No| QMessageBox::Cancel,
//			QMessageBox::Cancel);

//	switch(ret) {
//		case(QMessageBox::Yes):
//			{
//				m_isCmdResponseTimeout = false;
//				m_isCmdGotResponse = false;
//				QByteArray raw = XCmdFrame::buildCfgCmdReset();
//				currentProject->sendMsgRaw(raw);

//				QTimer::singleShot(2000, this, [=](){
//						m_isCmdResponseTimeout = true;
//						if (!m_isCmdGotResponse) {
//						QMessageBox::information(this, "Information",
//								"There is no response from the device, maybe you connect with one which doesn't support reset command.");
//						}
//						});
//				break;
//			}
//		case(QMessageBox::No):
//			break;

//		default:
//			break;
//	}
}

void MainWindow::on_projectStartBtn_clicked()
{
    ui->projectStartBtn->setEnabled(false);
    ui->projectStopBtn->setEnabled(true);
    AppSingleton<ProjectObject>::instance().setRunning(true);
}

void MainWindow::on_projectStopBtn_clicked()
{
    ui->projectStartBtn->setEnabled(true);
    ui->projectStopBtn->setEnabled(false);
    AppSingleton<ProjectObject>::instance().setRunning(false);
}
