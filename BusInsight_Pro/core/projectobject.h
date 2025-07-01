#ifndef PROJECTOBJECT_H
#define PROJECTOBJECT_H

#include <QObject>
#include <QMap>
#include "appsingleton.h"
#include "channel.h"
class CanPeriodicMessage;
class LinPeriodicMessage;


#define MAX_CHN_NUM 512
struct CanE2EParm
{
    quint16 poly;
    quint16 init;
    quint16 xorout;
    quint16 Endian = 1; //1 : 大端 2：小端 （默认大端）
};
/// @date: 2023.09.28 change by whm
/// @brief:该对象使用AppSingleton实现单例
/// 用于整个项目中传递一些信号
class ProjectObject : public QObject
{
    Q_OBJECT
public:
    static CanE2EParm e2ePram;
    /// @date: 2024.07.19 change by mahg
    /// @brief:修改通道数算法，前段密集，后边稀疏
//    static const int m_canMaxNum = MAX_CHN_NUM;
//    static const int m_linMaxNum = 128;
//    static const int m_fxrMaxNum = 12;
//    static const int m_ethMaxNum = 6;
    static QList<uint16_t> CanNumList;
    static QList<uint16_t> LinNumList;
    static QList<uint16_t> FrNumList;
    static QList<uint16_t> EthNumList;
    ProjectObject(QObject *parent = nullptr);
    ~ProjectObject() = default;

    void setProjectPath(const QString &path);
    QString getProjectPath();
    void addHistoryPath(const QString &path);
    void removeHistoryPath(const QString &path);
    QStringList getHistoryPath();
    void setRunning(bool running);
    bool isRunning();
    void setTimeStart(qint64 time);
    qint64 getTimeStart();

    int getAllProjectChnNum();
    int getChannelNum(Channel::ChannelType type);
    void resetChannelNum(Channel::ChannelType type,int num);

    QStringList getPanelPicturePath();
    void addPanelPicturePath(const QString &path);

signals:
    void proStatusChange(bool isRunning);
    void canNumChange(int num);
    void linNumChange(int num);
    void fxrNumChange(int num);
    void ethNumChange(int num);

    void updateMsgModel(CanPeriodicMessage *msg,bool updateSig);
    void updateMsgModel(LinPeriodicMessage *msg,bool updateSig);
    void updateFxrMsgModel();

private:
    QString m_projectPath;              //项目路径
    QStringList m_historyPath;          //最近访问的项目路径
    bool m_running = false;             //项目是否start
    QMap<int,int> m_channelNumMap;      //保存每种类型chn的数量
    qint64 timeStart =0 ;               //项目开始时间


    //保存panel用到的图片路径
    QStringList m_imagePath;
};

//用于计算项目时间和间隔时间的类
class BusDataFrameImpl
{
public:
    BusDataFrameImpl();

    qint64 calAbsoluteTime(qint64 curTime);

    qint64 calRelativeTime(const QString &key,qint64 absolutTime);

private:
    qint64 m_startTime;                 //项目开始的时间(收到第一帧算开始)
    QMap<QString,qint64> m_lastTimeMap; //<frameKey,time>
};

extern BusDataFrameImpl impl;

#endif // PROJECTOBJECT_H
