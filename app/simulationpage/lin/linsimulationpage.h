#ifndef LINSIMULATIONPAGE_H
#define LINSIMULATIONPAGE_H

#include <QWidget>
class QStackedWidget;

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
    //QList<LinSimulationPage>
};

#endif // LINSIMULATIONPAGE_H
