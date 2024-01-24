#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QDebug>
#include <QButtonGroup>

#include "projectobject.h"
#include "tracepage.h"
#include "graphicwidget.h"
#include "datawindow.h"
#include "sendcanmsgwidget.h"
#include "sendlinmsgwidget.h"
#include "replaycanwidget.h"
#include "canpanelwidget.h"
#include "busloadpage.h"
#include "logviewwidget.h"
#include "simulationpage.h"
#include "canobject.h"
#include "linobject.h"
#include "sendcanmsgtask.h"
#include "canreceivethread.h"
#include "linreceivethread.h"
#include "connobject.h"
#include <QMdiArea>
#include "aboutdialog.h"
#include "databasemanager.h"

#include <QTabBar>
#include <QMap>
#include <QAction>
#include "appmessagebox.h"
#include "appinputdialog.h"

#include "projectsavehelper.h"
#include "projectloadhelper.h"
#include <QSettings>
#include "SettingsManager.h"
#include "bscore.h"
#include "appmessagebox.h"
#include "customaction.h"

extern bool isChinese;
Myproxystyle::Myproxystyle(const QString &titleName)
    : QProxyStyle(QStyleFactory::create("Fusion"))
    , m_titleName(titleName)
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
        //QColor newColor = QColor(w->property("_titleBackColor").toString());
        //窗口激活中
        editOpt.palette.setBrush(QPalette::Active,QPalette::Highlight,QBrush(QColor("#FFCC66")));//newColor


        //按钮背景颜色
        editOpt.palette.setBrush(QPalette::Active,QPalette::Button,QBrush(QColor("#FFFFFF")));

        editOpt.palette.setBrush(QPalette::Active,QPalette::Base,QBrush(QColor("transparent")));

        editOpt.titleBarFlags.setFlag(Qt::FramelessWindowHint,true);
        editOpt.text = m_titleName;


        return QProxyStyle::drawComplexControl(cc,&editOpt,p,w);
    }
    return QProxyStyle::drawComplexControl(cc,opt,p,w);
}

//CustomAction* initToolBtn(QPushButton *btn,QMenu **menu,QWidget *w)
//{
//    *menu = new QMenu(w);
//    CustomAction *act = new CustomAction(btn->text(),false,isChinese);
//    (*menu)->addAction(act);
//    return act;
//}

QString MainWindow::getProtocolName(const QStringList &protocolList)
{
    bool ok = false;
    QString name = isChinese ? "选择总线类型" : "Select Type";
    QString info = isChinese ? "请选择将要创建的总线类型。" : "Please select the protocol type you want to create.";
    QString pn = AppInputDialog::getItem(this,name,info,protocolList,&ok);
    if(!ok) return QString();
    return pn;
}

QPair<QString,bool> MainWindow::getNewWindowName(const QString &windowTypeName,int curWindowCount)
{
    QString titleStr;
    QString labelStr;
    if(isChinese)
    {
        titleStr = QString("创建%1窗口").arg(windowTypeName);
        labelStr = QString("请输入新的%1窗口名称").arg(windowTypeName);
    }
    else
    {
        titleStr = QString("Create %1 window").arg(windowTypeName);
        labelStr = QString("Please input a name for new %1 window").arg(windowTypeName);
    }

    QString textStr = isChinese ? QString("%1窗口%2").arg(windowTypeName).arg(curWindowCount):QString("%1 Window %2").arg(windowTypeName).arg(curWindowCount);
    textStr.replace(0,1,textStr[0].toUpper());
    bool ok = false;
    QString inputName = AppInputDialog::getText(this,titleStr,labelStr,textStr,&ok);
    return qMakePair(inputName,ok);
}

QMdiSubWindow *MainWindow::createWorkWidnow(QMenu *menu,QWidget *widget,const QString &windowName,int &curWindowCount)
{
    ++curWindowCount;

    widget->setWindowTitle(windowName);  //为了保存时后可以保存窗口名字
    QMdiSubWindow *sub = new QMdiSubWindow(dynamic_cast<MyMdiArea*>(ui->tabWidget->currentWidget()));
    sub->setStyle(new Myproxystyle(windowName));
    sub->setWidget(widget);
    sub->resize(1000,700);
    sub->show();
    sub->widget()->show();

    auto mdi=dynamic_cast<MyMdiArea*>(ui->tabWidget->currentWidget());
    if(!mdi->subWidgetList.contains(sub))
    {
        mdi->subWidgetList.append(sub);
        mdi->m_funcitonsession.append(widget);
    }
    CustomAction *option = new CustomAction(windowName,true);
//    QMenu *m_actmenu=new QMenu(inputName);
//    QAction *option = new QAction(inputName,menu);
//    menu->addAction(option);
//    option->setMenu(m_actmenu);
    connect(option,&CustomAction::labelClick,[=]()
                                {
                //    m_actmenu->addAction(inputName,[=]()
                //    {

                                    auto temp_mdi = dynamic_cast<MyMdiArea*>(ui->tabWidget->currentWidget());
                                    if (dynamic_cast<MyMdiArea *>(sub->mdiArea()) != temp_mdi)
                                    {
                            //            QMdiSubWindow *s = new QMdiSubWindow(dynamic_cast<MyMdiArea*>(ui->tabWidget->currentWidget()));
                            //            s->setStyle(new Myproxystyle(inputName));
                            //            s->setWidget(subwidget);
                                        temp_mdi->addSubWindow(sub);

                                        temp_mdi->activeSubWindow();
                                    }
                                    sub->showNormal();
                                    sub->widget()->show();
                                    temp_mdi->setActiveSubWindow(sub);

                                    if(!temp_mdi->subWidgetList.contains(sub))
                                    {
                                        temp_mdi->subWidgetList.append(sub);
                                        temp_mdi->m_funcitonsession.append(widget);
                                    }

                                });
    connect(option,&CustomAction::delClick,[=]()
                                {
//    m_actmenu->addAction("delete",[=]()
//    {
                                    for (int i = 0;i<ui->tabWidget->count();i++)
                                    {
                                        auto mdi=dynamic_cast<MyMdiArea*>(ui->tabWidget->widget(i));
                                        if(mdi->m_funcitonsession.contains(widget))
                                        {
                                            mdi->removeSubWindow(sub);
                                            mdi->subWidgetList.removeOne(sub);
                                            mdi->m_funcitonsession.removeOne(widget);
                                        }
                                    }
                                    delete widget;
                                    delete sub;
                                    menu->close();
                                    menu->removeAction(option);
                                });

//    btn->setMenu(menu);
    menu->addAction(option);

    sub->move(0,0);
    sub->show();
    return sub;
}

