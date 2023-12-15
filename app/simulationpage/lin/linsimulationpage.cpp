#include "linsimulationpage.h"
#include "netwrokdisplaytree.h"
#include "projectobject.h"

#include <QSplitter>
#include <QStackedWidget>
#include <QVBoxLayout>

LinSimulationPage::LinSimulationPage(QWidget *parent)
    : QWidget(parent)
{
    QSplitter *splitter = new QSplitter(this);
    splitter->setOrientation(Qt::Horizontal);
    splitter->setHandleWidth(2);

    NetWrokDisplayTree *displayTree = new NetWrokDisplayTree(Channel::LinChannel,this);
    displayTree->setMinimumWidth(100);
    splitter->addWidget(displayTree);
    splitter->setCollapsible(0,false);
    m_stackedWidget = new QStackedWidget(this);
    splitter->addWidget(m_stackedWidget);

    QVBoxLayout *vLayout = new QVBoxLayout(this);
    vLayout->setSpacing(0);
    vLayout->setContentsMargins(0,0,0,0);
    vLayout->addWidget(splitter);

    connect(displayTree,&NetWrokDisplayTree::customItemClicked,this,&LinSimulationPage::onCustomItemClicked);

    ProjectObject &obj = AppSingleton<ProjectObject>::instance();
    connect(&obj,&ProjectObject::canNumChange,this,&LinSimulationPage::onLinNumChange);

    onLinNumChange(obj.getChannelNum(Channel::LinChannel));
}

void LinSimulationPage::onCustomItemClicked(int row)
{
    m_stackedWidget->setCurrentIndex(row);
}

void LinSimulationPage::onLinNumChange(int num)
{

}
