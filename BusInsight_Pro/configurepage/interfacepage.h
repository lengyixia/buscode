#ifndef INTERFACEPAGE_H
#define INTERFACEPAGE_H

#include <QWidget>
#include <QDialog>
#include "channel.h"

namespace Ui {
class InterfacePage;
}

//该类对应着程序的“通道设置”界面
//主要功能：设置当前项目中各种协议接口需要用到的最大数量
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