int m_udsResult;
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    this->setWindowIcon(QIcon(":/resource/mainwindow/carToy_48x48.png"));
    //初始化左部按钮组
    m_leftBtnGroup = new QButtonGroup(this);
    m_leftBtnGroup->addButton(ui->configureBtn,0);
    m_leftBtnGroup->addButton(ui->monitorBtn,1);
    m_leftBtnGroup->addButton(ui->simulationBtn,2);
    m_leftBtnGroup->addButton(ui->diagnosisBtn,3);
    m_leftBtnGroup->addButton(ui->dataBtn,4);
    connect(m_leftBtnGroup,QOverload<int>::of(&QButtonGroup::buttonClicked),this,&MainWindow::onLeftBtnsClicked);
    m_leftBtnGroup->setExclusive(true);

    m_windowgroup = new QButtonGroup(this);
    m_windowgroup->addButton(ui->cascadeSubWindow,0);
    m_windowgroup->addButton(ui->tileSubWindow,1);

    QFont font;
    font.setFamily("等线");
    font.setPointSize(9);
    ui->pythonWBtn->setFont(font);
    ui->sapyide->setFont(font);

    ui->actionExport_Project->setIcon(QIcon(":/resource/mainwindow/export.png"));
    ui->actionImport_Project->setIcon(QIcon(":/resource/mainwindow/import.png"));
    ui->actionNew_Project->setIcon(QIcon(":/resource/mainwindow/newproject.png"));
    ui->actionOpen_Project->setIcon(QIcon(":/resource/mainwindow/openproject.png"));
    ui->actionEnglish->setIcon(QIcon(":/resource/mainwindow/eng.png"));
    ui->actionNew_Version->setIcon(QIcon(":/resource/mainwindow/new.png"));
    ui->actionLog2Csv->setIcon(QIcon(":/resource/mainwindow/convert.png"));
    ui->actionOpen_Recent->setIcon(QIcon(":/resource/mainwindow/recently.png"));
    ui->actionSave->setIcon(QIcon(":/resource/mainwindow/save.png"));
    ui->actionSave_As->setIcon(QIcon(":/resource/mainwindow/saveas.png"));
    ui->actionabout->setIcon(QIcon(":/resource/mainwindow/about.png"));
    ui->actionchinese->setIcon(QIcon(":/resource/mainwindow/chn.png"));
    ui->actionMessage_Sender->setIcon(QIcon(":/resource/mainwindow/messagesender.png"));
    ui->actionExit->setIcon(QIcon(":/resource/mainwindow/exit.png"));
    ui->actionCAN_Db_Browser->setIcon(QIcon(":/resource/mainwindow/canlin.png"));
    ui->actionLIN_LDF_Browser->setIcon(QIcon(":/resource/mainwindow/canlin.png"));




    if(isChinese)
    {

        ui->projectStartBtn->setStyleSheet("QPushButton{background-image: url(:/resource/mainwindow/bs_graphic window.png);background-position: left;background-origin:content;padding-left:5px;background-repeat: no-repeat;text-align: right;color:#FFFFFF;padding-right:25px}"
                                           "QPushButton{border-radius: 10px;border: 2px solid #ffffff;border-width:2px;border-color: white;background-color:#D90429;color:#FFFFFF;}"
                                           "QPushButton:hover{border: 0px solid #ffffff;border-width:0px;background-color:#D90429;}"
                                           "QPushButton:pressed{border: 0px solid #ffffff;border-width:0px;background-color:#BEBEBE;}");

        ui->cascadeSubWindow->setStyleSheet("QPushButton{background-image: url(:/resource/mainwindow/bs_graphic window.png);background-position: left;background-origin:content;padding-left:15px;background-repeat: no-repeat;text-align: right;color:#FFFFFF;padding-right:28px}"
                                            "QPushButton{border-radius: 5px;border: 0px solid #ffffff;border-width:0px;}"
                                       "QPushButton:hover{border: 0px solid #ffffff;border-width:0px;background-color:#9198a3;}"
                                       "QPushButton:pressed{border: 0px solid #ffffff;border-width:0px;background-color:#BEBEBE;}");
        ui->tileSubWindow->setStyleSheet("QPushButton{background-image: url(:/resource/mainwindow/bs_graphic window.png);background-position: left;background-origin:content;padding-left:10px;background-repeat: no-repeat;text-align: right;color:#FFFFFF;padding-right:6px}"
                                         "QPushButton{border-radius: 5px;border: 0px solid #ffffff;border-width:0px;}"
                                       "QPushButton:hover{border: 0px solid #ffffff;border-width:0px;background-color:#9198a3;}"
                                       "QPushButton:pressed{border: 0px solid #ffffff;border-width:0px;background-color:#BEBEBE;}");

        ui->hardwareBtn->setStyleSheet("QPushButton{background-image: url(:/resource/mainwindow/bs_graphic window.png);background-position: left;background-origin:content;padding-left:10px;background-repeat: no-repeat;text-align: right;color:#FFFFFF;padding-right:14px}"
                                       "QPushButton{border-radius: 5px;border: 0px solid #ffffff;border-width:0px;}"
                                       "QPushButton:hover{border: 0px solid #ffffff;border-width:0px;background-color:#9198a3;}"
                                       "QPushButton:pressed{border: 0px solid #ffffff;border-width:0px;background-color:#BEBEBE;}");

        ui->mappingBtn->setStyleSheet("QPushButton{background-image: url(:/resource/mainwindow/bs_graphic window.png);background-position: left;background-origin:content;padding-left:10px;background-repeat: no-repeat;text-align: right;color:#FFFFFF;padding-right:15px}"
                                      "QPushButton{border-radius: 5px;border: 0px solid #ffffff;border-width:0px;}"
                                      "QPushButton:hover{border: 0px solid #ffffff;border-width:0px;background-color:#9198a3;}"
                                      "QPushButton:pressed{border: 0px solid #ffffff;border-width:0px;background-color:#BEBEBE;}");

        ui->loadDatabaseBtn->setStyleSheet("QPushButton{background-image: url(:/resource/mainwindow/bs_graphic window.png);background-position: left;background-origin:content;padding-left:10px;background-repeat: no-repeat;text-align: right;color:#FFFFFF;padding-right:1px}"
                                           "QPushButton{border-radius: 5px;border: 0px solid #ffffff;border-width:0px;}"
                                           "QPushButton:hover{border: 0px solid #ffffff;border-width:0px;background-color:#9198a3;}"
                                           "QPushButton:pressed{border: 0px solid #ffffff;border-width:0px;background-color:#BEBEBE;}");

        ui->interfaceBtn->setStyleSheet("QPushButton{background-image: url(:/resource/mainwindow/bs_graphic window.png);background-position: left;background-origin:content;padding-left:10px;background-repeat: no-repeat;text-align: right;color:#FFFFFF;padding-right:16px}"
                                        "QPushButton{border-radius: 5px;border: 0px solid #ffffff;border-width:0px;}"
                                        "QPushButton:hover{border: 0px solid #ffffff;border-width:0px;background-color:#9198a3;}"
                                        "QPushButton:pressed{border: 0px solid #ffffff;border-width:0px;background-color:#BEBEBE;}");

        ui->sapyide->setStyleSheet("QPushButton{background-image: url(:/resource/mainwindow/bs_graphic window.png);background-position: left;background-origin:content;padding-left:6px;background-repeat: no-repeat;text-align: right;color:#FFFFFF;padding-right:1px}"
                                   "QPushButton{border-radius: 5px;border: 0px solid #ffffff;border-width:0px;}"
                                   "QPushButton:hover{border: 0px solid #ffffff;border-width:0px;background-color:#9198a3;}"
                                   "QPushButton:pressed{border: 0px solid #ffffff;border-width:0px;background-color:#BEBEBE;}");

        ui->traceWBtn->setStyleSheet("QPushButton{background-image: url(:/resource/mainwindow/bs_graphic window.png);background-position: left;background-origin:content;padding-left:0px;background-repeat: no-repeat;text-align: right;color:#FFFFFF;padding-right:1px}"
                                     "QPushButton{border-radius: 5px;border: 0px solid #ffffff;border-width:0px;}"
                                     "QPushButton:hover{border: 0px solid #ffffff;border-width:0px;background-color:#9198a3;}"
                                     "QPushButton:pressed{border: 0px solid #ffffff;border-width:0px;background-color:#BEBEBE;}");

        ui->graphicWBtn->setStyleSheet("QPushButton{background-image: url(:/resource/mainwindow/bs_graphic window.png);background-position: left;background-origin:content;padding-left:0px;background-repeat: no-repeat;text-align: right;color:#FFFFFF;padding-right:5px}"
                                       "QPushButton{border-radius: 5px;border: 0px solid #ffffff;border-width:0px;}"
                                       "QPushButton:hover{border: 0px solid #ffffff;border-width:0px;background-color:#9198a3;}"
                                       "QPushButton:pressed{border: 0px solid #ffffff;border-width:0px;background-color:#BEBEBE;}");
    //datafill
        ui->dataWBtn->setStyleSheet("QPushButton{background-image: url(:/resource/mainwindow/bs_graphic window.png);background-position: left;background-origin:content;padding-left:0px;background-repeat: no-repeat;text-align: right;color:#FFFFFF;padding-right:5px}"
                                    "QPushButton{border-radius: 5px;border: 0px solid #ffffff;border-width:0px;}"
                                    "QPushButton:hover{border: 0px solid #ffffff;border-width:0px;background-color:#9198a3;}"
                                    "QPushButton:pressed{border: 0px solid #ffffff;border-width:0px;background-color:#BEBEBE;}");
    //bus
        ui->busloadWBtn->setStyleSheet("QPushButton{background-image: url(:/resource/mainwindow/bs_graphic window.png);background-position: left;background-origin:content;padding-left:5px;background-repeat: no-repeat;text-align: right;color:#FFFFFF;padding-right:8px}"
                                       "QPushButton{border-radius: 5px;border: 0px solid #ffffff;border-width:0px;}"
                                       "QPushButton:hover{border: 0px solid #ffffff;border-width:0px;background-color:#9198a3;}"
                                       "QPushButton:pressed{border: 0px solid #ffffff;border-width:0px;background-color:#BEBEBE;}");
    //log
        ui->logviewWBtn->setStyleSheet("QPushButton{background-image: url(:/resource/mainwindow/bs_graphic window.png);background-position: left;background-origin:content;padding-left:5px;background-repeat: no-repeat;text-align: right;color:#FFFFFF;padding-right:1px}"
                                       "QPushButton{border-radius: 5px;border: 0px solid #ffffff;border-width:0px;}"
                                       "QPushButton:hover{border: 0px solid #ffffff;border-width:0px;background-color:#9198a3;}"
                                       "QPushButton:pressed{border: 0px solid #ffffff;border-width:0px;background-color:#BEBEBE;}");
    //diagsession
        ui->newtask->setStyleSheet("QPushButton{background-image: url(:/resource/mainwindow/bs_graphic window.png);background-position: left;background-origin:content;padding-left:10px;background-repeat: no-repeat;text-align: right;color:#FFFFFF;padding-right:3bs_graphic windowpx}"
                                   "QPushButton{border-radius: 5px;border: 0px solid #ffffff;border-width:0px;}"
                                   "QPushButton:hover{border: 0px solid #ffffff;border-width:0px;background-color:#9198a3;}"
                                   "QPushButton:pressed{border: 0px solid #ffffff;border-width:0px;background-color:#BEBEBE;}");
    //Python2
        ui->pythonWBtn->setStyleSheet("QPushButton{background-image: url(:/resource/mainwindow/bs_graphic window.png);background-position: left;background-origin:content;padding-left:10px;background-repeat: no-repeat;text-align: right;color:#FFFFFF;padding-right:10px}"
                                      "QPushButton{border-radius: 5px;border: 0px solid #ffffff;border-width:0px;}"
                                      "QPushButton:hover{border: 0px solid #ffffff;border-width:0px;background-color:#9198a3;}"
                                      "QPushButton:pressed{border: 0px solid #ffffff;border-width:0px;background-color:#BEBEBE;}");
    //ecu
        ui->ecuWBtn->setStyleSheet("QPushButton{background-image: url(:/resource/mainwindow/bs_graphic window.png);background-position: left;background-origin:content;padding-left:10px;background-repeat: no-repeat;text-align: right;color:#FFFFFF;padding-right:15px}"
                                   "QPushButton{border-radius: 5px;border: 0px solid #ffffff;border-width:0px;}"
                                   "QPushButton:hover{border: 0px solid #ffffff;border-width:0px;background-color:#9198a3;}"
                                   "QPushButton:pressed{border: 0px solid #ffffff;border-width:0px;background-color:#BEBEBE;}");
    //SMS
        ui->sendMsgWBtn->setStyleSheet("QPushButton{background-image: url(:/resource/mainwindow/bs_graphic window.png);background-position: left;background-origin:content;padding-left:8px;background-repeat: no-repeat;text-align: right;color:#FFFFFF;padding-right:10px}"
                                       "QPushButton{border-radius: 5px;border: 0px solid #ffffff;border-width:0px;}"
                                       "QPushButton:hover{border: 0px solid #ffffff;border-width:0px;background-color:#9198a3;}"
                                       "QPushButton:pressed{border: 0px solid #ffffff;border-width:0px;background-color:#BEBEBE;}");
    //replay
        ui->replayWBtn->setStyleSheet("QPushButton{background-image: url(:/resource/mainwindow/bs_graphic window.png);background-position: left;background-origin:content;padding-left:10px;background-repeat: no-repeat;text-align: right;color:#FFFFFF;padding-right:24px}"
                                      "QPushButton{border-radius: 5px;border: 0px solid #ffffff;border-width:0px;}"
                                      "QPushButton:hover{border: 0px solid #ffffff;border-width:0px;background-color:#9198a3;}"
                                      "QPushButton:pressed{border: 0px solid #ffffff;border-width:0px;background-color:#BEBEBE;}");
    //panel
        ui->panelWBtn->setStyleSheet("QPushButton{background-image: url(:/resource/mainwindow/bs_graphic window.png);background-position: left;background-origin:content;padding-left:10px;background-repeat: no-repeat;text-align: right;color:#FFFFFF;padding-right:22px}"
                                     "QPushButton{border-radius: 5px;border: 0px solid #ffffff;border-width:0px;}"
                                     "QPushButton:hover{border: 0px solid #ffffff;border-width:0px;background-color:#9198a3;}"
                                     "QPushButton:pressed{border: 0px solid #ffffff;border-width:0px;background-color:#BEBEBE;}");
    //project
        ui->configureBtn->setStyleSheet("QPushButton{background-image: url(:/resource/mainwindow/bs_graphic window.png);background-position: left;background-origin:content;padding-left:5px;background-repeat: no-repeat;text-align: right;padding-right:25px}"
                                        "QPushButton{border-radius: 5px;border: 2px solid #ffffff;border-width:2px;border-color: white;background-color:#DEDEDE;color:#000000;}"
                                        "QPushButton:checked{border: 2px solid #ffffff;border-width:2px;border-color: white;background-color:#FFFF8D;}"
                                        "QPushButton:hover{border: 2px solid #ffffff;border-width:2px;border-color: white;background-color:#F9A726;}"
                                        "QPushButton:pressed{border: 0px solid #ffffff;border-width:0px;background-color:#BEBEBE;}");
    //monitor
        ui->monitorBtn->setStyleSheet("QPushButton{background-image: url(:/resource/mainwindow/bs_graphic window.png);background-position: left;background-origin:content;padding-left:5px;background-repeat: no-repeat;text-align: right;padding-right:25px}"
                                      "QPushButton{border-radius: 5px;border: 2px solid #ffffff;border-width:2px;border-color: white;background-color:#DEDEDE;color:#000000;}"
                                        "QPushButton:checked{border: 2px solid #ffffff;border-width:2px;border-color: white;background-color:#FFFF8D;}"
                                      "QPushButton:hover{border: 2px solid #ffffff;border-width:2px;border-color: white;background-color:#F9A726;}"
                                        "QPushButton:pressed{border: 0px solid #ffffff;border-width:0px;background-color:#BEBEBE;}");
    //simulate
        ui->simulationBtn->setStyleSheet("QPushButton{background-image: url(:/resource/mainwindow/bs_graphic window.png);background-position: left;background-origin:content;padding-left:5px;background-repeat: no-repeat;text-align: right;padding-right:25px}"
                                         "QPushButton{border-radius: 5px;border: 2px solid #ffffff;border-width:2px;border-color: white;background-color:#DEDEDE;color:#000000;}"
                                        "QPushButton:checked{border: 2px solid #ffffff;border-width:2px;border-color: white;background-color:#FFFF8D;}"
                                         "QPushButton:hover{border: 2px solid #ffffff;border-width:2px;border-color: white;background-color:#F9A726;}"
                                        "QPushButton:pressed{border: 0px solid #ffffff;border-width:0px;background-color:#BEBEBE;}");
    //diagnoses
        ui->diagnosisBtn->setStyleSheet("QPushButton{background-image: url(:/resource/mainwindow/bs_graphic window.png);background-position: left;background-origin:content;padding-left:5px;background-repeat: no-repeat;text-align: right;padding-right:25px}"
                                        "QPushButton{border-radius: 5px;border: 2px solid #ffffff;border-width:2px;border-color: white;background-color:#DEDEDE;color:#000000;}"
                                        "QPushButton:checked{border: 2px solid #ffffff;border-width:2px;border-color: white;background-color:#FFFF8D;}"
                                        "QPushButton:hover{border: 2px solid #ffffff;border-width:2px;border-color: white;background-color:#F9A726;}"
                                        "QPushButton:pressed{border: 0px solid #ffffff;border-width:0px;background-color:#BEBEBE;}");
    //auto
        ui->dataBtn->setStyleSheet("QPushButton{background-image: url(:/resource/mainwindow/bs_graphic window.png);background-position: left;background-origin:content;padding-left:5px;background-repeat: no-repeat;text-align: right;padding-right:6px}"
                                   "QPushButton{border-radius: 5px;border: 2px solid #ffffff;border-width:2px;border-color: white;background-color:#DEDEDE;color:#000000;}"
                                        "QPushButton:checked{border: 2px solid #ffffff;border-width:2px;border-color: white;background-color:#FFFF8D;}"
                                   "QPushButton:hover{border: 2px solid #ffffff;border-width:2px;border-color: white;background-color:#F9A726;}"
                                        "QPushButton:pressed{border: 0px solid #ffffff;border-width:0px;background-color:#BEBEBE;}");

    }
    else
    {
    //    ui->projectStartBtn->setStyleSheet("QPushButton{border: 0px solid #ffffff;border-width:0px;}"
    //                                       "QPushButton:hover{border: 0px solid #ffffff;border-width:0px;background-color:#FAEBD7;}"
    //                                       "QPushButton:pressed{border: 0px solid #ffffff;border-width:0px;background-color:#BEBEBE;}");
        ui->projectStartBtn->setStyleSheet("QPushButton{background-image: url(:/resource/mainwindow/bs_graphic window.png);background-position: left;background-origin:content;padding-left:3px;background-repeat: no-repeat;text-align: right;color:#FFFFFF;padding-right:20px}"
                                           "QPushButton{border-radius: 10px;border: 2px solid #ffffff;border-width:2px;border-color: white;background-color:#D90429;color:#FFFFFF;}"
                                           "QPushButton:hover{border: 0px solid #ffffff;border-width:0px;background-color:#D90429;}"
                                           "QPushButton:pressed{border: 0px solid #ffffff;border-width:0px;background-color:#BEBEBE;}");
    //    ui->projectStartBtn->setIcon(QIcon(":/resource/mainwindow/start.png"));

    //    ui->projectStopBtn->setStyleSheet("QPushButton{border-radius: 20px;border: 0px solid #ffffff;border-width:0px;}"
    //                                      "QPushButton:hover{border: 0px solid #ffffff;border-width:0px;background-color:#2F7AFF;}"
    //                                      "QPushButton:pressed{border: 0px solid #ffffff;border-width:0px;background-color:#BEBEBE;}");
    //    ui->projectStopBtn->setIcon(QIcon(":/resource/mainwindow/stop.png"));

//        ui->actionExport_Project->setIcon(QIcon(":/resource/mainwindow/export.png"));
//        ui->actionImport_Project->setIcon(QIcon(":/resource/mainwindow/import.png"));
//        ui->actionNew_Project->setIcon(QIcon(":/resource/mainwindow/newproject.png"));
//        ui->actionOpen_Project->setIcon(QIcon(":/resource/mainwindow/openproject.png"));
//        ui->actionEnglish->setIcon(QIcon(":/resource/mainwindow/eng.png"));
//        ui->actionNew_Version->setIcon(QIcon(":/resource/mainwindow/new.png"));
//        ui->actionLog2Csv->setIcon(QIcon(":/resource/mainwindow/convert.png"));
//        ui->actionOpen_Recent->setIcon(QIcon(":/resource/mainwindow/recently.png"));
//        ui->actionSave->setIcon(QIcon(":/resource/mainwindow/save.png"));
//        ui->actionSave_As->setIcon(QIcon(":/resource/mainwindow/saveas.png"));
//        ui->actionabout->setIcon(QIcon(":/resource/mainwindow/about.png"));
//        ui->actionchinese->setIcon(QIcon(":/resource/mainwindow/chn.png"));
//        ui->actionMessage_Sender->setIcon(QIcon(":/resource/mainwindow/messagesender.png"));
//        ui->actionExit->setIcon(QIcon(":/resource/mainwindow/exit.png"));
//        ui->actionCAN_Db_Browser->setIcon(QIcon(":/resource/mainwindow/canlin.png"));
//        ui->actionLIN_LDF_Browser->setIcon(QIcon(":/resource/mainwindow/canlin.png"));


        ui->cascadeSubWindow->setStyleSheet("QPushButton{background-image: url(:/resource/mainwindow/bs_graphic window.png);background-position: left;background-origin:content;padding-left:10px;background-repeat: no-repeat;text-align: right;color:#FFFFFF;padding-right:10px}"
                                            "QPushButton{border-radius: 5px;border: 0px solid #ffffff;border-width:0px;}"
                                       "QPushButton:hover{border: 0px solid #ffffff;border-width:0px;background-color:#9198a3;}"
                                       "QPushButton:pressed{border: 0px solid #ffffff;border-width:0px;background-color:#BEBEBE;}");
        ui->tileSubWindow->setStyleSheet("QPushButton{background-image: url(:/resource/mainwindow/bs_graphic window.png);background-position: left;background-origin:content;padding-left:10px;background-repeat: no-repeat;text-align: right;color:#FFFFFF;padding-right:12px}"
                                         "QPushButton{border-radius: 5px;border: 0px solid #ffffff;border-width:0px;}"
                                       "QPushButton:hover{border: 0px solid #ffffff;border-width:0px;background-color:#9198a3;}"
                                       "QPushButton:pressed{border: 0px solid #ffffff;border-width:0px;background-color:#BEBEBE;}");


    //    :/resource/mainwindow/setting.png
    //    :/resource/mainwindow/mapping.png
    //    :/resource/mainwindow/database.png
    //      :/resource/mainwindow/interface.png
    //    :/resource/mainwindow/python3.png
    //    :/resource/mainwindow/List.png
    //      :/resource/mainwindow/graphic.png
    //      :/resource/mainwindow/graphic.png
        ui->hardwareBtn->setStyleSheet("QPushButton{background-image: url(:/resource/mainwindow/bs_graphic window.png);background-position: left;background-origin:content;padding-left:10px;background-repeat: no-repeat;text-align: right;color:#FFFFFF;padding-right:10px}"
                                       "QPushButton{border-radius: 5px;border: 0px solid #ffffff;border-width:0px;}"
                                       "QPushButton:hover{border: 0px solid #ffffff;border-width:0px;background-color:#9198a3;}"
                                       "QPushButton:pressed{border: 0px solid #ffffff;border-width:0px;background-color:#BEBEBE;}");
        ui->mappingBtn->setStyleSheet("QPushButton{background-image: url(:/resource/mainwindow/bs_graphic window.png);background-position: left;background-origin:content;padding-left:10px;background-repeat: no-repeat;text-align: right;color:#FFFFFF;padding-right:15px}"
                                      "QPushButton{border-radius: 5px;border: 0px solid #ffffff;border-width:0px;}"
                                      "QPushButton:hover{border: 0px solid #ffffff;border-width:0px;background-color:#9198a3;}"
                                      "QPushButton:pressed{border: 0px solid #ffffff;border-width:0px;background-color:#BEBEBE;}");
        ui->loadDatabaseBtn->setStyleSheet("QPushButton{background-image: url(:/resource/mainwindow/bs_graphic window.png);background-position: left;background-origin:content;padding-left:10px;background-repeat: no-repeat;text-align: right;color:#FFFFFF;padding-right:10px}"
                                           "QPushButton{border-radius: 5px;border: 0px solid #ffffff;border-width:0px;}"
                                           "QPushButton:hover{border: 0px solid #ffffff;border-width:0px;background-color:#9198a3;}"
                                           "QPushButton:pressed{border: 0px solid #ffffff;border-width:0px;background-color:#BEBEBE;}");
        ui->interfaceBtn->setStyleSheet("QPushButton{background-image: url(:/resource/mainwindow/bs_graphic window.png);background-position: left;background-origin:content;padding-left:10px;background-repeat: no-repeat;text-align: right;color:#FFFFFF;padding-right:20px}"
                                        "QPushButton{border-radius: 5px;border: 0px solid #ffffff;border-width:0px;}"
                                        "QPushButton:hover{border: 0px solid #ffffff;border-width:0px;background-color:#9198a3;}"
                                        "QPushButton:pressed{border: 0px solid #ffffff;border-width:0px;background-color:#BEBEBE;}");

        ui->sapyide->setStyleSheet("QPushButton{background-image: url(:/resource/mainwindow/bs_graphic window.png);background-position: left;background-origin:content;padding-left:10px;background-repeat: no-repeat;text-align: right;color:#FFFFFF;padding-right:5px}"
                                   "QPushButton{border-radius: 5px;border: 0px solid #ffffff;border-width:0px;}"
                                   "QPushButton:hover{border: 0px solid #ffffff;border-width:0px;background-color:#9198a3;}"
                                   "QPushButton:pressed{border: 0px solid #ffffff;border-width:0px;background-color:#BEBEBE;}");

        ui->traceWBtn->setStyleSheet("QPushButton{background-image: url(:/resource/mainwindow/bs_graphic window.png);background-position: left;background-origin:content;padding-left:10px;background-repeat: no-repeat;text-align: right;color:#FFFFFF;padding-right:10px}"
                                     "QPushButton{border-radius: 5px;border: 0px solid #ffffff;border-width:0px;}"
                                     "QPushButton:hover{border: 0px solid #ffffff;border-width:0px;background-color:#9198a3;}"
                                     "QPushButton:pressed{border: 0px solid #ffffff;border-width:0px;background-color:#BEBEBE;}");

        ui->graphicWBtn->setStyleSheet("QPushButton{background-image: url(:/resource/mainwindow/bs_graphic window.png);background-position: left;background-origin:content;padding-left:10px;background-repeat: no-repeat;text-align: right;color:#FFFFFF;padding-right:4px}"
                                       "QPushButton{border-radius: 5px;border: 0px solid #ffffff;border-width:0px;}"
                                       "QPushButton:hover{border: 0px solid #ffffff;border-width:0px;background-color:#9198a3;}"
                                       "QPushButton:pressed{border: 0px solid #ffffff;border-width:0px;background-color:#BEBEBE;}");
    //datafill
        ui->dataWBtn->setStyleSheet("QPushButton{background-image: url(:/resource/mainwindow/bs_graphic window.png);background-position: left;background-origin:content;padding-left:10px;background-repeat: no-repeat;text-align: right;color:#FFFFFF;padding-right:20px}"
                                    "QPushButton{border-radius: 5px;border: 0px solid #ffffff;border-width:0px;}"
                                    "QPushButton:hover{border: 0px solid #ffffff;border-width:0px;background-color:#9198a3;}"
                                    "QPushButton:pressed{border: 0px solid #ffffff;border-width:0px;background-color:#BEBEBE;}");
    //bus
        ui->busloadWBtn->setStyleSheet("QPushButton{background-image: url(:/resource/mainwindow/bs_graphic window.png);background-position: left;background-origin:content;padding-left:10px;background-repeat: no-repeat;text-align: right;color:#FFFFFF;padding-right:8px}"
                                       "QPushButton{border-radius: 5px;border: 0px solid #ffffff;border-width:0px;}"
                                       "QPushButton:hover{border: 0px solid #ffffff;border-width:0px;background-color:#9198a3;}"
                                       "QPushButton:pressed{border: 0px solid #ffffff;border-width:0px;background-color:#BEBEBE;}");
    //log
        ui->logviewWBtn->setStyleSheet("QPushButton{background-image: url(:/resource/mainwindow/bs_graphic window.png);background-position: left;background-origin:content;padding-left:10px;background-repeat: no-repeat;text-align: right;color:#FFFFFF;padding-right:1px}"
                                       "QPushButton{border-radius: 5px;border: 0px solid #ffffff;border-width:0px;}"
                                       "QPushButton:hover{border: 0px solid #ffffff;border-width:0px;background-color:#9198a3;}"
                                       "QPushButton:pressed{border: 0px solid #ffffff;border-width:0px;background-color:#BEBEBE;}");
    //diagsession
        ui->newtask->setStyleSheet("QPushButton{background-image: url(:/resource/mainwindow/bs_graphic window.png);background-position: left;background-origin:content;padding-left:10px;background-repeat: no-repeat;text-align: right;color:#FFFFFF;padding-right:6px}"
                                   "QPushButton{border-radius: 5px;border: 0px solid #ffffff;border-width:0px;}"
                                   "QPushButton:hover{border: 0px solid #ffffff;border-width:0px;background-color:#9198a3;}"
                                   "QPushButton:pressed{border: 0px solid #ffffff;border-width:0px;background-color:#BEBEBE;}");
    //Python2
        ui->pythonWBtn->setStyleSheet("QPushButton{background-image: url(:/resource/mainwindow/bs_graphic window.png);background-position: left;background-origin:content;padding-left:10px;background-repeat: no-repeat;text-align: right;color:#FFFFFF;padding-right:10px}"
                                      "QPushButton{border-radius: 5px;border: 0px solid #ffffff;border-width:0px;}"
                                      "QPushButton:hover{border: 0px solid #ffffff;border-width:0px;background-color:#9198a3;}"
                                      "QPushButton:pressed{border: 0px solid #ffffff;border-width:0px;background-color:#BEBEBE;}");
    //ecu
        ui->ecuWBtn->setStyleSheet("QPushButton{background-image: url(:/resource/mainwindow/bs_graphic window.png);background-position: left;background-origin:content;padding-left:10px;background-repeat: no-repeat;text-align: right;color:#FFFFFF;padding-right:1px}"
                                   "QPushButton{border-radius: 5px;border: 0px solid #ffffff;border-width:0px;}"
                                   "QPushButton:hover{border: 0px solid #ffffff;border-width:0px;background-color:#9198a3;}"
                                   "QPushButton:pressed{border: 0px solid #ffffff;border-width:0px;background-color:#BEBEBE;}");
    //SMS
        ui->sendMsgWBtn->setStyleSheet("QPushButton{background-image: url(:/resource/mainwindow/bs_graphic window.png);background-position: left;background-origin:content;padding-left:10px;background-repeat: no-repeat;text-align: right;color:#FFFFFF;padding-right:6px}"
                                       "QPushButton{border-radius: 5px;border: 0px solid #ffffff;border-width:0px;}"
                                       "QPushButton:hover{border: 0px solid #ffffff;border-width:0px;background-color:#9198a3;}"
                                       "QPushButton:pressed{border: 0px solid #ffffff;border-width:0px;background-color:#BEBEBE;}");
    //replay
        ui->replayWBtn->setStyleSheet("QPushButton{background-image: url(:/resource/mainwindow/bs_graphic window.png);background-position: left;background-origin:content;padding-left:10px;background-repeat: no-repeat;text-align: right;color:#FFFFFF;padding-right:10px}"
                                      "QPushButton{border-radius: 5px;border: 0px solid #ffffff;border-width:0px;}"
                                      "QPushButton:hover{border: 0px solid #ffffff;border-width:0px;background-color:#9198a3;}"
                                      "QPushButton:pressed{border: 0px solid #ffffff;border-width:0px;background-color:#BEBEBE;}");
    //panel
        ui->panelWBtn->setStyleSheet("QPushButton{background-image: url(:/resource/mainwindow/bs_graphic window.png);background-position: left;background-origin:content;padding-left:10px;background-repeat: no-repeat;text-align: right;color:#FFFFFF;padding-right:18px}"
                                     "QPushButton{border-radius: 5px;border: 0px solid #ffffff;border-width:0px;}"
                                     "QPushButton:hover{border: 0px solid #ffffff;border-width:0px;background-color:#9198a3;}"
                                     "QPushButton:pressed{border: 0px solid #ffffff;border-width:0px;background-color:#BEBEBE;}");
    //project
        ui->configureBtn->setStyleSheet("QPushButton{background-image: url(:/resource/mainwindow/bs_graphic window.png);background-position: left;background-origin:content;padding-left:3px;background-repeat: no-repeat;text-align: right;padding-right:10px;background-size: 50% 50%;}"
                                        "QPushButton{border-radius: 5px;border: 2px solid #ffffff;border-width:2px;border-color: white;background-color:#DEDEDE;color:#000000;}"
                                        "QPushButton:checked{border: 2px solid #ffffff;border-width:2px;border-color: white;background-color:#FFFF8D;}"
                                        "QPushButton:hover{border: 2px solid #ffffff;border-width:2px;border-color: white;background-color:#F9A726;}"
                                        "QPushButton:pressed{border: 0px solid #ffffff;border-width:0px;background-color:#BEBEBE;}");
    //monitor
        ui->monitorBtn->setStyleSheet("QPushButton{background-image: url(:/resource/mainwindow/bs_graphic window.png);background-position: left;background-origin:content;padding-left:1px;background-repeat: no-repeat;text-align: right;padding-right:10px}"
                                      "QPushButton{border-radius: 5px;border: 2px solid #ffffff;border-width:2px;border-color: white;background-color:#DEDEDE;color:#000000;}"
                                        "QPushButton:checked{border: 2px solid #ffffff;border-width:2px;border-color: white;background-color:#FFFF8D;}"
                                      "QPushButton:hover{border: 2px solid #ffffff;border-width:2px;border-color: white;background-color:#F9A726;}"
                                        "QPushButton:pressed{border: 0px solid #ffffff;border-width:0px;background-color:#BEBEBE;}");
    //simulate
        ui->simulationBtn->setStyleSheet("QPushButton{background-image: url(:/resource/mainwindow/bs_graphic window.png);background-position: left;background-origin:content;padding-left:1px;background-repeat: no-repeat;text-align: right;padding-right:3px}"
                                         "QPushButton{border-radius: 5px;border: 2px solid #ffffff;border-width:2px;border-color: white;background-color:#DEDEDE;color:#000000;}"
                                        "QPushButton:checked{border: 2px solid #ffffff;border-width:2px;border-color: white;background-color:#FFFF8D;}"
                                         "QPushButton:hover{border: 2px solid #ffffff;border-width:2px;border-color: white;background-color:#F9A726;}"
                                        "QPushButton:pressed{border: 0px solid #ffffff;border-width:0px;background-color:#BEBEBE;}");
    //diagnoses
        ui->diagnosisBtn->setStyleSheet("QPushButton{background-image: url(:/resource/mainwindow/bs_graphic window.png);background-position: left;background-origin:content;padding-left:1px;background-repeat: no-repeat;text-align: right;padding-right:3px}"
                                        "QPushButton{border-radius: 5px;border: 2px solid #ffffff;border-width:2px;border-color: white;background-color:#DEDEDE;color:#000000;}"
                                        "QPushButton:checked{border: 2px solid #ffffff;border-width:2px;border-color: white;background-color:#FFFF8D;}"
                                        "QPushButton:hover{border: 2px solid #ffffff;border-width:2px;border-color: white;background-color:#F9A726;}"
                                        "QPushButton:pressed{border: 0px solid #ffffff;border-width:0px;background-color:#BEBEBE;}");
    //auto
        ui->dataBtn->setStyleSheet("QPushButton{background-image: url(:/resource/mainwindow/bs_graphic window.png);background-position: left;background-origin:content;padding-left:1px;background-repeat: no-repeat;text-align: right;padding-right:3px}"
                                   "QPushButton{border-radius: 5px;border: 2px solid #ffffff;border-width:2px;border-color: white;background-color:#DEDEDE;color:#000000;}"
                                        "QPushButton:checked{border: 2px solid #ffffff;border-width:2px;border-color: white;background-color:#FFFF8D;}"
                                   "QPushButton:hover{border: 2px solid #ffffff;border-width:2px;border-color: white;background-color:#F9A726;}"
                                        "QPushButton:pressed{border: 0px solid #ffffff;border-width:0px;background-color:#BEBEBE;}");
    }

    qInfo()<<"pro icon size"<<ui->projectStartBtn->iconSize();
    qInfo()<<"trace icon size"<<ui->traceWBtn->iconSize();

    ui->frame->setStyleSheet("QFrame#frame{border: 3px solid #8A8D90;border-width:3px;border-color: #8A8D90;background-color:#008080;}");

    ui->frame_3->setStyleSheet("QFrame#frame_3{border: 3px solid #8A8D90;border-width:3px;border-color: #8A8D90;background-color:#008080;}");
    //创建阴影//设置偏移//设置模糊 //设置颜色
    QGraphicsDropShadowEffect * effect = new QGraphicsDropShadowEffect(this);
    effect->setOffset(3);
    effect->setBlurRadius(20);
    effect->setColor(QColor("#444440"));
    ui->frame_3->setGraphicsEffect(effect);
    QGraphicsDropShadowEffect * effect1 = new QGraphicsDropShadowEffect(this);
    effect1->setOffset(3);
    effect1->setBlurRadius(20);
    effect1->setColor(QColor("#444440"));
    ui->leftWidget->setGraphicsEffect(effect1);
    //新建诊断按钮
    initbutton();

    ui->line->setStyleSheet("QFrame#line{background-color:#8A8D90;color:#8A8D90;}");
    ui->line_2->setStyleSheet("QFrame#line_2{background-color:#8A8D90;color:#8A8D90}");
    ui->line_3->setStyleSheet("QFrame#line_3{background-color:#8A8D90;color:#8A8D90}");
    ui->line_4->setStyleSheet("QFrame#line_4{background-color:#8A8D90;color:#8A8D90}");
    ui->line_5->setStyleSheet("QFrame#line_5{background-color:#8A8D90;color:#8A8D90}");
    ui->line_6->setStyleSheet("QFrame#line_6{background-color:#8A8D90;color:#8A8D90}");

    ui->line_7->setStyleSheet("QFrame#line_7{background-color:#8A8D90;color:#8A8D90}");
    ui->line_8->setStyleSheet("QFrame#line_8{background-color:#8A8D90;color:#8A8D90}");
    ui->line_9->setStyleSheet("QFrame#line_9{background-color:#8A8D90;color:#8A8D90}");
    ui->line_10->setStyleSheet("QFrame#line_10{background-color:#8A8D90;color:#8A8D90}");
    ui->line_11->setStyleSheet("QFrame#line_11{background-color:#8A8D90;color:#8A8D90}");
    ui->line_12->setStyleSheet("QFrame#line_12{background-color:#8A8D90;color:#8A8D90}");
    ui->line_13->setStyleSheet("QFrame#line_13{background-color:#8A8D90;color:#8A8D90}");
    ui->line_14->setStyleSheet("QFrame#line_14{background-color:#8A8D90;color:#8A8D90}");
    ui->line_15->setStyleSheet("QFrame#line_15{background-color:#8A8D90;color:#8A8D90}");
    ui->line_16->setStyleSheet("QFrame#line_16{background-color:#8A8D90;color:#8A8D90}");
    ui->line_17->setStyleSheet("QFrame#line_17{background-color:#8A8D90;color:#8A8D90}");
    ui->line_18->setStyleSheet("QFrame#line_18{background-color:#8A8D90;color:#8A8D90}");
    ui->line_19->setStyleSheet("QFrame#line_19{background-color:#8A8D90;color:#8A8D90}");
    ui->line_20->setStyleSheet("QFrame#line_20{background-color:#8A8D90;color:#8A8D90}");
    ui->line_21->setStyleSheet("QFrame#line_21{background-color:#8A8D90;color:#8A8D90}");
    ui->line_22->setStyleSheet("QFrame#line_22{background-color:#8A8D90;color:#8A8D90}");


