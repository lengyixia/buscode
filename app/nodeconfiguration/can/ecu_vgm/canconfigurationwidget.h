#ifndef CANCONFIGURATIONWIDGET_H
#define CANCONFIGURATIONWIDGET_H

#include <QWidget>
#include "channel.h"
class PeriodicMessage;
class CanMsgModel;
class CanMsgDelegate;
class CanSigModel;
class CanSigDelegate;

namespace Ui {
class CanConfigurationWidget;
}

class CanConfigurationWidget : public QWidget
{
    Q_OBJECT
    friend class SendCanMsgWidget;
public:
    explicit CanConfigurationWidget(const Channel &chn,QList<PeriodicMessage*> &periodicMessages,QWidget *parent = nullptr);
    ~CanConfigurationWidget();

private:
    void initMsgView(const Channel &chn,QList<PeriodicMessage*> &periodicMessages);
    void initSigView(const Channel &chn,QList<PeriodicMessage*> &periodicMessages);
    void addsignalselect(const QString& winName,const QString& signalName);
    void addsignalDataWindow(const QString& winName,const QString& signalName);

private slots:
    void on_msgTableView_doubleClicked(const QModelIndex &index);

    void on_msgTableView_clicked(const QModelIndex &index);

    void on_copyBtn_clicked();

    void on_addBtn_clicked();

    void on_delBtn_clicked();

    void on_enablebtn_clicked();

    void on_disableBtn_clicked();

    void onContextMenuRequested(const QPoint &pos);

signals:
    void signalSelect(const QString& winName,const QString& signalName);

protected:
    Ui::CanConfigurationWidget *ui;
    QList<PeriodicMessage*> &m_periodicMessages;

    CanMsgModel *m_msgmodel = nullptr;
    CanMsgDelegate *m_msgdelegate = nullptr;

    CanSigModel *m_sigmodel = nullptr;
    CanSigDelegate *m_sigdelegate = nullptr;

    Channel m_channel;
};

#endif // CANCONFIGURATIONWIDGET_H
