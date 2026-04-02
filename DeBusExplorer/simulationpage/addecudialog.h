#ifndef ADDECUDIALOG_H
#define ADDECUDIALOG_H

#include <QDialog>
#include "channel.h"

namespace Ui {
class AddECUDialog;
}

class AddECUDialog : public QDialog
{
    Q_OBJECT

public:
    explicit AddECUDialog(ChannelType chnType, QWidget *parent = nullptr);
    QString getChannelName();
    ~AddECUDialog();

private:
    Ui::AddECUDialog *ui;
};

#endif // ADDECUDIALOG_H