//    ui->line_7->setVisible(false);
//    ui->line_8->setVisible(false);
//    ui->line_9->setVisible(false);
//    ui->line_10->setVisible(false);
//    ui->line_11->setVisible(false);
//    ui->line_12->setVisible(false);
//    ui->line_13->setVisible(false);
//    ui->line_14->setVisible(false);
//    ui->line_15->setVisible(false);
//    ui->line_16->setVisible(false);
//    ui->line_17->setVisible(false);
//    ui->line_18->setVisible(false);
//    ui->line_19->setVisible(false);
//    ui->line_20->setVisible(false);
//    ui->line_21->setVisible(false);
//    ui->line_22->setVisible(false);


    m_mdiArea = new MyMdiArea();
    m_mdiArea->setBackground(Qt::NoBrush);
//    QString tabCHN = isChinese ? "页 1" : "Page 1";
    ui->tabWidget->addTab(m_mdiArea,"Page 1");
    ui->tabWidget->setStyleSheet("QTabWidget::pane#tabWidget{border: 1px solid #D2DEE7;background:#F2F2F2;}");
//    ui->leftWidget->setStyleSheet(".QWidget{background:#FFFFFF;}");
//    ui->stackedWidget->setStyleSheet(".QStackWidget{background:#FFFFFF;}");

    ui->tabWidget->tabBar()->setContextMenuPolicy(Qt::CustomContextMenu);

    m_menu = new QMenu(this);

    QString actionCHN = isChinese ? "删除":"Delete";
    QAction *m_actionDel = new QAction(actionCHN,m_menu);
    connect(m_actionDel,&QAction::triggered,this,&MainWindow::slotDel);

    m_menu->addAction(m_actionDel);
    connect(ui->tabWidget->tabBar(),&QTabBar::customContextMenuRequested,this,&MainWindow::slotPopMenu);

