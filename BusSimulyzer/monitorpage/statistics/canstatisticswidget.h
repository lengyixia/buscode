#ifndef CANSTATISTICSWIDGET_H
#define CANSTATISTICSWIDGET_H

#include <QWidget>
#include <QMap>
#include "wizbus_message.h"
#include "projectobject.h"
#include "periodicmsgreceiver.h"

class QCheckBox;
class QTableWidgetItem;
class TimeCurve;
class BusDataFrame;

namespace Ui {
class CanStatisticsWidget;
}

struct CanStatisticsData
{
    static std::atomic<quint64> allSendCounts[MAX_CHN_NUM];
    double busLoad = 0.0;           //负载率
    quint64 allSendCount = 0;       //所有发送的帧
    quint64 allRecvCount = 0;       //所有接收的帧
    quint64 stdFrameCount = 0;      //标准帧
    quint64 fdFrmaeCount = 0;       //fd帧
    quint64 standardFrameCount = 0; //标准帧
    quint64 extendedFrameCount = 0; //扩展帧
    quint64 errorFrameCount = 0;    //错误帧
    quint64 discardFrameCount = 0;  //丢弃帧
    quint64 recCount = 0;
    quint64 tecCount = 0;
};

//对应着程序中的“CAN统计窗口”
//主要功能：显示各个CAN接口的需要统计（对应着CanStatisticsData结构体中的字段）的内容
class CanStatisticsWidget : public QWidget
{
    Q_OBJECT
public:
    explicit CanStatisticsWidget(QWidget *parent = nullptr);
    ~CanStatisticsWidget();

signals:
    void updateBusLoad(const QString &rname,int time,double value);
    void updateDiscardFrame(const QString &rname,quint8 rxNum,quint8 txNum,int discardNum);

private:
    void initUi();
    void initSignal();

    void addRowControl(int row);
    QCheckBox *createChannelCheckBox(const QString &text);
    QTableWidgetItem *createTextItem(const QString &text);
    void startStatistics(const QString &vname);
    void stopStatistics(const QString &vname);

    QPair<QString,int> parseVirtualName(const QString &vname);
    void resetTableRowNum(int num);
    void resetCurveNum(int num);
    void updateRowData(int row);

    bool setBusLoadCallback(const QString &rname);
    bool setDiscardFrameCallback(const QString &rname);
    void unsetBusLoadCallback(const QString &rname);
    void unsetDiscardFrameCallback(const QString &rname);

    void busLoadCbHelp(float rate,wizbus::TIMESTAMP time,char *portname);
    void discardFrameCbHelp(quint8 rxnum,quint8 txnum,quint32 lostNum,wizbus::TIMESTAMP time,char* portname);

private slots:
    void onCheckBoxClicked(bool checked);
    void onCanNumChange(int num);

    void onUpdateTimerTimeout();

    void onUpdateBusLoad(const QString &rname,int time,double value);
    void onUpdateDiscardFrame(const QString &rname,quint8 rxNum,quint8 txNum,int discardNum);

    void onDataFrameReadyRead(const PDataFrames &dataframes);
    void onRealChnNumChange();

private:
    Ui::CanStatisticsWidget *ui;
    QMap<QString,QCheckBox*> m_startBoxMap;
    QVector<CanStatisticsData> m_canDataVec;
    QVector<TimeCurve*> m_busLoadCurveVec;
};

#endif // CANSTATISTICSWIDGET_H
