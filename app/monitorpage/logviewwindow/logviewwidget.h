#ifndef LOGVIEWWIDGET_H
#define LOGVIEWWIDGET_H

#include <QWidget>
#include "tracefilterdata.h"
#include "wizbus_basic.h"
class LogViewThread;
class QLabel;
class TraceModel;
class TraceProxyModel;
class FilterTreeWidget;

namespace Ui {
class LogViewWidget;
}

class LogViewWidget : public QWidget
{
    Q_OBJECT

public:
    explicit LogViewWidget(QWidget *parent = nullptr);
    ~LogViewWidget();

protected:
    void resizeEvent(QResizeEvent *event) override;

private:
    void initLoadControl();
    void initDataView();

    void startLoadAnimation();
    void stopLoadAnimation();

    void setPageControl();
    void setCurPageIdx(int idx);
    void searchText(bool findNext);

private slots:
    void onGetLogPage(int page);
    void onStopParse(const std::vector<std::shared_ptr<BusDataFrame>> &dataframes,bool ok,const QString &reason);
    void onUpdateLabel();
    void onFilterDataChange();

    void on_openBtn_clicked();

    void on_filterBtn_clicked();

    void on_preBtn_clicked();

    void on_postBtn_clicked();

    void on_pageComboBox_currentIndexChanged(int index);

    void on_treeView_collapsed(const QModelIndex &index);

    void on_treeView_expanded(const QModelIndex &index);

    void on_prevBtn_clicked();

    void on_nextBtn_clicked();

    void on_searchLineEdit_returnPressed();

private:
    Ui::LogViewWidget *ui;
    QLabel *m_loadLabel = nullptr;
    QTimer *m_loadTimer = nullptr;
    int m_pointCount = 0;
    LogViewThread *m_logViewThread = nullptr;

    TraceFilterData m_filterData;
    TraceModel *m_logViewModel = nullptr;
    TraceProxyModel *m_proxyModel = nullptr;
    FilterTreeWidget *m_filterTreeWidget = nullptr;

    int m_LogPageIdx = 0;
    int m_allLogPage = 0;
};

#endif // LOGVIEWWIDGET_H
