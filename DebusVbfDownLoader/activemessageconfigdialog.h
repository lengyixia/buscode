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
    explicit ActiveMessageConfigDialog(const QList<ActivePeriodicMessage> &activePeriodicMessageList, QWidget *parent = nullptr);
    ~ActiveMessageConfigDialog();
    void getActivePeriodicMessageList(QList<ActivePeriodicMessage> &activePeriodicMessageList);

private slots:
    void handleCellDoubleClicked(int row, int column);

    void on_groupBox_toggled(bool arg1);

private:
    Ui::ActiveMessageConfigDialog *ui;
    ActiveMessageModel *m_model = nullptr;


    void initActiveMessageConfigDialog(const QList<ActivePeriodicMessage> &activePeriodicMessageList);
};

#endif // ACTIVEMESSAGECONFIGDIALOG_H