//    QString addpageCHN = isChinese ? "+ 新建页":"+ NewPage";
    m_addPagebtn = new QPushButton("+ NewPage", this);
    m_addPagebtn->setFixedSize(90,28);

    font.setFamily("等线");
    font.setPointSize(8);
    m_addPagebtn->setFont(font);

    m_addPagebtn->setStyleSheet("QPushButton{background-color:#2F7AFF;}");
    ui->tabWidget->setCornerWidget(m_addPagebtn,Qt::BottomLeftCorner);
    connect(m_addPagebtn,SIGNAL(clicked()),this,SLOT(onAddPagebtnClicked()));
    connect(ui->tabWidget, &QTabWidget::tabBarClicked, this, [=](int index)
        {
            ui->tabWidget->setCurrentIndex(index);
        });

    connect(ui->tabWidget, &QTabWidget::currentChanged, this, [=](int index)
        {
            if(index<0) return;
            auto mdi=dynamic_cast<MyMdiArea*>(ui->tabWidget->currentWidget());

            int i = 0;
            mdi->closeAllSubWindows();
            foreach (auto m_mdiwindow, mdi->subWidgetList)
            {
                mdi->addSubWindow(dynamic_cast<QMdiSubWindow*>(m_mdiwindow));
                dynamic_cast<QMdiSubWindow*>(m_mdiwindow)->setWidget(mdi->m_funcitonsession[i]);
                i +=1;
                m_mdiwindow->show();
                dynamic_cast<QMdiSubWindow*>(m_mdiwindow)->widget()->show();
                mdi->activeSubWindow();
            }
        });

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
    tempsub->show();// 可删除
    tempsub->hide();

    //读取历史使用的项目
    loadRecentOpenProject();

    //初始化默认接口数量
    ProjectObject &proObj = AppSingleton<ProjectObject>::instance();
    connect(&proObj,&ProjectObject::canNumChange,this,&MainWindow::getCANnum);
    connect(&proObj,&ProjectObject::linNumChange,this,&MainWindow::getLINnum);

    //初始化发送线程
    m_canSendThread = new QThread(this);
    SendCanMsgTask *sendCanMsgTask = new SendCanMsgTask;
    sendCanMsgTask->moveToThread(m_canSendThread);
    connect(m_canSendThread,&QThread::started,sendCanMsgTask,&SendCanMsgTask::run);
    connect(m_canSendThread,&QThread::finished,sendCanMsgTask,&QObject::deleteLater);
    connect(&proObj,&ProjectObject::proStatusChange,sendCanMsgTask,&SendCanMsgTask::onProStatusChange,Qt::QueuedConnection);
    m_canSendThread->start();

    //初始化接收线程
    m_canRecvThread = new CanReceiveThread(this);
    connect(m_canRecvThread,&CanReceiveThread::recvNewMsg,&AppSingleton<CanObject>::instance(),&CanObject::onRecvNewMsg,Qt::QueuedConnection);
    m_linRecvThread = new LinReceiveThread(this);
    connect(m_linRecvThread,&LinReceiveThread::recvNewMsg,&AppSingleton<LinObject>::instance(),&LinObject::onRecvNewMsg,Qt::QueuedConnection);

    //实例化ConnObject
    AppSingleton<ConnObject>::instance();

    //设置默认接口数量
    interfacepage = new InterfacePage(this);
    interfacepage->setModal(false);
    interfacepage->resize(410,237);
    AppSingleton<ProjectObject>::instance().resetChannelNum(Channel::CanChannel,2);
    initProjectHelper();
    ui->stackedWidget->setCurrentIndex(0);


    PythonQt::self()->init(PythonQt::IgnoreSiteModule|PythonQt::RedirectStdOut);


    ui->configureBtn->setFocus();
    qInfo()<<"start";
}

