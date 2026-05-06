#ifndef DATAWINDOW_H
#define DATAWINDOW_H

#include <QLabel>
#include <QTableWidget>
#include <QProgressBar>
#include <QElapsedTimer>
#include <QTimer>
#include <QMutex>
#include <QMutexLocker>

#include "busdataframe.h"
#include <boost/logic/tribool.hpp>
#include "periodicmsgreceiver.h"
#include "Debus_SomeIpDefine.h"

class QVBoxLayout;
class SigInfo;
class Cpp;

/// @date: 2023.03.06 change by mahg
/// @brief:添加2个类，解决在值不变时也不停刷新页面，导致卡顿问题
class MLabel:public QLabel
{
    Q_OBJECT
public:
    MLabel(QWidget* parent=nullptr);
    void setState(boost::tribool tribool);
private:
    boost::tribool value;
};

class MProgress:public QProgressBar
{
    Q_OBJECT
public:
    MProgress(QWidget* parent=nullptr);
    void setEnable(bool isenable);
    void setMinimum(int min);
    void setMaximum(int max);
    void setValue(unsigned int toValue);
    static unsigned int calculatePercentage(double current,double min,double max);
private:
    unsigned long long currentVlaue = 0;
    bool isEnable=false;
    int m_min=0,m_max=100;
    int range=100;
};
//-----------------------------------

//界面中对应的“信号数据”窗口
//主要功能：显示用户已添加的信号的各种数值
enum WidgetType{
    LedWidget,
    ProgressBarWidget
};
struct Witem{
    Witem(){}
    Witem(QWidget* w,WidgetType tp):widget(w),widgetType(tp),lastFrushTime(0){}
    QWidget* widget;
    WidgetType widgetType;
    quint64 lastFrushTime;
};

struct SignalsAdded{
    std::shared_ptr<BusDataFrame> framedata;
    QSet<QString> sigsAdded;
};

class DataWindow : public QWidget
{
    Q_OBJECT
public:
    explicit DataWindow(QWidget *parent = nullptr);
    ~DataWindow();
    static const char *dataWindow;
    QList<QPair<QString,QString>> getChannelAndSignals();
    void addNewSignals(const QList<std::pair<QString,SigInfo>> &sigList, bool status);

public slots:
    void addselectSignal(const QString&,const QString&,const QString&);
    void onSigRecvFieldValue(ServiceId serviceId,MethodId method,const QString& fieldName,int status);

private slots:
    void customMenuRequested(QPoint pos);
    void onDataFrameReadyRead(const PDataFrames &dataframes);
    void processData();

private:
    static const QStringList headerLabel;
    QStringList header = {tr("Channel"),tr("Name"), tr("Value"), tr("Unit"), tr("Raw Value"), tr("Value Bar")};
    QTableWidget *tableWidget;
    QAction *add = NULL, *remove = NULL;
    QTimer refreshTimer;

    //用来检测组件对应的帧是不是持续收到
    QTimer* checkValidTime;
    QMap<QString,Witem> delayTimeMap;

    void addSignal();
    void deleteSignal();
    void deleteAllsignal();
    void findSignal();

    QWidget* createToolBar();
    QWidget* createCoreWidget();
    void addTableWidgetItem(const QString &vname, const SigInfo &siginfo);
    void appendOneSignal(const QString &sigAncestor, const SigValueInfo &sigInfo);
    QMap<QString,int> signalRowMap;
    QMap<QString/*serviceid.fieldname*/, QList<int>> fieldRowMap;
    QMap<QString, QSet<QString>> fileItemMap;

    QVBoxLayout *mainlayout = nullptr;
    QMenu *menu = nullptr;
    typedef QPair<QString,QString> DealFrameName;//CHNName，frameName
    QMap<DealFrameName,SignalsAdded> m_dealingFrame;
    QSet<QString> m_dealingField;

    //add
private:
    //flag,min,max,unit,rawValue
    std::tuple<bool,double,double,QString,double,char,double> getCanSignalInfo(const QString &chnName,const QString &sigName);
    std::tuple<bool,double,double,QString,double,char,double> getLinSignalInfo(const QString &chnName,const QString &sigName);
    std::tuple<bool,double,double,QString,double,char,double> getFxrSignalInfo(const QString &chnName,const QString &sigName);
    bool getSomeipPropertyDescription(const std::shared_ptr<Cpp> cppStruct, std::tuple<bool, double, double, QMap<int, QString> > &description);
    QMutex m_mutex;
};

#endif // DATAWINDOW_H
