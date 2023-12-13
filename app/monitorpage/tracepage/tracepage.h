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
    void stopRecording();

    void addsignalselect(const QString& winName,const QString& signalName,const QString& chnname);
    void addsignalDataWindow(const QString& winName,const QString& signalName,const QString& chnname);

    void searchText(bool findNext);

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

    void on_settingBtn_clicked();

    void on_treeView_customContextMenuRequested(const QPoint &pos);

    void on_prevBtn_clicked();

    void on_nextBtn_clicked();

    void on_searchLineEdit_returnPressed();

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

    //限制性数据
    int m_maxLogFileNumber = 1; //日志个数（存满一个文件就往下一个文件存）
    int m_maxLogFileSize = 100; //每个日志文件的大小（单位：M）
    int m_maxShowRow = 1000;    //窗口最多显示的行数
};

#endif // TRACEPAGE_H
