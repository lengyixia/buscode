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
    static const int m_canMaxNum = 64;
    static const int m_linMaxNum = 0;
    static const int m_fxrMaxNum = 0;
    static const int m_ethMaxNum = 0;

    explicit InterfacePage(QWidget *parent = nullptr);
    ~InterfacePage();

protected:
    void showEvent(QShowEvent *) override;

private slots:
    void on_buttonBox_accepted();

    void on_buttonBox_rejected();

private:
    void initBusNumGroupBox();

    Ui::InterfacePage *ui;
};

#endif // INTERFACEPAGE_H
