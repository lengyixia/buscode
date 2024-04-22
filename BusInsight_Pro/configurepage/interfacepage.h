#ifndef INTERFACEPAGE_H
#define INTERFACEPAGE_H

#include <QWidget>
#include <QDialog>
#include "channel.h"

namespace Ui {
class InterfacePage;
}

class InterfacePage : public QDialog
{
    Q_OBJECT
public:
    explicit InterfacePage(QWidget *parent = nullptr);
    ~InterfacePage();

protected:
    void showEvent(QShowEvent *) override;

private slots:
    void on_ok_clicked();
    void on_cancel_clicked();

private:
    void initBusNumGroupBox();

    Ui::InterfacePage *ui;
};

#endif // INTERFACEPAGE_H
