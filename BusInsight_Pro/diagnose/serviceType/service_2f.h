#ifndef SERVICE_2F_H
#define SERVICE_2F_H

#include <QWidget>
#include "servicebase.h"
namespace Ui {
class Service_2f;
}

class Service_2f :public ServiceBase
{
    Q_OBJECT

public:
    explicit Service_2f(ModelItem* item,QWidget *parent = nullptr);
    ~Service_2f();

private slots:


    void on_leDataIdentifier0x2F_editingFinished();

private:
    Ui::Service_2f *ui;
};

#endif // SERVICE_2F_H
