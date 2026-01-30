#ifndef ACTIVEMESSAGECONFIGDIALOG_H
#define ACTIVEMESSAGECONFIGDIALOG_H

#include <QDialog>
#include <QList>

class ActivePeriodicMessage;
class ActiveMessageModel;

namespace Ui {
class ActiveMessageConfigDialog;
}

class ActiveMessageConfigDialog : public QDialog
{
    Q_OBJECT

public:
    explicit ActiveMessageConfigDialog(QList<ActivePeriodicMessage*> & activePeriodMessageList, QWidget *parent = nullptr);
    ~ActiveMessageConfigDialog();

private:
    Ui::ActiveMessageConfigDialog *ui;
    QList<ActivePeriodicMessage*> &m_activePeriodicMessageList;
    ActiveMessageModel *m_model = nullptr;
};

#endif // ACTIVEMESSAGECONFIGDIALOG_H