/// @date: 2023-12-15  13:52 change by ly
/// @brief:初始化所有按键的触发创建窗口
void MainWindow::initbutton()
{
    CustomAction *pAct = nullptr;

    //diag
    if(!m_diagMenu) m_diagMenu = new QMenu(this);
    pAct = new CustomAction(tr("Create DiagTask Window"));
    connect(pAct,&CustomAction::labelClick,[=](){newDefaultDiagsession();});
    m_diagMenu->addAction(pAct);

    //trace
    if(!m_traceMenu) m_traceMenu = new QMenu(this);
    pAct = new CustomAction(tr("Create Trace Window"));
    connect(pAct,&CustomAction::labelClick,[=](){newTraceWindow();});
    m_traceMenu->addAction(pAct);

    //graphic
    if(!m_graphicMenu) m_graphicMenu = new QMenu(this);
    pAct = new CustomAction(tr("Create Graphic Window"));
    connect(pAct,&CustomAction::labelClick,[=](){newGraphicWindow();});
    m_graphicMenu->addAction(pAct);

    //data
    if(!m_dataMenu) m_dataMenu = new QMenu(this);
    pAct = new CustomAction(tr("Create Data Window"));
    connect(pAct,&CustomAction::labelClick,[=](){newDataWindow();});
    m_dataMenu->addAction(pAct);

    //statistics
    if(!m_busLoadMenu) m_busLoadMenu = new QMenu(this);
    pAct = new CustomAction(tr("Create Statistics Window"));
    connect(pAct,&CustomAction::labelClick,[=](){newBusLoadWindow();});
    m_busLoadMenu->addAction(pAct);

    //logging
    if(!m_logViewMenu) m_logViewMenu = new QMenu(this);
    pAct = new CustomAction(tr("Create Logging Window"));
    connect(pAct,&CustomAction::labelClick,[=](){newLogViewWindow();});
    m_logViewMenu->addAction(pAct);

    //ecu nodes [can,lin]
    if(!m_ecuMenu) m_ecuMenu = new QMenu(this);
    pAct = new CustomAction(tr("Create CAN ECU Window"));
    connect(pAct,&CustomAction::labelClick,[=](){newCanEcuWindow();});
    m_ecuMenu->addAction(pAct);
    pAct = new CustomAction(tr("Create LIN ECU Window"));
    connect(pAct,&CustomAction::labelClick,[=](){newLinEcuWindow();});
    m_ecuMenu->addAction(pAct);

    //sendmessage   [can,lin]
    if(!m_sendMsgMenu) m_sendMsgMenu = new QMenu(this);
    pAct = new CustomAction(tr("Create CAN Message Window"));
    connect(pAct,&CustomAction::labelClick,[=](){newCanMsgWindow();});
    m_sendMsgMenu->addAction(pAct);
    pAct = new CustomAction(tr("Create LIN Message Window"));
    connect(pAct,&CustomAction::labelClick,[=](){newLinMsgWindow();});
    m_sendMsgMenu->addAction(pAct);

    //panel
    if(!m_panelMenu) m_panelMenu = new QMenu(this);
    pAct = new CustomAction(tr("Create Panel Window"));
    connect(pAct,&CustomAction::labelClick,[=](){newPanelWindow();});
    m_panelMenu->addAction(pAct);

    //replay
    if(!m_replayMenu) m_replayMenu = new QMenu(this);
    pAct = new CustomAction(tr("Create Replay Window"));
    connect(pAct,&CustomAction::labelClick,[=](){newReplayWindow();});
    m_replayMenu->addAction(pAct);

//    canAction = initToolBtn(ui->traceWBtn,&m_traceMenu,this);
//    connect(canAction,&CustomAction::labelClick,[=](){newTraceWindow();});
//    canAction =initToolBtn(ui->graphicWBtn,&m_graphicMenu,this);
//    connect(canAction,&CustomAction::labelClick,[=](){newGraphicWindow();});
//    canAction =initToolBtn(ui->dataWBtn,&m_dataMenu,this);
//    connect(canAction,&CustomAction::labelClick,[=](){newDataWindow();});
//    canAction =initToolBtn(ui->busloadWBtn,&m_busLoadMenu,this);
//    connect(canAction,&CustomAction::labelClick,[=](){newBusLoadWindow();});
//    canAction =initToolBtn(ui->logviewWBtn,&m_logViewMenu,this);
//    connect(canAction,&CustomAction::labelClick,[=](){newLogViewWindow();});
//    canAction =initToolBtn(ui->ecuWBtn,&m_ecuMenu,this);
//    connect(canAction,&CustomAction::labelClick,[=](){newEcuWindow();});
//    canAction =initToolBtn(ui->sendMsgWBtn,&m_sendMsgMenu,this);
//    connect(canAction,&CustomAction::labelClick,[=](){newSendMsgWindow();});
//    canAction =initToolBtn(ui->replayWBtn,&m_replayMenu,this);
//    connect(canAction,&CustomAction::labelClick,[=](){newReplayWindow();});
//    canAction =initToolBtn(ui->panelWBtn,&m_panelMenu,this);
//    connect(canAction,&CustomAction::labelClick,[=](){newPanelWindow();});
}

