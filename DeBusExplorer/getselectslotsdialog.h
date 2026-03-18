#ifndef GETSELECTSLOTSDIALOG_H
#define GETSELECTSLOTSDIALOG_H

#include <QDialog>

namespace Ui {
class GetSelectSlotsDialog;
}

class GetSelectSlotsDialog : public QDialog
{
    Q_OBJECT

public:
    explicit GetSelectSlotsDialog(QWidget *parent = nullptr);
    void setSlotsNum(int num);
    ~GetSelectSlotsDialog();

private:
    Ui::GetSelectSlotsDialog *ui;
};

#endif // GETSELECTSLOTSDIALOG_H
