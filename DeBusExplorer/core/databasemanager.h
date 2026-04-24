#ifndef DATABASEMANAGER_H
#define DATABASEMANAGER_H

#include "channel.h"
#include "appsingleton.h"
#include "DbcFile.h"
#include "LdfFile.h"
#include "FibexFile.h"
#include <functional>

class AutosarArxmlHandle;

typedef enum {
    NotLoad=0,
    IsLoding=1,
    Loaded=2
}DataBaseLoadState;

using loadResultNotice=std::function<void(int)>;
/// @date: 2023.10.16 change by whm
/// @brief:管理加载数据库的类，该对象使用AppSingleton实现单例
class DataBaseManager: public QObject
{
    Q_OBJECT
public:
    DataBaseManager(QObject* parent=nullptr);
    QMap<QString,QString> getDbFilePathMap();
    QMap<QString,QString> getArxmlFilePathMap();
    QString getDbFilePath(const QString &chnName);

    QString getFrameNameByIdVarient(const QString &chnName,const QVariant& id);

    Vector::DBC::DbcFile *getDbcHandle(const QString &chnName);
    Vector::DBC::Network *getDbcNetwork(const QString &chnName);
    AutosarArxmlHandle *getCanAutosarArxmlHandle(const QString &chnName);
    AutosarArxmlHandle *getLinAutosarArxmlHandle(const QString &chnName);
    AutosarArxmlHandle *getFlexrayAutosarArxmlHandle(const QString &chnName);
    /// @date: 2024.08.07 change by mahg
    /// @brief:按值返回改为按指针返回
//    Vector::DBC::Message getDbcMessage(const QString &chnName,quint32 id,bool &ok);
    //改为
    Vector::DBC::Message* getDbcMessagePtr(const QString &chnName,quint32 id);


    ASAM::LDF::File *getLdfHandle(const QString &chnName);
    ASAM::LDF::LdfNetwork *getLdfNetwork(const QString &chnName);
    ASAM::LDF::LdfFrame *getLdfFrame(const QString &chnName,quint8 id);

    ASAM::FIBEX::File *getFibexHandle(const QString &chnName);
    ASAM::FIBEX::Fibex *getFibexNetwork(const QString &chnName);
    ASAM::FIBEX::FBFrame *getFbFrame(const QString &chnName,const FibexFrameKey &key);
    ASAM::FIBEX::FBFrame *getFbFrame(const QString &chnName,int slotId,quint8 cycle);

    void loadDatabase(const Channel &chn, const QString &dbName, loadResultNotice noticeFunction , bool issync);
    void unLoadDatabase(const Channel &chn);
    bool loadDatabase(const Channel &chn, const QString &rChnName, const QString &dbName);
    bool unLoadDatabase(const Channel &chn, const QString &rChnName);
    void unLoadAllDatabases();
    DataBaseLoadState getDataBaseLoadState(const Channel &chn);
    // 判断某一路通道是否加载的是Arxml文件
    bool isLoadArxml(const Channel &chn);

    static QList<quint32> getIdByDbNodeName(Vector::DBC::Network *network,const QString &dbNodeName);
    static QList<quint32> getIdByDbNodeName(ASAM::LDF::LdfNetwork *network,const QString &dbNodeName);
    static QList<quint32> getIdByDbNodeName(ASAM::FIBEX::Fibex *network,const QString &dbNodeName);

signals:
    void networkDbUpdated(void *,const Channel &);
    void networkArxmlUpdated(void *,const Channel &);

private:
    QMap<Channel,QPair<DataBaseLoadState,void*>> m_dbFileMap;        //保存所有端口已加载的数据库内容
    QMap<Channel,QPair<DataBaseLoadState,void*>> m_arxmlFileMap;    //保存所有端口已加载的Arxml数据库内容
    QMap<QString,QString> m_dbFilePathMap;  //保存已加载的数据库的路径（保存项目使用）
    QMap<QString,QString> m_arxmlFilePathMap;  //保存已加载的Arxml数据库的路径（保存项目使用）
    QMap<QString, QString> m_conMap;
};

#endif // DATABASEMANAGER_H
