#ifndef DIAGNOSISPAGE_H
#define DIAGNOSISPAGE_H

#include <QWidget>
#include "diagnosticwindow.h"
#include "QMdiArea"
class QButtonGroup;

namespace Ui {
class DiagnosisPage;
}

class DiagnosisPage : public QWidget
{
    Q_OBJECT

public:
    explicit DiagnosisPage(QWidget *parent = nullptr/*,SimulationView *,QString name = ""*/);
    ~DiagnosisPage();

    void newDiagsession();

public slots:


private slots:
    void onTopBtnsClicked(int idx);

private:
    int m_diagNameNum = 0;
    Ui::DiagnosisPage *ui;
    QButtonGroup *m_topBtnGroup = nullptr;
//    DiagnosticWindow *m_diag;
//    QMdiSubWindow *m_mdiwindow;
    QMenu* menuSelection=nullptr;
    QMdiArea *m_mdiArea = nullptr;
};

#endif // DIAGNOSISPAGE_H
