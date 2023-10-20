#ifndef MONITORPAGE_H
#define MONITORPAGE_H

#include <QWidget>
#include "wizbus_basic.h"
#include "monitorfilterdata.h"
class MonitorModel;
class MonitorProxyModel;
class CanReceiveThread;
class FilterTreeWidget;

namespace Ui {
class MonitorPage;
}

class MonitorPage : public QWidget
{
    Q_OBJECT

public:
    explicit MonitorPage(QWidget *parent = nullptr);
    ~MonitorPage();

private:
    void initMonitorView();

private slots:
    void onCanMsgReadyRead(const std::vector<std::shared_ptr<wizbus::RxDataMessage>> &msgs);
    void onUpdateTimerTimeOut();

    void on_startMonitorBtn_clicked();

    void on_endMonitorBtn_clicked();

    void on_filterBtn_clicked();

private:
    Ui::MonitorPage *ui;
    QTimer *m_updateUiTimer = nullptr;

    MonitorFilterData m_filterData;
    MonitorModel *m_showModel = nullptr;
    MonitorProxyModel *m_proxyModel = nullptr;
    CanReceiveThread *m_canRecvThread = nullptr;

    FilterTreeWidget *m_filterTreeWidget = nullptr;
};

#endif // MONITORPAGE_H
