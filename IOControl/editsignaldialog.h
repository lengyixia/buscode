#ifndef EDITSIGNALDIALOG_H
#define EDITSIGNALDIALOG_H

#include <QDialog>
class ConfigSignal;

namespace Ui {
class EditSignalDialog;
}

class EditSignalDialog : public QDialog
{
    Q_OBJECT

public:
    explicit EditSignalDialog(ConfigSignal *signal, QWidget *parent = nullptr);
    ~EditSignalDialog();
    void getSignalInfo();

private:
    Ui::EditSignalDialog *ui;
    ConfigSignal *p_signal = nullptr;
    void initUI();
};

#endif // EDITSIGNALDIALOG_H
