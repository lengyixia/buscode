#ifndef LINSTATISTICSWIDGET_H
#define LINSTATISTICSWIDGET_H

#include <QWidget>
#include <QMap>
#include "wizbus_message.h"
class QCheckBox;
class QTableWidgetItem;
class BusDataFrame;

namespace Ui {
class LinStatisticsWidget;
}

struct LinStatisticsData
{
    double busLoad = 0.0;           //负载率
    quint32 allSendCount = 0;       //所有发送的帧
    quint32 allRecvCount = 0;       //所有接收的帧
    quint32 errorFrameCount = 0;    //错误帧
    quint32 discardFrameCount = 0;  //丢弃帧
};

class LinStatisticsWidget : public QWidget
{
    Q_OBJECT
public:
    explicit LinStatisticsWidget(QWidget *parent = nullptr);
    ~LinStatisticsWidget();

signals:
    void updateDiscardFrame(const QString &rname,int discardNum);

private:
    void initUi();
    void initSignal();

    void addRowControl(int row);
    QCheckBox *createChannelCheckBox(const QString &text);
    QTableWidgetItem *createTextItem(const QString &text);
    void startStatistics(const QString &vname);
    void stopStatistics(const QString &vname);

    QPair<QString,int> parseVirtualName(const QString &vname);
    void updateRowData(int row);

    bool setDiscardFrameCallback(const QString &rname);
    void unsetDiscardFrameCallback(const QString &rname);

    void discardFrameCbHelp(quint8 rxnum,quint8 txnum,quint32 lostNum,wizbus::TIMESTAMP time,char* portname);

private slots:
    void onCheckBoxToggled(bool checked);
    void onLinNumChange(int num);

    void onUpdateTimerTimeout();

    void onUpdateDiscardFrame(const QString &rname,int discardNum);

    void onDataFrameReadyRead(const std::vector<std::shared_ptr<BusDataFrame>> &dataframes);
    void onRealChnNumChange();

private:
    Ui::LinStatisticsWidget *ui;
    QMap<QString,QCheckBox*> m_startBoxMap;
    QVector<LinStatisticsData> m_linDataVec;
};

#endif // LINSTATISTICSWIDGET_H
