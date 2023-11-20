#ifndef TRACEPAGE_H
#define TRACEPAGE_H

#include <QWidget>

#include <QWidget>
#include "wizbus_basic.h"
#include "tracefilterdata.h"
class TraceModel;
class TraceFoldModel;
class TraceProxyModel;
class BusDataFrame;

class FilterTreeWidget;
class BlfLogWritter;

namespace Ui {
class TracePage;
}

class TracePage : public QWidget
{
    Q_OBJECT
public:
    explicit TracePage(QWidget *parent = nullptr);
    ~TracePage();

private:
    void initTraceMVD();
    TraceModel *getCurModel();
    TraceProxyModel *getCurProxyModel();

private slots:
    void onDataFrameReadyRead(const std::vector<std::shared_ptr<BusDataFrame>> &dataframes);
    void onFilterDataChange();
    void onUpdateTimerTimeout();

    void on_clearBtn_clicked();

    void on_foldBtn_clicked();

    void on_filterBtn_clicked();

    void on_logBtn_clicked();

    void on_treeView_collapsed(const QModelIndex &index);

    void on_treeView_expanded(const QModelIndex &index);

private:
    Ui::TracePage *ui;
    bool m_needUpdate = false;
    QTimer *m_updateUiTimer = nullptr;

    TraceFilterData m_filterData;
    TraceModel *m_unfoldModel = nullptr;
    TraceProxyModel *m_unfoldProxyModel = nullptr;
    TraceFoldModel *m_foldModel = nullptr;
    TraceProxyModel *m_foldProxyModel = nullptr;

    FilterTreeWidget *m_filterTreeWidget = nullptr;
    BlfLogWritter *m_blfLogger = nullptr;

    QMap<QString,double> m_lastRecvTimeMap;
};

#endif // TRACEPAGE_H
