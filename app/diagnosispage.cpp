#include "diagnosispage.h"
#include "ui_diagnosispage.h"
//#include "simulationview.h"
#include <QButtonGroup>
#include <QMdiArea>
#include <QWindow>
#include "wizbus_docan.h"
#include "wizbus_basic.h"
#include "wizbus_basic_c++.h"
#include "projectobject.h"
#include "QMdiSubWindow"


int m_udsResult =0;
DiagnosisPage::DiagnosisPage(QWidget *parent/*,SimulationView *view,QString name*/) :
    QWidget(parent),
    ui(new Ui::DiagnosisPage)
{
    ui->setupUi(this);

//    m_topBtnGroup = new QButtonGroup(this);
//    m_topBtnGroup->addButton(ui->sendBtn,0);
//    m_topBtnGroup->addButton(ui->settingBtn,1);
//    m_topBtnGroup->addButton(ui->transportBtn,2);
//    m_topBtnGroup->addButton(ui->diagnosticBtn,3);
//    m_topBtnGroup->addButton(ui->newdiagsession,4);
//    connect(m_topBtnGroup,QOverload<int>::of(&QButtonGroup::buttonClicked),this,&DiagnosisPage::onTopBtnsClicked);

    menuSelection=new QMenu(this); //创建弹出式菜单
    QAction *m_diagSetting = new QAction("New Dignostic\nSession",menuSelection);

    ui->toolButton->setPopupMode(QToolButton::MenuButtonPopup);
    ui->toolButton->setToolButtonStyle(Qt::ToolButtonTextBesideIcon);
    ui->toolButton->setDefaultAction(m_diagSetting);//关联Action



    connect(m_diagSetting,&QAction::triggered,this,&DiagnosisPage::newDiagsession);

    m_mdiArea = ui->mdiArea;
    QWidget *tempw = new QWidget;
    QMdiSubWindow *tempsub = m_mdiArea->addSubWindow(tempw);
    tempsub->show();
    tempsub->hide();

}

DiagnosisPage::~DiagnosisPage()
{
    delete ui;
}

void DiagnosisPage::newDiagsession()
{

    QString tempName = "CAN3" ;//+ QString::number(m_diagNameNum);
    m_diagNameNum +=1;

    auto m_mdiwindow = new QMdiSubWindow(m_mdiArea);

    auto m_diag = new DiagnosticWindow(tempName,0);

//    ProjectObject &obj = AppSingleton<ProjectObject>::instance();
//    connect(&obj,&ProjectObject::canNumChange,m_diag,&DiagnosticWindow::canNumchange);


    QString nname = "CAN3" ;//m_udsDialog->m_name.split('.').at(0);
    wb_uint16_t m_len =1000;
    wbOpenChannel((wb_int8_t*)nname.toLatin1().data(),m_len);
//    connect(m_diag,&DiagnosticWindow::updaterecdata,m_diag,&DiagnosticWindow::updateline,Qt::QueuedConnection);
    m_udsResult = wbSetDoCanRecvDataCallBackObj((const wb_int8_t *)nname.toLatin1().data(),std::bind(&DiagnosticWindow::updatedata,m_diag,std::placeholders::_1,std::placeholders::_2));

    m_mdiwindow->setWidget(m_diag);
    m_mdiwindow->resize(1000,700);

    m_mdiwindow->show();

    menuSelection->addAction(tempName,[=](){
        m_mdiwindow->show();
        m_mdiwindow->widget()->show();
    });

    ui->toolButton->setMenu(menuSelection); //设置下拉菜单
}

void DiagnosisPage::onTopBtnsClicked(int idx)
{
//    ui->stackedWidget->setCurrentIndex(idx);

//    if (idx == 4)
//    {
//        newDiagsession();
//    }
}


