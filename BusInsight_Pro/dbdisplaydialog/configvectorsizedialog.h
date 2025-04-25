#ifndef CONFIGVECTORSIZEDIALOG_H
#define CONFIGVECTORSIZEDIALOG_H

#include <QDialog>

namespace Ui {
class ConfigVectorSizeDialog;
}

class ConfigVectorSizeDialog : public QDialog
{
    Q_OBJECT

public:
    explicit ConfigVectorSizeDialog(QWidget *parent = nullptr);
    ~ConfigVectorSizeDialog();
    int getSpinBoxValue();

private:
    Ui::ConfigVectorSizeDialog *ui;
};

#endif // CONFIGVECTORSIZEDIALOG_H
