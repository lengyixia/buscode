#ifndef FILLSTARTADDRESSDIALOG_H
#define FILLSTARTADDRESSDIALOG_H

#include <QDialog>

namespace Ui {
class FillStartAddressDialog;
}

class FillStartAddressDialog : public QDialog
{
    Q_OBJECT

public:
    explicit FillStartAddressDialog(QWidget *parent = nullptr);
    bool getStartAddress(uint32_t &startAddress);
    ~FillStartAddressDialog();

private:
    Ui::FillStartAddressDialog *ui;
};

#endif // FILLSTARTADDRESSDIALOG_H