/// @date: 2023-12-15  13:52 change by ly
/// @brief:主界面按钮显示menu
void MainWindow::on_newtask_clicked()
{
    m_diagMenu->move(ui->newtask->mapToGlobal(QPoint(0,ui->newtask->height())));
    m_diagMenu->exec();
}

void MainWindow::on_traceWBtn_clicked()
{
    m_traceMenu->move(ui->traceWBtn->mapToGlobal(QPoint(0,ui->traceWBtn->height())));
    m_traceMenu->exec();
}

void MainWindow::on_graphicWBtn_clicked()
{
    m_graphicMenu->move(ui->graphicWBtn->mapToGlobal(QPoint(0,ui->graphicWBtn->height())));
    m_graphicMenu->exec();
}

void MainWindow::on_dataWBtn_clicked()
{
    m_dataMenu->move(ui->dataWBtn->mapToGlobal(QPoint(0,ui->dataWBtn->height())));
    m_dataMenu->exec();
}

void MainWindow::on_busloadWBtn_clicked()
{
    m_busLoadMenu->move(ui->busloadWBtn->mapToGlobal(QPoint(0,ui->busloadWBtn->height())));
    m_busLoadMenu->exec();
}

void MainWindow::on_logviewWBtn_clicked()
{
    m_logViewMenu->move(ui->logviewWBtn->mapToGlobal(QPoint(0,ui->logviewWBtn->height())));
    m_logViewMenu->exec();
}

void MainWindow::on_ecuWBtn_clicked()
{
    m_ecuMenu->move(ui->ecuWBtn->mapToGlobal(QPoint(0,ui->ecuWBtn->height())));
    m_ecuMenu->exec();
}

void MainWindow::on_sendMsgWBtn_clicked()
{
    m_sendMsgMenu->move(ui->sendMsgWBtn->mapToGlobal(QPoint(0,ui->sendMsgWBtn->height())));
    m_sendMsgMenu->exec();
}

void MainWindow::on_replayWBtn_clicked()
{
    m_replayMenu->move(ui->replayWBtn->mapToGlobal(QPoint(0,ui->replayWBtn->height())));
    m_replayMenu->exec();
}

