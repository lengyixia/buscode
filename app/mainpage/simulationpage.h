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

private slots:
    void onCustomItemClicked(Channel::ChannelType type,int row);
    void onCanNumChange(int num);

    void on_showOrHideBtn_clicked();

    void on_startBtn_clicked();

    void on_stopBtn_clicked();

private:
    Ui::SimulationPage *ui;
    NetWrokDisplayTree *m_netWorkDisplayTree = nullptr;
    QList<SimulationArea*> m_canSimulationPages;
};

#endif // SIMULATIONPAGE_H
