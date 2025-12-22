#ifndef MONITORPAGE_H
#define MONITORPAGE_H

#include <QWidget>
class QButtonGroup;

namespace Ui {
class MonitorPage;
}

class MonitorPage : public QWidget
{
    Q_OBJECT

public:
    explicit MonitorPage(QWidget *parent = nullptr);
    ~MonitorPage();

private slots:
    void onTopBtnsClicked(int idx);

private:
    Ui::MonitorPage *ui;
    QButtonGroup *m_topBtnGroup = nullptr;
};

#endif // MONITORPAGE_H
