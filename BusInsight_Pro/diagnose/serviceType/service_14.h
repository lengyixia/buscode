#ifndef SERVICE_14_H
#define SERVICE_14_H

#include <QWidget>
#include "servicebase.h"

namespace Ui {
class Service_14;
}

class Service_14 : public ServiceBase
{
    Q_OBJECT

public:
    explicit Service_14(ModelItem* item,QWidget *parent = nullptr);
    ~Service_14();

private slots:

    void on_rbCustomDTCGroup0x14_clicked();

    void on_rbPreDefinedClear0x14_clicked();

    void on_cmbPreDefinedClearType0x14_currentIndexChanged(int index);

    void on_leCustomDTCGroup0x14_editingFinished();

//    void on_launch_clicked();

private:
    Ui::Service_14 *ui;
};

#endif // SERVICE_14_H
