#ifndef FXRCONFIGURATIONWIDGET_H
#define FXRCONFIGURATIONWIDGET_H

#include "channel.h"
#include "FibexKey.h"

#include <QWidget>
class FxrPeriodicMessage;
class FxrMsgModel;
class FxrMsgDelegate;
class FxrSigModel;
class FxrSigDelegate;

namespace Ui {
class FxrConfigurationWidget;
}

class FxrConfigurationWidget : public QWidget
{
    Q_OBJECT
public:
    explicit FxrConfigurationWidget(const Channel &chn,QList<FxrPeriodicMessage*> &fxrPeriodicMsgs,bool fromEcu,QWidget *parent = nullptr);
    ~FxrConfigurationWidget();

    void setActive(bool active);

    //panel特殊使用
    void panelDisbale();
    void panelEnable();
    void hideSomeAction();
    void delesignal(QString,quint32,QString);
    void startAll();
    //panel使用
    void addMessage(const QString , FibexFrameKey);

private slots:
    void onFxrMsgModelDataChanged(const QModelIndex &topLeft,const QModelIndex &bottomRight);
    void onFxrSigModelDataChanged(const QModelIndex &topLeft,const QModelIndex &bottomRight);

    void on_msgTableView_doubleClicked(const QModelIndex &index);

    void on_msgTableView_clicked(const QModelIndex &index);
    void onContextMenuRequested(const QPoint &pos);

    void on_copyBtn_clicked();

    void on_addBtn_clicked();

    void on_delBtn_clicked();

    void on_enablebtn_clicked();

    void on_disableBtn_clicked();

    void on_findBtn_clicked();



    void on_addFromDbBtn_clicked();

private:
    void initMsgView(const Channel &chn,QList<FxrPeriodicMessage*> &fxrPeriodicMsgs);
    void initSigView(const Channel &chn,QList<FxrPeriodicMessage*> &fxrPeriodicMsgs);
    void setMessageFromDb();

    void addsignalselect(const QString& winName,const QString& signalName,const QString &chnname);
    void addsignalDataWindow(const QString& winName,const QString& signalName,const QString &chnname);
private:
    Ui::FxrConfigurationWidget *ui;
    QList<FxrPeriodicMessage*> &m_fxrPeriodicMsgs;

    FxrMsgModel *m_msgModel = nullptr;
    FxrMsgDelegate *m_msgDelegate = nullptr;

    FxrSigModel *m_sigModel = nullptr;
    FxrSigDelegate *m_sigDelegate = nullptr;

    Channel m_channel;
    bool m_fromEcu;         //true:node窗口，false：sendmessage窗口
    bool m_active = true;

    bool m_doubleClickEnabled = true;
};

#endif // FXRCONFIGURATIONWIDGET_H
