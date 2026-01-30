#ifndef ACTIVEMESSAGECONFIGDIALOG_H
#define ACTIVEMESSAGECONFIGDIALOG_H

#include <QDialog>

namespace Ui {
class ActiveMessageConfigDialog;
}

class ActiveMessageConfigDialog : public QDialog
{
    Q_OBJECT

public:
    explicit ActiveMessageConfigDialog(QWidget *parent = nullptr);
    ~ActiveMessageConfigDialog();

private:
    Ui::ActiveMessageConfigDialog *ui;
};

#endif // ACTIVEMESSAGECONFIGDIALOG_H
