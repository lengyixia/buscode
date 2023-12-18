#ifndef SIMULATIONPAGE_H
#define SIMULATIONPAGE_H

#include <QWidget>
#include "channel.h"
class QStackedWidget;
class SimulationArea;

class SimulationPage : public QWidget
{
    Q_OBJECT
public:
    explicit SimulationPage(Channel::ChannelType type,QWidget *parent = nullptr);

    Channel::ChannelType getChannelType() {return m_chnType;}
    QList<SimulationArea*> getAllCanSimulationPages() {return m_simulationPages;}

private slots:
    void onCustomItemClicked(int row);
    void onChannelNumChange(int num);

private:
    QStackedWidget *m_stackedWidget = nullptr;
    QList<SimulationArea*> m_simulationPages;
    Channel::ChannelType m_chnType;
};

#endif // SIMULATIONPAGE_H
