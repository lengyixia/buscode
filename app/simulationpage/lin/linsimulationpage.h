#ifndef LINSIMULATIONPAGE_H
#define LINSIMULATIONPAGE_H

#include <QWidget>
class QStackedWidget;
class SimulationArea;

class LinSimulationPage : public QWidget
{
    Q_OBJECT
public:
    explicit LinSimulationPage(QWidget *parent = nullptr);

private slots:
    void onCustomItemClicked(int row);
    void onLinNumChange(int num);

private:
    QStackedWidget *m_stackedWidget  = nullptr;
    QList<SimulationArea*> m_linSimulationPages;
};

#endif // LINSIMULATIONPAGE_H
