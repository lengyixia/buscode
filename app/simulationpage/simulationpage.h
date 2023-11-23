#ifndef SIMULATIONPAGE_H
#define SIMULATIONPAGE_H

#include <QWidget>
#include "channel.h"
class NetWrokDisplayTree;
class SimulationArea;

namespace Ui {
class SimulationPage;
}

class SimulationPage : public QWidget
{
    Q_OBJECT

public:
    explicit SimulationPage(QWidget *parent = nullptr);
    ~SimulationPage();

    QList<SimulationArea*> getAllCanSimulationPages() {return m_canSimulationPages;}

private slots:
    void onCustomItemClicked(Channel::ChannelType type,int row);
    void onCanNumChange(int num);

private:
    Ui::SimulationPage *ui;
    NetWrokDisplayTree *m_netWorkDisplayTree = nullptr;
    QList<SimulationArea*> m_canSimulationPages;
};

#endif // SIMULATIONPAGE_H