void MainWindow::on_panelWBtn_clicked()
{
    m_panelMenu->move(ui->panelWBtn->mapToGlobal(QPoint(0,ui->panelWBtn->height())));
    m_panelMenu->exec();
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

void MainWindow::closeTab(const int& index)
{
    if (index == -1 || index == 0) {
        return;
    }
    // Removes the tab at position index from this stack of widgets.
    // The page widget itself is not deleted.
    ui->tabWidget->removeTab(index);//会内存泄露 删除页面   移除subwindow
}

MainWindow::~MainWindow()
{
    delete ui;

    m_canSendThread->quit();
    m_canSendThread->wait();
    m_canRecvThread->setRunning(false);
    m_canRecvThread->wait();
    m_linRecvThread->setRunning(false);
    m_linRecvThread->wait();
    saveRecentOpenProject();
}

void MainWindow::onAddPagebtnClicked()
{
    bool ok = false;
    QString windowName;
    QString info;
    if (isChinese)
    {
        windowName = "创建工作区";
        info = "请输入工作区的名称";
    }
    else
    {
        windowName = "Create Work Page";
        info = "Please enter the name of the work window you want to create.";
    }

    QString tempName = AppInputDialog::getText(this,
                                               windowName,
                                               info,
                                               tr("Page %1").arg(m_tabNum),
                                               &ok);
    if (!ok) return;
    addPage(ui->tabWidget->count(),tempName);
    m_tabNum += 1;
}


void MainWindow::onLeftBtnsClicked(int idx)
{
    ui->stackedWidget->setCurrentIndex(idx);
}

void MainWindow::openRecentProject(QAction *action)
{
    QMenu *menu = static_cast<QMenu*>(sender());
    int idx = menu->actions().indexOf(action);
    QString path = AppSingleton<ProjectObject>::instance().getHistoryPath()[idx];
    QFileInfo info(path);
    if(!info.isFile())
    {
        QString windowName;
        QString info;
        QStringList btn;
        if (isChinese)
        {
            windowName = "加载错误";
            info = "历史项目已被移除";
            btn <<"确定";
        }
        else
        {
            windowName = "Load Error";
            info = "The historical project you selected has been removed.";
            btn <<"OK";
        }
        AppMessageBox::critical(this,windowName,info,btn);
        AppSingleton<ProjectObject>::instance().removeHistoryPath(path);
        setRecentProjectAction();
        return;
    }
    if(!AppSingleton<ProjectSaveHelper>::instance().newProject()) return;
    m_projectLoadHelper->loadProject(path);
}

void MainWindow::newTraceWindow()
{
    QString windowName = tr("Trace Window %1").arg(m_traceNum);
    TracePage *t = new TracePage;
    AppSingleton<ProjectSaveHelper>::instance().keepWorkWidget(t);
    createWorkWidnow(m_traceMenu,t,windowName,m_traceNum);
}

void MainWindow::newGraphicWindow()
{
    QString windowName = tr("Graphic Window %1").arg(m_graphicNum);
    GraphicWidget *g = new GraphicWidget;
    AppSingleton<ProjectSaveHelper>::instance().keepWorkWidget(g);
    createWorkWidnow(m_graphicMenu,g,windowName,m_graphicNum);
}

void MainWindow::newDataWindow()
{
    QString windowName = tr("Data Window %1").arg(m_dataNum);
    DataWindow *d = new DataWindow;
    AppSingleton<ProjectSaveHelper>::instance().keepWorkWidget(d);
    createWorkWidnow(m_dataMenu,d,windowName,m_dataNum);
}

void MainWindow::newBusLoadWindow()
{
    QString windowName = tr("Statistics Window %1").arg(m_busloadNum);
    BusLoadPage *b = new BusLoadPage;
    AppSingleton<ProjectSaveHelper>::instance().keepWorkWidget(b);
    auto *sub = createWorkWidnow(m_busLoadMenu,b,windowName,m_busloadNum);
    sub->resize(1145,700);
}

void MainWindow::newLogViewWindow()
{
    QString windowName = tr("Logging Window %1").arg(m_logviewNum);
    LogViewWidget *l = new LogViewWidget;
    AppSingleton<ProjectSaveHelper>::instance().keepWorkWidget(l);
    createWorkWidnow(m_logViewMenu,l,windowName,m_logviewNum);
}

void MainWindow::newCanEcuWindow()
{
    QString windowName = tr("CAN ECU Window %1").arg(m_ecuNum);
    SimulationPage *s = new SimulationPage(Channel::CanChannel);
    AppSingleton<ProjectSaveHelper>::instance().keepWorkWidget(s);
    createWorkWidnow(m_ecuMenu,s,windowName,m_ecuNum);
}

void MainWindow::newLinEcuWindow()
{
    QString windowName = tr("LIN ECU Window %1").arg(m_ecuNum);
    SimulationPage *s = new SimulationPage(Channel::LinChannel);
    AppSingleton<ProjectSaveHelper>::instance().keepWorkWidget(s);
    createWorkWidnow(m_ecuMenu,s,windowName,m_ecuNum);
}

void MainWindow::newCanMsgWindow()
{
    QString windowName = tr("Send CAN Message Window %1").arg(m_sendmsgNum);
    SendCanMsgWidget *s = new SendCanMsgWidget;
    AppSingleton<ProjectSaveHelper>::instance().keepWorkWidget(s);
    createWorkWidnow(m_sendMsgMenu,s,windowName,m_sendmsgNum);
}

void MainWindow::newLinMsgWindow()
{
    QString windowName = tr("Send LIN Message Window %1").arg(m_sendmsgNum);
    SendLinMsgWidget *s = new SendLinMsgWidget;
    AppSingleton<ProjectSaveHelper>::instance().keepWorkWidget(s);
    createWorkWidnow(m_sendMsgMenu,s,windowName,m_sendmsgNum);
}

void MainWindow::newReplayWindow()
{
    QString windowName = tr("Replay Window %1").arg(m_replyNum);
    ReplayCanWidget *r = new ReplayCanWidget;
    AppSingleton<ProjectSaveHelper>::instance().keepWorkWidget(r);
    QMdiSubWindow *sub = createWorkWidnow(m_replayMenu,r,windowName,m_replyNum);
    sub->setWindowFlags(sub->windowFlags() & ~Qt::WindowMaximizeButtonHint);
    sub->setFixedSize(628,429);
}

void MainWindow::newPanelWindow()
{
    QString windowName = tr("Panel Window %1").arg(m_panelNum);
    CanPanelWidget *c = new CanPanelWidget;
    AppSingleton<ProjectSaveHelper>::instance().keepWorkWidget(c);
    createWorkWidnow(m_panelMenu,c,windowName,m_panelNum);
}

//新建诊断会话
void MainWindow::newDefaultDiagsession()
{
    newDiagsession();
}

QMdiSubWindow * MainWindow::newDiagsession(QString titleName)
{

    QString tempName = "Diagnostic Window";

    if(!isOpenPro)
    {
//        bool isOK;
//        QString udsCHN = isChinese ? tr("诊断窗口 %1").arg(m_diagNameNum) : tr("Diagnostic Window %1").arg(m_diagNameNum);
//        QString winName = isChinese ? "创建诊断窗口" : "Create Diagnostic Window";
//        QString info = isChinese ? "请输入将要创建的诊断窗口名称" : "Please enter the name of the diagnostic window you want to create.";
//        tempName = AppInputDialog::getText(this,winName,info,udsCHN,&isOK);
//        if (!isOK)
//        {
//            return nullptr;
//        }
        tempName = isChinese ? tr("诊断窗口 %1").arg(m_diagNameNum) : tr("Diagnostic Window %1").arg(m_diagNameNum);
        if(tempName.isEmpty()) return nullptr;
    }
    else
    {
        tempName = titleName;
    }

    m_diagNameNum +=1;

    QMdiSubWindow *m_mdiwindow = new QMdiSubWindow(dynamic_cast<MyMdiArea *>(ui->tabWidget->currentWidget()));

    m_mdiwindow->setStyle(new Myproxystyle(tempName));
    auto m_diag = new DiagnosticWindow(tempName,cannums,linnums);
    AppSingleton<ProjectSaveHelper>::instance().keepWorkWidget(m_diag);

    m_mdiwindow->setWidget(m_diag);
    m_mdiwindow->setGeometry(0,0,1000,800);
    m_mdiwindow->show();
    m_mdiwindow->widget()->show();

    auto mdi=dynamic_cast<MyMdiArea*>(ui->tabWidget->currentWidget());
    if(!mdi->subWidgetList.contains(m_mdiwindow))
    {
        mdi->subWidgetList.append(m_mdiwindow);
        mdi->m_funcitonsession.append(m_diag);
    }
    CustomAction *option = new CustomAction(tempName,true);
    connect(option,&CustomAction::labelClick,[=]()
                {
                    auto temp_mdi = dynamic_cast<MyMdiArea *>(ui->tabWidget->currentWidget());

                    if (dynamic_cast<MyMdiArea *>(m_mdiwindow->mdiArea()) != temp_mdi)
                    {
                        temp_mdi->addSubWindow(m_mdiwindow);
                        m_mdiwindow->show();
                        m_mdiwindow->widget()->show();
                        temp_mdi->activeSubWindow();

                    }
                    else
                    {
                        m_mdiwindow->show();
                        m_mdiwindow->widget()->show();
                    }
                    if(!temp_mdi->m_funcitonsession.contains(m_diag))
                    {
                        temp_mdi->subWidgetList.append(m_mdiwindow);
                        temp_mdi->m_funcitonsession.append(m_diag);
                    }

                });

    connect(option,&CustomAction::delClick,[=]()
                {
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
                    delete m_mdiwindow;
                    m_diagMenu->removeAction(option);
                });
    m_diagMenu->addAction(option);
    return m_mdiwindow;
}

void MainWindow::quickCreateGraphic()
{
    newGraphicWindow();
}

void MainWindow::quickCreateData()
{
    newDataWindow();
}

void MainWindow::initAllWinNum()
{
    m_diagNameNum = 1;
    m_tabNum = 2;
    m_traceNum = 1;
    m_graphicNum = 1;
    m_dataNum = 1;
    m_busloadNum = 1;
    m_logviewNum = 1;
    m_ecuNum = 1;
    m_sendmsgNum = 1;
    m_replyNum = 1;
    m_panelNum = 1;
}

void MainWindow::initProjectHelper()
{
    ProjectSaveHelper &obj = AppSingleton<ProjectSaveHelper>::instance();
    obj.setMainwindow(*this);

    //m_projectSaveHelper = new ProjectSaveHelper(*this); //改成单例类
    m_projectLoadHelper = new ProjectLoadHelper(*this);
}

void MainWindow::addPage(int idx, const QString &name)
{
//    QWidget *w = new QWidget(ui->tabWidget);
    MyMdiArea *area = new MyMdiArea(ui->tabWidget);

//    QMdiSubWindow *sub = area->addSubWindow(w);
//    //去掉拖影
//    sub->show();
//    sub->hide();

    area->setBackground(Qt::NoBrush);
    ui->tabWidget->insertTab(idx,area,name);
    //    ui->tabWidget->currentWidget()->setStyleSheet("background-color:#FFFAFA;");
}

void MainWindow::setRecentProjectAction()
{
    QStringList hp = AppSingleton<ProjectObject>::instance().getHistoryPath();
    if(ui->actionOpen_Recent->menu())
    {
        delete ui->actionOpen_Recent->menu();
    }

    //如果没有历史项目，就不要显示Open_Recent
    if(hp.size()==0)
    {
        ui->actionOpen_Recent->setVisible(false);
        return;
    }
    else
    {
        ui->actionOpen_Recent->setVisible(true);
    }

    QMenu *menu = new QMenu(this);
    for(int i =0;i<hp.size();++i)
    {
        QString projectName = m_projectLoadHelper->filePathToProjectName(hp[i]);
        menu->addAction(projectName);
    }
    ui->actionOpen_Recent->setMenu(menu);
    connect(menu,&QMenu::triggered,this,&MainWindow::openRecentProject);
}

void MainWindow::loadRecentOpenProject()
{
    const QString fileName = QDir::homePath() + "/AppData/Local/SapaProject/historyProject";
    QFile file(fileName);
    QStringList pathList;
    if(file.open(QIODevice::ReadOnly))
    {
        for(int i =0;i<5;++i)
        {
            QString path = file.readLine().trimmed();
            if(path.isEmpty()) break;
            pathList.push_front(path);//
        }
        file.close();
    }

    const int size = pathList.size();
    for(int i =0;i<size;++i)
    {
        QFileInfo info(pathList[i]);
        qDebug() << pathList;
        if(info.isFile()) AppSingleton<ProjectObject>::instance().addHistoryPath(pathList[i]);
    }
    setRecentProjectAction();
}

void MainWindow::saveRecentOpenProject()
{
    const QString fileName = QDir::homePath() + "/AppData/Local/SapaProject/historyProject";
    QFile file(fileName);
    if(file.open(QIODevice::WriteOnly | QIODevice::Truncate))
    {
        QStringList list = AppSingleton<ProjectObject>::instance().getHistoryPath();
        for(int i =0;i<list.size();++i)
        {
            file.write(list[i].toUtf8() + "\n");
        }
        file.close();
    }
}

/// @date: 2023.08.30 change by ly
/// @brief:
/// 初始化页面时，获取默认的通道配置数
void MainWindow::getCANnum(int num)
{
    cannums = num;
}

void MainWindow::getLINnum(int num)
{
    linnums = num;
}

void MainWindow::on_interfaceBtn_clicked()
{
    interfacepage->show();
}

void MainWindow::on_mappingBtn_clicked()
{
    if (mappingpage == nullptr)
    {
        mappingpage = new MappingPage(this);
        mappingpage->setModal(false);
        mappingpage->resize(590,400);
    }
    mappingpage->show();
}

void MainWindow::on_loadDatabaseBtn_clicked()
{
    if (databasepage == nullptr)
    {
        databasepage = new DatabasePage(this);
        databasepage->setModal(false);
        databasepage->resize(630,395);
    }
    databasepage->show();
}

void MainWindow::on_hardwareBtn_clicked()
{
    if (m_devConfig == nullptr)
    {

        m_devConfig = new DeviceConfig(this,cannums,linnums);
        m_devConfig->setModal(false);
        ProjectObject &obj = AppSingleton<ProjectObject>::instance();
        connect(&obj,&ProjectObject::canNumChange,m_devConfig,&DeviceConfig::onUpdatecanChnList);
        connect(&obj,&ProjectObject::linNumChange,m_devConfig,&DeviceConfig::onUpdateChnList);
        m_devConfig->initAndShow();
    }
    else
    {
        m_devConfig->initAndShow();
    }
    m_devConfig->resize(920,620);
}

MyMdiArea::MyMdiArea(QWidget *parent):QMdiArea(parent)
{

}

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
    dynamic_cast<QAbstractScrollArea *>(mdi)->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    mdi->tileSubWindows();
    this->showFullScreen();
    this->showMaximized();
}

void MainWindow::on_actionMessage_Sender_triggered()
{
    m_msgsend = new MsgSenderDialog(this);
    m_msgsend->setWindowFlags(Qt::Drawer);
    m_msgsend->show();
}


