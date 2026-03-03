#ifndef SIGNALLAYOUTSETTINGS_H
#define SIGNALLAYOUTSETTINGS_H

#include <QDialog>

namespace Ui {
class SignalLayoutSettings;
}

class SignalLayoutSettings : public QDialog
{
    Q_OBJECT

public:
    explicit SignalLayoutSettings(QWidget *parent = nullptr);
    ~SignalLayoutSettings();

private:
    Ui::SignalLayoutSettings *ui;
    void initUI();
};

#endif // SIGNALLAYOUTSETTINGS_H
