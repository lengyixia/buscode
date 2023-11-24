#ifndef SENDCANMSGWIDGET_H
#define SENDCANMSGWIDGET_H

#include "sendmsgwidget.h"
class PeriodicMessage;
class CanMsgModel;
class CanMsgDelegate;
class CanSigModel;
class CanSigDelegate;

class SendCanMsgWidget : public SendMsgWidget
{
public:
    SendCanMsgWidget(QWidget *parent = nullptr);

    QList<QString> getMessageData();
    void addNewPeriodicMessage(const QList<QString> &list);

private:
    void initMsgView(const Channel &chn,QList<PeriodicMessage*> &periodicMessages);
    void initSigView(const Channel &chn,QList<PeriodicMessage*> &periodicMessages);
    void initBtnSignals();

private slots:
    void onAddBtnClicked();
    void onDelBtnClicked();
    void onEnableBtnClicked();
    void onDisableBtnClicked();

    void onMsgTableViewDoubleClicked(const QModelIndex &index);

    void onMsgTableViewClicked(const QModelIndex &index);

private:
    QList<PeriodicMessage*> m_periodicMessages;

    CanMsgModel *m_msgmodel = nullptr;
    CanMsgDelegate *m_msgdelegate = nullptr;
    CanSigModel *m_sigmodel = nullptr;
    CanSigDelegate *m_sigdelegate = nullptr;
};

#endif // SENDCANMSGWIDGET_H
