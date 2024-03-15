#ifndef SERVICE_2E_H
#define SERVICE_2E_H

#include <QWidget>
#include "servicebase.h"
namespace Ui {
class Service_2e;
}

class Service_2e : public ServiceBase
{
    Q_OBJECT

public:
    explicit Service_2e(ModelItem* item,QWidget *parent = nullptr);
    ~Service_2e();

private slots:



    void on_dataId_editingFinished();

    void on_dataRecord_editingFinished();

private:
    Ui::Service_2e *ui;
};

#endif // SERVICE_2E_H
