#ifndef LINCONFIGURATIONWIDGET_H
#define LINCONFIGURATIONWIDGET_H

#include <QWidget>
#include <QDebug>
#include "channel.h"
class LinPeriodicMessage;
class LinMsgModel;
class LinMsgDelegate;
class LinSigModel;
class LinSigDelegate;

namespace Ui {
class LinConfigurationWidget;
}

class LinConfigurationWidget : public QWidget
{
    Q_OBJECT
public:
    explicit LinConfigurationWidget(const Channel &chn,QList<LinPeriodicMessage*> &linPeriodicMsgs,bool canSetChn,QWidget *parent = nullptr);
    ~LinConfigurationWidget();

    void setActive(bool active);
private slots:
    void onLinMsgModelDataChanged(const QModelIndex &topLeft,const QModelIndex &bottomRight);
    void onLinSigModelDataChanged(const QModelIndex &topLeft,const QModelIndex &bottomRight);
    void onUpdateMsgModel(LinPeriodicMessage *msg,bool updateSig);

    void on_msgTableView_doubleClicked(const QModelIndex &index);

    void on_copyBtn_clicked();

    void on_addBtn_clicked();

    void on_delBtn_clicked();

    void on_enablebtn_clicked();

    void on_disableBtn_clicked();

    void on_msgTableView_clicked(const QModelIndex &index);

private:
    void initMsgView(const Channel &chn,QList<LinPeriodicMessage*> &linPeriodicMsgs);
    void initSigView(const Channel &chn,QList<LinPeriodicMessage*> &linPeriodicMsgs);

private:
    Ui::LinConfigurationWidget *ui;
    QList<LinPeriodicMessage*> &m_linPeriodicMsgs;

    LinMsgModel *m_msgModel = nullptr;
    LinMsgDelegate *m_msgDelegate = nullptr;

    LinSigModel *m_sigModel = nullptr;
    LinSigDelegate *m_sigDelegate = nullptr;

    Channel m_channel;
    bool m_canSetChannel;
};

#endif // LINCONFIGURATIONWIDGET_H
