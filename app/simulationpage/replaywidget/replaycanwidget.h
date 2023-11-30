#ifndef REPLAYCANWIDGET_H
#define REPLAYCANWIDGET_H

#include <QWidget>
#include <QSet>
#include "replayinfo.h"
class QComboBox;
class QTableWidget;
class QStandardItemModel;
class ReplaySendThread;
class BusDataFrame;

namespace Ui {
class ReplayCanWidget;
}

class ReplayCanWidget : public QWidget
{
    Q_OBJECT

public:
    explicit ReplayCanWidget(QWidget *parent = nullptr);
    ~ReplayCanWidget();

private:
    void initMappingTableWidget();
    void initFilterTableView();
    void setBtnsEnable(bool startEn,bool pauseEn,bool stopEn);
    void fillReplayInfo();

    //filter
    void alreadyExistsMessageBox(const QString & name);
    bool msgHasAddedAlready(quint32 id);
    void addMsgToFilterTableModel(const QString &name, const QString &id);

private slots:
    void onReplayOver(bool isPause);
    void onLogDataReadyRead(const std::vector<std::shared_ptr<BusDataFrame>> &dataframes);
    void setAllComboBox(int cannum);

    void on_pbLoadReplayFile_clicked();

    void on_startBtn_clicked();

    void on_pauseBtn_clicked();

    void on_stopBtn_clicked();

    void on_sliderMultiple_valueChanged(int value);

    void on_pbSelectNodeFromDBC_clicked();

    void on_pbDeleteSingleMsgInFilterList_clicked();

    void on_pbClearFilterList_clicked();

    void on_pbAddSingleFilterMsg_clicked();

private:
    Ui::ReplayCanWidget *ui;
    QList<QComboBox*> m_comboBoxList;
    ReplaySendThread *m_sendThread = nullptr;
    bool m_isOnline = false;    //记录开始回放时（在线/离线播放）的选项

    ReplayInfo m_replayInfo;
    QStandardItemModel* m_filterModel = nullptr;
};

#endif // REPLAYCANWIDGET_H
