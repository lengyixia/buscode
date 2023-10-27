#ifndef MONITORPAGE_H
#define MONITORPAGE_H

#include <QWidget>
#include "wizbus_basic.h"
#include "monitorfilterdata.h"
class MonitorModel;
class MonitorProxyModel;
class CanReceiveThread;
class FilterTreeWidget;
class BlfLogWritter;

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
    //void initButtonGroup();
    void initMonitorView();

private slots:
    void onCanMsgReadyRead(const std::vector<std::shared_ptr<wizbus::RxDataMessage>> &msgs);
    void onUpdateTimerTimeOut();
    void onFilterDataChange();

    void on_startMonitorBtn_clicked();

    void on_endMonitorBtn_clicked();

    void on_filterBtn_clicked();

    void on_startRecordBtn_clicked();

    void on_stopRecordBtn_clicked();

private:
    Ui::MonitorPage *ui;
    bool m_hasNewData = false;
    QTimer *m_updateUiTimer = nullptr;

    MonitorFilterData m_filterData;
    MonitorModel *m_showModel = nullptr;
    MonitorProxyModel *m_proxyModel = nullptr;
    CanReceiveThread *m_canRecvThread = nullptr;

    FilterTreeWidget *m_filterTreeWidget = nullptr;

    BlfLogWritter *m_blfLogger = nullptr;
};

#endif // MONITORPAGE_H
