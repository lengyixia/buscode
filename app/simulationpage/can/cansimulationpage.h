#ifndef CANSIMULATIONPAGE_H
#define CANSIMULATIONPAGE_H

#include <QWidget>
class QStackedWidget;
class SimulationArea;

class CanSimulationPage : public QWidget
{
    Q_OBJECT
public:
    explicit CanSimulationPage(QWidget *parent = nullptr);

    QList<SimulationArea*> getAllCanSimulationPages() {return m_canSimulationPages;}


private slots:
    void onCustomItemClicked(int row);
    void onCanNumChange(int num);

private:
    QStackedWidget *m_stackedWidget = nullptr;
    QList<SimulationArea*> m_canSimulationPages;
};

#endif // CANSIMULATIONPAGE_H
