#ifndef CANCONFIGURATIONWIDGET_H
#define CANCONFIGURATIONWIDGET_H

#include <QWidget>
#include "channel.h"
class CanPeriodicMessage;
class CanMsgModel;
class CanMsgDelegate;
class CanSigModel;
class CanSigDelegate;

namespace Ui {
class CanConfigurationWidget;
}

//管理和修改can消息数据的窗口，在ECUnode，PANEL界面，MessageSender 都会创建实例。
//主要功能：CANECU节点双击，或创建SendCanMsg窗口时会出现该widget,可以修改can周期性消息
class CanConfigurationWidget : public QWidget
{
    Q_OBJECT
    friend class SendCanMsgWidget;
public:
    explicit CanConfigurationWidget(const Channel &chn,QList<CanPeriodicMessage*> &periodicMessages,bool canSetChn,QWidget *parent = nullptr);
    ~CanConfigurationWidget();

    void setActive(bool active);
    void addMessage(const QString , quint32);
    void delesignal(quint32);
    void delesignal(QString,quint32);
    void panelDisbale();
    void penelEnable();
    void startAll();

    //panel特殊使用
    void hideSomeAction();
    QString addPeriodicMessageByScript(const QString channelName,const QString &messageName);

private:
    void initMsgView(const Channel &chn,QList<CanPeriodicMessage*> &periodicMessages);
    void initSigView(const Channel &chn,QList<CanPeriodicMessage*> &periodicMessages);
    void addsignalselect(const QString& winName,const QString& signalName,const QString &chnname);
    void setMessageFromDb();
    void addsignalDataWindow(const QString& winName,const QString& signalName,const QString &chnname);

private slots:
    void onCanMsgModelDataChanged(const QModelIndex &topLeft,const QModelIndex &bottomRight);
    void onCanSigModelDataChanged(const QModelIndex &topLeft,const QModelIndex &bottomRight);
    void onUpdateMsgModel(CanPeriodicMessage *msg,bool updateSig);

    void on_msgTableView_doubleClicked(const QModelIndex &index);

    void on_msgTableView_clicked(const QModelIndex &index);

    void on_copyBtn_clicked();

    void on_addBtn_clicked();

    void on_delBtn_clicked();

    void on_enablebtn_clicked();

    void on_disableBtn_clicked();

    void onContextMenuRequested(const QPoint &pos);

    void on_findBtn_clicked();

    void on_addFromDbBtn_clicked();

signals:
    void signalSelect(const QString& winName,const QString& signalName);

protected:
    Ui::CanConfigurationWidget *ui;
    QList<CanPeriodicMessage*> &m_periodicMessages;

    CanMsgModel *m_msgmodel = nullptr;
    CanMsgDelegate *m_msgdelegate = nullptr;

    CanSigModel *m_sigmodel = nullptr;
    CanSigDelegate *m_sigdelegate = nullptr;

    Channel m_channel;
    bool m_canSetChannel;
    bool m_active = true;

    bool isEnable=false;

    bool m_doubleClickEnabled = true;
};

#endif // CANCONFIGURATIONWIDGET_H
