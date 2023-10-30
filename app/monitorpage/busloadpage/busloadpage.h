#ifndef BUSLOADPAGE_H
#define BUSLOADPAGE_H

#include <QWidget>
#include <QMap>
class BusLoadRow;

namespace Ui {
class BusLoadPage;
}

class BusLoadPage : public QWidget
{
    Q_OBJECT

public:
    explicit BusLoadPage(QWidget *parent = nullptr);
    ~BusLoadPage();

signals:
    void updateBusLoad(const QString &rname,double value);

private:
    void busLoadCbHelp(float rate,double time,char *portname);

private slots:
    void onCanNumChange(int num);

    void onUpdateTimerTimeout();

    void onBindNewChannel(const QString &rname,const QString &vname);
    void onUpdateBusLoad(const QString &rname,double value);

private:
    Ui::BusLoadPage *ui;
    QMap<QString,QPair<BusLoadRow*,double>> m_busLoadRowMap;
};

#endif // BUSLOADPAGE_H
