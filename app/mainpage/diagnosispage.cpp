#include "diagnosispage.h"
#include "ui_diagnosispage.h"
#include <QButtonGroup>

DiagnosisPage::DiagnosisPage(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::DiagnosisPage)
{
    ui->setupUi(this);

    m_topBtnGroup = new QButtonGroup(this);
    m_topBtnGroup->addButton(ui->sendBtn,0);
    m_topBtnGroup->addButton(ui->settingBtn,1);
    m_topBtnGroup->addButton(ui->transportBtn,2);
    m_topBtnGroup->addButton(ui->diagnosticBtn,3);
    connect(m_topBtnGroup,QOverload<int>::of(&QButtonGroup::buttonClicked),this,&DiagnosisPage::onTopBtnsClicked);
}

DiagnosisPage::~DiagnosisPage()
{
    delete ui;
}

void DiagnosisPage::onTopBtnsClicked(int idx)
{
    ui->stackedWidget->setCurrentIndex(idx);
}
