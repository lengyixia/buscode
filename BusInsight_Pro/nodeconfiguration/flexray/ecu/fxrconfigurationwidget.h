#ifndef FXRCONFIGURATIONWIDGET_H
#define FXRCONFIGURATIONWIDGET_H

#include "channel.h"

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

private slots:
    void onFxrMsgModelDataChanged(const QModelIndex &topLeft,const QModelIndex &bottomRight);
    void onFxrSigModelDataChanged(const QModelIndex &topLeft,const QModelIndex &bottomRight);

    void on_msgTableView_doubleClicked(const QModelIndex &index);

    void on_msgTableView_clicked(const QModelIndex &index);
    void onContextMenuRequested(const QPoint &pos);

private:
    void initMsgView(const Channel &chn,QList<FxrPeriodicMessage*> &fxrPeriodicMsgs);
    void initSigView(const Channel &chn,QList<FxrPeriodicMessage*> &fxrPeriodicMsgs);
    void setMessageFromDb();

    void addsignalselect(const QString& winName,const QString& signalName);
    void addsignalDataWindow(const QString& winName,const QString& signalName);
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
};

#endif // FXRCONFIGURATIONWIDGET_H
