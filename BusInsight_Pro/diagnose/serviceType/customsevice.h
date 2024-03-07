#ifndef CUSTOMSEVICE_H
#define CUSTOMSEVICE_H

#include <QWidget>
#include "servicebase.h"

namespace Ui {
class CustomSevice;
}

class CustomSevice : public QWidget,public ServiceBase
{
    Q_OBJECT

public:
    explicit CustomSevice(::ModelItem* info,QWidget *parent = nullptr);
    ~CustomSevice();

private:
    Ui::CustomSevice *ui;
};

#endif // CUSTOMSEVICE_H
