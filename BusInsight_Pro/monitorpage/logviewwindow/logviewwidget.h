#ifndef LOGVIEWWIDGET_H
#define LOGVIEWWIDGET_H

#include <QWidget>
#include "tracefilterdata.h"
#include "wizbus_basic.h"
class QLabel;
class QLineEdit;
class QComboBox;
class LogViewThread;
class TraceModel;
class TraceProxyModel;
class FilterTreeWidget;

namespace Ui {
class LogViewWidget;
}

//界面中对应的“日志查看”窗口
//主要功能：解析用户选择的日志文件，并按行显示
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
    void initToolBar();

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

    void onOpenActTriggered();
    void onPrevPageActTriggered();
    void onNextPageActTriggered();
    void onPrevSearchActTriggered();
    void onNextSearchActTriggered();
    void onFilterActTriggered();
    void onPageCmbCurrentIndexChanged(int index);
    void onSearchLineEditReturnPressed();

    void on_treeView_collapsed(const QModelIndex &index);

    void on_treeView_expanded(const QModelIndex &index);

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

    //toolbar控件
    QLineEdit *m_pathLineEdit = nullptr;
    QAction *m_prevPageAct = nullptr;
    QComboBox *m_pageComboBox = nullptr;
    QAction *m_nextPageAct = nullptr;
    QLineEdit *m_searchLineEdit = nullptr;
};

#endif // LOGVIEWWIDGET_H
