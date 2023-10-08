#ifndef DIAGNOSISPAGE_H
#define DIAGNOSISPAGE_H

#include <QWidget>
class QButtonGroup;

namespace Ui {
class DiagnosisPage;
}

class DiagnosisPage : public QWidget
{
    Q_OBJECT

public:
    explicit DiagnosisPage(QWidget *parent = nullptr);
    ~DiagnosisPage();

private slots:
    void onTopBtnsClicked(int idx);

private:
    Ui::DiagnosisPage *ui;
    QButtonGroup *m_topBtnGroup = nullptr;
};

#endif // DIAGNOSISPAGE_H
