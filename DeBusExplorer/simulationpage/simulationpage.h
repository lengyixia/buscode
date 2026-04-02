#ifndef SIMULATIONPAGE_H
#define SIMULATIONPAGE_H

#include <QWidget>
#include "channel.h"
class QStackedWidget;
class SimulationArea;
class NetWrokDisplayTree;

//对应着程序中的“ECU节点”窗口
//主要功能：存储了多个SimulationArea页面，使用QTreeWidget进行翻页
class SimulationPage : public QWidget
{
    Q_OBJECT
public:
    explicit SimulationPage(ChannelType type,QWidget *parent = nullptr);

    ChannelType getChannelType() {return m_chnType;}
    QList<SimulationArea*> getAllSimulationPages() {return m_simulationPages;}
    QString addNewNodeFromDb(const QString &channelName,const QString &nodeNameInDb,const QString &linNodeType);//add node by script
    SimulationArea* addSimulationArea(const QString &channelName);

private slots:
    void onCustomItemClicked(int row);
    void onChannelNumChange(int num);


private:
    QStackedWidget *m_stackedWidget = nullptr;
    QList<SimulationArea*> m_simulationPages;
    QSet<QString> m_chnSet;
    ChannelType m_chnType;
    NetWrokDisplayTree *p_displayTree = nullptr;
};

#endif // SIMULATIONPAGE_H
