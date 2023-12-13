#ifndef BUSLOADPAGE_H
#define BUSLOADPAGE_H

#include <QWidget>
#include <QMap>
#include "statisticsdata.h"
#include "wizbus_message.h"
class TimeCurve;
class BusLoadRow;
class QCheckBox;
class QTableWidgetItem;
class BusDataFrame;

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
    void updateBusLoad(const QString &rname,int time,double value);
    void updateDiscardFrame(const QString &rname,int discardNum);

private:
    void addRowControl(int row);
    QCheckBox *createChannelCheckBox(const QString &text);
    QTableWidgetItem *createTextItem(const QString &text);
    void startStatistics(const QString &vname);
    void stopStatistics(const QString &vname);

    QPair<QString,int> parseVirtualName(const QString &vname);
    void resetCurveNum(int num);
    void updateRowData(int row);

    bool setBusLoadCallback(const QString &rname);
    bool setDiscardFrameCallback(const QString &rname);
    void unsetBusLoadCallback(const QString &rname);
    void unsetDiscardFrameCallback(const QString &rname);

    void busLoadCbHelp(float rate,wizbus::TIMESTAMP time,char *portname);
    void discardFrameCbHelp(quint8 rxnum,quint8 txnum,quint32 lostNum,wizbus::TIMESTAMP time,char* portname);

private slots:
    void onCheckBoxToggled(bool checked);
    void onCanNumChange(int num);

    void onUpdateTimerTimeout();

    void onUpdateBusLoad(const QString &rname,int time,double value);
    void onUpdateDiscardFrame(const QString &rname,int discardNum);

    void onDataFrameReadyRead(const std::vector<std::shared_ptr<BusDataFrame>> &dataframes);
    void onRealChnNumChange();

private:
    Ui::BusLoadPage *ui;
    QMap<QString,QCheckBox*> m_startBoxMap;
    QVector<CanStatisticsData> m_canDataVec;
    QVector<TimeCurve*> m_busLoadCurveVec;
};

#endif // BUSLOADPAGE_H
