#ifndef INTERFACEPAGE_H
#define INTERFACEPAGE_H

#include <QWidget>

namespace Ui {
class InterfacePage;
}

class InterfacePage : public QWidget
{
    Q_OBJECT
public:
    static const int m_canMaxNum = 12;
    static const int m_linMaxNum = 12;
    static const int m_fxrMaxNum = 0;
    static const int m_ethMaxNum = 0;

    explicit InterfacePage(QWidget *parent = nullptr);
    ~InterfacePage();

private slots:
    void onCanCmbIdxChange(int idx);
    void onLinCmbIdxChange(int idx);

private:
    void initBusNumGroupBox();


    Ui::InterfacePage *ui;
};

#endif // INTERFACEPAGE_H