/// @date: 2023.08.30 change by ly
/// @brief:temporarily blocked in mainwindow
///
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

void MainWindow::on_actionLog2Csv_triggered()
{
    if (m_Log2Csv == nullptr) {
        m_Log2Csv = new Log2Csv(this);
    }

    QString logCHN = isChinese ? "CSV日志转换窗口" : "LogToCsv Convertor";
//    m_Log2Csv->setWindowTitle(logCHN);
    m_Log2Csv->setWindowTitle(logCHN);
    Qt::WindowFlags flags = m_Log2Csv->windowFlags();
    m_Log2Csv->setWindowFlags(flags & ~Qt::WindowContextHelpButtonHint);
    m_Log2Csv->setWindowFlags(Qt::Drawer);
    if (m_Log2Csv->exec() == QDialog::Rejected) {
        m_Log2Csv = nullptr;
    }
}



void MainWindow::on_projectStartBtn_clicked()
{
    ProjectObject &proObj = AppSingleton<ProjectObject>::instance();
    if(proObj.isRunning()) //停止项目
    {
        proObj.setRunning(false);
        m_canRecvThread->setRunning(false);
        m_linRecvThread->setRunning(false);
        BsCore &bscore = AppSingleton<BsCore>::instance();
        emit bscore.eventTrigger(BsCore::eStop, QVariant("default"));
        ui->projectStartBtn->setText(isChinese ? "开始" : "Start");
    }
    else //开始项目
    {
        //如果绑定的channel数量不等于项目的channel数量，需要提示
        if(proObj.getAllProjectChnNum() != AppSingleton<ConnObject>::instance().getUsedRealChnNum())
        {
            QString title = "Please confirm start";
            QString content = "Detected unbind ports in the project,do you want to continue starting the project?";
            QString yesStr = "Yes";
            QString noStr = "No";
            if(isChinese)
            {
                title = "请确认运行项目";
                content = "检测到有未绑定的端口,您需要继续启动该项目吗？";
                yesStr = "是";
                noStr = "否";
            }
            QString ret = AppMessageBox::question(this,title,content,{yesStr,noStr});
            if(ret != yesStr) return;
        }
        proObj.setRunning(true);
        m_canRecvThread->setRunning(true);
        m_canRecvThread->start();
        m_linRecvThread->setRunning(true);
        m_linRecvThread->start();
        emit AppSingleton<BsCore>::instance().eventTrigger(BsCore::eStart, QVariant("default"));
        ui->projectStartBtn->setText(isChinese ? "停止" : "Stop");
    }
}

//void MainWindow::on_projectStopBtn_clicked()
//{
//    ui->projectStartBtn->setEnabled(true);
////    ui->projectStopBtn->setEnabled(false);
//    AppSingleton<ProjectObject>::instance().setRunning(false);
//    BsCore &bscore = AppSingleton<BsCore>::instance();
//    emit bscore.eventTrigger(BsCore::eStop, QVariant("default"));
//}

void MainWindow::on_actionNew_Project_triggered()
{
    if(!AppSingleton<ProjectSaveHelper>::instance().newProject()) return;
    setWindowTitle("BusInsight: New Project");
}

void MainWindow::on_actionOpen_Project_triggered()
{
    isOpenPro = true;
    QString fileName = QFileDialog::getOpenFileName(this,"Open Project","./","(*.xml)");
    if(fileName.isEmpty()) return;
    if(!AppSingleton<ProjectSaveHelper>::instance().newProject()) return;
    m_projectLoadHelper->loadProject(fileName);
    isOpenPro = false;
}

void MainWindow::on_actionSave_triggered()
{
    saveProject();
}

void MainWindow::on_actionSave_As_triggered()
{
    saveAsProject();
}

void MainWindow::on_actionExport_Project_triggered()
{
    QString exeDir = QCoreApplication::applicationDirPath();
    QString name = isChinese ? "导出项目" : "Export Project";
    QString dir = QFileDialog::getExistingDirectory(this,name,exeDir);
    if(dir.isEmpty()) return;

    QString projectName = QDir(dir).dirName();
    QString savePath = QString("%1/%2.xml").arg(dir,projectName);
    ProjectSaveHelper &obj = AppSingleton<ProjectSaveHelper>::instance();
    obj.saveProject(savePath);
    //使用到的数据库也都移动过去
    auto pathMap = AppSingleton<DataBaseManager>::instance().getDbFilePathMap();
    for(auto it = pathMap.begin();it!=pathMap.end();++it)
    {
        QFileInfo info(it.value());
        const QString newName = QString("%1/%2").arg(dir,info.fileName());
        QFile::copy(it.value(),newName);
    }
}

void MainWindow::on_actionImport_Project_triggered()
{
    QString exeDir = QCoreApplication::applicationDirPath();
    QString name = isChinese ? "导入项目" : "Import Project";
    QString dir = QFileDialog::getExistingDirectory(this,name,exeDir);
    if(dir.isEmpty()) return;

    QString projectName = QDir(dir).dirName();
    QString loadPath = QString("%1/%2.xml").arg(dir,projectName);
    if(!QFileInfo(loadPath).isFile())
    {
        if (isChinese)
        {
            AppMessageBox::critical(this,"导入项目失败","未找到当前路径下的项目。",{"确定"});
        }
        else
        {
            AppMessageBox::critical(this,"Import project failed","There are no project files in this path.",{"Yes"});
        }

        return;
    }
    if(!AppSingleton<ProjectSaveHelper>::instance().newProject()) return;
    m_projectLoadHelper->loadProject(loadPath);
}

void MainWindow::on_actionExit_triggered()
{
    close();
}

void MainWindow::on_actionabout_triggered()
{
    AboutDialog dialog(this);
    dialog.setWindowFlags(Qt::Drawer);
    dialog.exec();
}


void MainWindow::on_actionLIN_LDF_Browser_triggered()
{
    QStringList paraList;
    QString name = isChinese ? "选择LDF文件" : "select LDF file";
    auto str=QFileDialog::getOpenFileName(this,name);
    if(str.isEmpty())
        return;
    paraList<<str;
    QProcess process(this);
    process.startDetached("LDF_Browser.exe", paraList );
}


void MainWindow::on_actionCAN_Db_Browser_triggered()
{
    QStringList paraList;
    QString name = isChinese ? "选择DBC文件" : "select DBC file";
    auto str=QFileDialog::getOpenFileName(this,name);
    if(str.isEmpty())
        return;
    paraList<<str;
    QProcess process(this); //启动外部程序
    qInfo()<<process.startDetached("dbc_browser.exe", paraList);
}

void MainWindow::creatUpgradeWindow()
{
    upgrade = new UpdateDialog(this);
    connect(upgrade, &UpdateDialog::newVersionNotify, this, &MainWindow::noticefyNewVersion);
    upgrade->hide();
    upgrade->checkForUpdates();
}

void MainWindow::noticefyNewVersion()
{

}

void MainWindow::on_actionchinese_triggered()
{
    if(!isChinese)
    {
        QSettings *settings = SettingsManager::settings();
        settings->setValue("languagesetting", QVariant(true));

        AppMessageBox::information(this,"Attention","New language will be applied after reboot!",{"Ok"});
    }

}

void MainWindow::on_actionEnglish_triggered()
{
    if(isChinese)
    {
        QSettings *settings = SettingsManager::settings();
        settings->setValue("languagesetting", QVariant(false));

        AppMessageBox::information(this,"注意","新语言将在软件重启后生效！",{"确定"});
    }
}

void MainWindow::on_actionNew_Version_triggered()
{
    upgrade=new UpdateDialog(this);
    connect(upgrade,&QDialog::finished,upgrade,&QObject::deleteLater);
    upgrade->setWindowFlags(Qt::Drawer);
    upgrade->exec();
}

void MainWindow::on_sapyide_clicked()
{
    if (msapyIDE == nullptr)
    {
        msapyIDE = new pythonIDE(this,cannums,linnums);
        ProjectObject &proObj = AppSingleton<ProjectObject>::instance();
        connect(&proObj,&ProjectObject::canNumChange,msapyIDE,&pythonIDE::updateCAN);
        connect(&proObj,&ProjectObject::linNumChange,msapyIDE,&pythonIDE::updateLIN);
        msapyIDE->setWindowFlags(Qt::Drawer);
        msapyIDE->show();
//        msapyIDE->hide();
    }
    else
    {
        msapyIDE->show();
    }
}


void MainWindow::on_pythonWBtn_clicked()
{
    if (consoleWindow == nullptr)
    {
        BsCore &bscore = AppSingleton<BsCore>::instance();
        PythonQtScriptingConsole *console = bscore.container()->createNewConsole(this, Qt::WindowMinMaxButtonsHint);
        consoleWindow = new pythonConsoleWindow(console, this);
        consoleWindow->setWindowFlags(Qt::Drawer);
        consoleWindow->show();
//        consoleWindow->setHidden(true);
    }
    else
    {
        consoleWindow->show();
    }
}

void MainWindow::keyPressEvent(QKeyEvent *event)
{
    BsCore &bscore = AppSingleton<BsCore>::instance();
    emit bscore.eventTrigger(BsCore::eKey, QString::number(event->key(),16));
}

bool MainWindow::saveProject()
{
    const QString curProPath = AppSingleton<ProjectObject>::instance().getProjectPath();
    if(curProPath.isEmpty()) return saveAsProject();
    AppSingleton<ProjectSaveHelper>::instance().saveProject(curProPath);
    return true;
}

bool MainWindow::saveAsProject()
{
    QString dir = AppSingleton<ProjectObject>::instance().getProjectPath();
    if(dir.isEmpty()) dir = QString("%1/New Project.xml").arg(QCoreApplication::applicationDirPath());
    QString fileName = QFileDialog::getSaveFileName(this,"Save Project",dir,"(*.xml)");
    if(fileName.isEmpty()) return false;
    AppSingleton<ProjectSaveHelper>::instance().saveProject(fileName);
    return true;
}

pythonIDE *MainWindow::mgetSapyIDE() const
{
    return msapyIDE;
}

pythonConsoleWindow *MainWindow::mconsoleWindow() const
{
    return consoleWindow;
}

void MainWindow::closeEvent(QCloseEvent *event)
{
    QStringList btnNames = {tr("Save"),tr("Discard"),tr("Cancel")};
    QString ret = AppMessageBox::question(this,
                                          tr("Quit"),
                                          tr("The running project is going to be closed, current settings will be lost.Do you want to save the settings?"),
                                          btnNames);
    int idx = btnNames.indexOf(ret);
    if(idx == 0)
    {
        if(!saveProject()) event->ignore();
        else event->accept();
    }
    else if(idx == 1)
    {
        event->accept();
    }
    else
    {
        event->ignore();
    }
}
