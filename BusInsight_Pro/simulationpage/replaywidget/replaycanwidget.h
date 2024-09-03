#ifndef REPLAYCANWIDGET_H
#define REPLAYCANWIDGET_H

#include <QWidget>
#include <QSet>
#include <QValidator>
#include "replayinfo.h"
#include "replaythread.h"
#include <QLineEdit>
class QComboBox;
class QTableWidget;
class QStandardItemModel;
class ReplaySendThread;
class BusDataFrame;

typedef QPair<QLineEdit*,QComboBox*> ChnFilterPair;

namespace Ui {
class ReplayCanWidget;
}


class PrefixIntValidator : public QValidator
{
    Q_OBJECT

public:
    PrefixIntValidator(const QString &prefix, QObject *parent = nullptr)
        : QValidator(parent), m_prefix(prefix) {}

    State validate(QString &input, int &pos) const override
    {
        if (input.startsWith(m_prefix)) {
            QString numberPart = input.mid(m_prefix.length());
            bool ok;
            int value = numberPart.toInt(&ok);
            if (ok && value >= 0) {
                return Acceptable;
            } else {
                return Intermediate;
            }
        } else {
            return Invalid;
        }
    }

    void fixup(QString &input) const override
    {
        if (!input.startsWith(m_prefix)) {
            input = m_prefix + input;
        }
    }

private:
    QString m_prefix;
};

//对应程序中“日志回放”窗口
//主要功能：解析用户选择的日志，并根据用户的设置来回放日志中的数据
class ReplayCanWidget : public QWidget
{
    Q_OBJECT
public:
    explicit ReplayCanWidget(QWidget *parent = nullptr);
    ~ReplayCanWidget();
    void init();

private:
    void initTableWidget(QTableWidget *w, int row, const QString &prefix, QList<ChnFilterPair> &edList);
    void addTableWidgetItem(QTableWidget *w,const QString &prefix,QList<ChnFilterPair> &edList,int num,const QString &cobPre);
    void initCanTableWidget();
    void initLinTableWidget();
    void initFxrTableWidget();
    void initFilterTableView();
    void setBtnsEnable(bool startEn,bool pauseEn,bool stopEn);
    void fillReplayInfo();
    void resetMappingCb(QList<ChnFilterPair> &cbList, int num, const QString &prefix);
    void checkAndWarn(QLineEdit *lineEdit, QList<ChnFilterPair> *edList, const QString &prefix, const QString &cobPre);//输入值重复情况判断处理
    //filter
    bool msgHasAddedAlready(quint32 id);
    void addMsgToFilterTableModel(const QString &name, const QString &id);

private slots:
    void onReplayOver(bool isPause);
    void onLogDataReadyRead(const std::vector<std::shared_ptr<BusDataFrame>> &dataframes);
    void onCanNumChange(int canNum);
    void onLinNumChange(int linNum);
    void onFxrNumChange(int fxrNum);

    void on_pbLoadReplayFile_clicked();

    void on_startBtn_clicked();

    void on_pauseBtn_clicked();

    void on_stopBtn_clicked();

    void on_sliderMultiple_valueChanged(int value);

    void on_pbSelectNodeFromDBC_clicked();

    void on_pbDeleteSingleMsgInFilterList_clicked();

    void on_pbClearFilterList_clicked();

    void on_addSingleFilterButton_clicked();

    void on_canAddTarget_clicked();

    void on_linAddTarget_clicked();

    void on_flexAddTarget_clicked();


    void on_canDeleteTarget_clicked();

    void on_flaDeleTartget_clicked();

    void on_linDeleteTarget_clicked();

private:
    Ui::ReplayCanWidget *ui;
    bool m_isInit = false;
    /// @date: 2024.09.03 change by mahg
    /// @brief:修改通道过滤算法和页面
//    QList<QComboBox*> m_canCbList;
//    QList<QComboBox*> m_linCbList;
//    QList<QComboBox*> m_fxrCbList;
//    QList<QLineEdit*> m_canEdList;
//    QList<QLineEdit*> m_linEdList;
//    QList<QLineEdit*> m_fxrEdList;
//    QStringList m_vnameList;
    //改为
    QList<ChnFilterPair> CanChnFilter;
    QList<ChnFilterPair> LinChnFilter;
    QList<ChnFilterPair> FrChnFilter;
    //--------------------------

    ReplaySendThread *m_sendThread = nullptr;
    bool m_isOnline = false;    //记录开始回放时（在线/离线播放）的选项
    ReplayInfo m_replayInfo;
    QStandardItemModel* m_filterModel = nullptr;
};

#endif // REPLAYCANWIDGET_H
