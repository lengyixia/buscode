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

public:
    explicit CanConfigurationWidget(const Channel &chn,QList<PeriodicMessage*> &periodicMessages,QWidget *parent = nullptr);
    ~CanConfigurationWidget();

private:
    void initMsgView(const Channel &chn,QList<PeriodicMessage*> &periodicMessages);
    void initSigView(const Channel &chn,QList<PeriodicMessage*> &periodicMessages);

private slots:
    void on_msgTableView_doubleClicked(const QModelIndex &index);

    void on_msgTableView_clicked(const QModelIndex &index);

private:
    Ui::CanConfigurationWidget *ui;
    QList<PeriodicMessage*> &m_periodicMessages;

    CanMsgModel *m_msgmodel = nullptr;
    CanMsgDelegate *m_msgdelegate = nullptr;

    CanSigModel *m_sigmodel = nullptr;
    CanSigDelegate *m_sigdelegate = nullptr;
};

#endif // CANCONFIGURATIONWIDGET_H
