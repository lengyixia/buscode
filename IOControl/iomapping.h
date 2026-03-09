#ifndef IOMAPPING_H
#define IOMAPPING_H

#include <QDialog>
class ConfigSignal;

namespace Ui {
class IOMapping;
}

class IOMapping : public QDialog
{
    Q_OBJECT

public:
    explicit IOMapping(ConfigSignal *signal, QWidget *parent = nullptr);
    ~IOMapping();
    void getIOMappingInfo();

private:
    Ui::IOMapping *ui;
    ConfigSignal *p_signal = nullptr;
    void initUI();
};

#endif // IOMAPPING_H
