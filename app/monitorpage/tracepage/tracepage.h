#ifndef TRACEPAGE_H
#define TRACEPAGE_H

#include <QWidget>

#include <QWidget>
#include "wizbus_basic.h"
#include "tracefilterdata.h"
class TraceModel;
class TraceProxyModel;
class CanReceiveThread;
class FilterTreeWidget;
class BlfLogWritter;

namespace Ui {
class TracePage;
}

class TracePage : public QWidget
{
    Q_OBJECT
    enum class TraceStat {Running,Stop,Pause};
public:
    explicit TracePage(QWidget *parent = nullptr);
    ~TracePage();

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

    void on_stopMonitorBtn_clicked();

    void on_clearDataBtn_clicked();

private:
    TraceStat m_stat = TraceStat::Stop;
    Ui::TracePage *ui;
    bool m_hasNewData = false;
    QTimer *m_updateUiTimer = nullptr;

    TraceFilterData m_filterData;
    TraceModel *m_showModel = nullptr;
    TraceProxyModel *m_proxyModel = nullptr;
    CanReceiveThread *m_canRecvThread = nullptr;

    FilterTreeWidget *m_filterTreeWidget = nullptr;

    BlfLogWritter *m_blfLogger = nullptr;
};

#endif // TRACEPAGE_H
