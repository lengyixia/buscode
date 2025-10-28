#ifndef LINCONFIGURATIONWIDGET_H
#define LINCONFIGURATIONWIDGET_H

#include <QWidget>
#include <QDebug>
#include <QMessageBox>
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
    explicit LinConfigurationWidget(const Channel &chn,QList<LinPeriodicMessage*> &linPeriodicMsgs,
                                    bool isMaster,bool isCustom,QWidget *parent = nullptr);
    ~LinConfigurationWidget();
    void startAll();
    void setActive(bool active);
    QString addPeriodicMessageByScript(const QString channelName,const QString &messageName);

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
    void onContextMenuRequested(const QPoint &pos);
    void on_findBtn_clicked();

    void on_addFromDbBtn_clicked();

private:
    void initMsgView(const Channel &chn,QList<LinPeriodicMessage*> &linPeriodicMsgs);
    void initSigView(const Channel &chn,QList<LinPeriodicMessage*> &linPeriodicMsgs);
    void addsignalselect(const QString& winName,const QString& signalName,const QString &chnname);
    void addsignalDataWindow(const QString& winName,const QString& signalName,const QString &chnname);
    void setMessageFromDb();

private:
    Ui::LinConfigurationWidget *ui;
    QList<LinPeriodicMessage*> &m_linPeriodicMsgs;
    LinMsgModel *m_msgModel = nullptr;
    LinMsgDelegate *m_msgDelegate = nullptr;
    LinSigModel *m_sigModel = nullptr;
    LinSigDelegate *m_sigDelegate = nullptr;
    Channel m_channel;
    bool m_isMaster;
    bool m_isCustom;
    bool m_active;
};

#endif // LINCONFIGURATIONWIDGET_H
