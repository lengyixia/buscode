#ifndef TRACEPAGE_H
#define TRACEPAGE_H
#include "wizbus_basic.h"
#include "tracefilterdata.h"
#include "diagnosewindow.h"
#include"xmodule.h"
#include<QWidget>
#include<QMenu>
#include<QToolButton>
class TraceModel;
class TraceFoldModel;
class TraceProxyModel;
struct BusDataFrame;

class FilterTreeWidget;
class BlfLogWritter;
class AscLogWritter;
class QLineEdit;

namespace Ui {
class TracePage;
}
using namespace WizbusPorject;
//对应程序中的“消息监控窗口”
//主要功能：显示从sdk中收到的数据

class TracePage : public QWidget
{
    Q_OBJECT
public:
    explicit TracePage(QWidget *parent = nullptr);
    ~TracePage();

    void setpythonFilter(const QString &data);
    void removePythonFilter(const QString &data);
    void saveConfig(PAttriArray attri);
    void setConfig(const PAttriArray attri);

private:
    void initToolBar();
    void initTraceMVD();
    TraceModel *getCurModel();
    TraceProxyModel *getCurProxyModel();
    void stopRecording();
    void addsignalselect(const QString& winName,const QString& signalName,const QString& chnname);
    void addsignalDataWindow(const QString& winName,const QString& signalName,const QString& chnname);
    void searchText(bool findNext);

private slots:
    void onProStatusChange(bool isRunning);
    void onDataFrameReadyRead(const PDataFrames &dataframes);
    void onDoipDataFrameReadyRead(PDgDoIpData dataframes);
    void onSomeipDataFrameReadyRead(const std::shared_ptr<SomeIpRawData> ethRawData);
    void onFilterDataChange();
    void onUpdateTimerTimeout();
    void onFoldActTriggered(bool checked);
    void onClearActTriggered();
    void onSearchLineEditReturnPressed();
    void onPrevActTriggered();
    void onNextActTriggered();
    void onSettingActTriggered();
    void onLogActTriggered();
    void onFilterActTriggered();
    void on_treeView_collapsed(const QModelIndex &index);
    void on_treeView_expanded(const QModelIndex &index);
    void on_treeView_customContextMenuRequested(const QPoint &pos);
    bool eventFilter(QObject *watched, QEvent *event)override;

signals:
    void continueAppendData(bool);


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
    AscLogWritter *m_ascLogger = nullptr;
    QLabel *m_statusLabel=nullptr;


    //QMap<QString,double> m_lastRecvTimeMap;

    //toolbar
    QAction *m_foldAct = nullptr;
    QAction *m_pauseAct = nullptr;
    QLineEdit *m_searchLineEdit = nullptr;
    QAction *m_logAct = nullptr;

    //限制性数据
    int m_maxLogFileNumber = 2; //日志个数（存满一个文件就往下一个文件存）
    int m_maxLogFileSize = 100; //每个日志文件的大小（单位：M）
    int m_maxShowRow = 1000;    //窗口最多显示的行数
    QMenu *m_showColumnMenu{nullptr};
    QToolButton *m_timeBtn{nullptr};
    QMenu *m_timeMenu{nullptr};
};

#endif // TRACEPAGE_H
