#ifndef CUSTOMSEVICE_H
#define CUSTOMSEVICE_H
#include <QWidget>
#include "servicebase.h"

namespace Ui {
class CustomSevice;
}

class CustomSevice : public ServiceBase
{
    Q_OBJECT

public:
    explicit CustomSevice(ModelItem* item,QWidget *parent = nullptr);
    ~CustomSevice();

public slots:
    void on_1checkBoxStateChanged(bool checked);

private slots:
    void on_ckSuppressPosRes0xFF_toggled(bool checked);
    void on_ckEnableNad7f_toggled(bool checked);

private:
    Ui::CustomSevice *ui;

};

#endif // CUSTOMSEVICE_H
