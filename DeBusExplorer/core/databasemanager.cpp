#include "databasemanager.h"
#include "DbcFile.h"
#include "LdfFile.h"
#include "devicelinkmanager.h"
#include "Debus_CAN.h"
#include "Debus_LIN.h"
#include <QApplication>
#include <QtConcurrent>
#include <qtconcurrentmap.h>
#include <functional>
#include "Debus_FLEXRAY.h"
#include "AutosarArxmlHandle.h"

DataBaseManager::DataBaseManager(QObject *parent):QObject(parent)
{
}

//返回加载的数据库，格式<虚拟端口名称，数据库路径>
QMap<QString, QString> DataBaseManager::getDbFilePathMap()
{
    return m_dbFilePathMap;
}

QMap<QString, QString> DataBaseManager::getArxmlFilePathMap()
{
    return m_arxmlFilePathMap;
}

//返回对应端口加载的数据库
QString DataBaseManager::getDbFilePath(const QString &chnName)
{
    if(!m_dbFilePathMap.contains(chnName)) return QString();
    return m_dbFilePathMap[chnName];
}

QString DataBaseManager::getFrameNameByIdVarient(const QString &chnName, const QVariant &id)
{
    auto chnType=Channel::getTypeByStr(chnName);
    Channel ch(chnType,chnName);
    switch (chnType) {
    case CAN:
        if(!isLoadArxml(ch))
            return getDbcMessagePtr(chnName,id.toUInt())->name;
        else
            return QString::fromStdString(getCanAutosarArxmlHandle(chnName)->getCanFrameById(id.toUInt())->name);
        break;
    case LIN:
        if(!isLoadArxml(ch))
            return getLdfFrame(chnName,id.toUInt())->name();
        else
            return QString::fromStdString(getLinAutosarArxmlHandle(chnName)->getLinFrameById(id.toUInt())->name);
        break;
    case FLEXRAY:
    {
        auto frkey=id.value<FibexFrameKey>();
        if(!isLoadArxml(ch))
            return getFbFrame(chnName,frkey)->name();
        else
            return QString::fromStdString(getFlexrayAutosarArxmlHandle(chnName)->getFbFrame(frkey.m_slotId,frkey.m_baseCycle,frkey.m_cycleRepetition)->name);

        break;
    }
    case ETHERNET:

        break;
    default:
        break;
    }
    return "";
}

Vector::DBC::DbcFile *DataBaseManager::getDbcHandle(const QString &chnName)
{
    Channel chn(CAN,chnName);
    return m_dbFileMap.value(chn,{NotLoad,nullptr}).first==Loaded ? static_cast<Vector::DBC::DbcFile*>(m_dbFileMap[chn].second) : nullptr;
}

Vector::DBC::Network *DataBaseManager::getDbcNetwork(const QString &chnName)
{
    Channel chn(CAN,chnName);
    if(m_dbFileMap.value(chn,{NotLoad,nullptr}).first==Loaded) return static_cast<Vector::DBC::DbcFile*>(m_dbFileMap[chn].second)->network();
    return nullptr;
}

AutosarArxmlHandle *DataBaseManager::getCanAutosarArxmlHandle(const QString &chnName)
{
    Channel chn(CAN,chnName);
    if(m_arxmlFileMap.value(chn,{NotLoad,nullptr}).first==Loaded)
        return (AutosarArxmlHandle*)m_arxmlFileMap[chn].second;
    return nullptr;
}

AutosarArxmlHandle *DataBaseManager::getLinAutosarArxmlHandle(const QString &chnName)
{
    Channel chn(LIN,chnName);
    if(m_arxmlFileMap.value(chn,{NotLoad,nullptr}).first==Loaded)
        return (AutosarArxmlHandle*)m_arxmlFileMap[chn].second;
    return nullptr;
}

AutosarArxmlHandle *DataBaseManager::getFlexrayAutosarArxmlHandle(const QString &chnName)
{
    Channel chn(FLEXRAY,chnName);
    if(m_arxmlFileMap.value(chn,{NotLoad,nullptr}).first==Loaded)
        return (AutosarArxmlHandle*)m_arxmlFileMap[chn].second;
    return nullptr;
}

Vector::DBC::Message *DataBaseManager::getDbcMessagePtr(const QString &chnName, quint32 id)
{
    auto network = getDbcNetwork(chnName);
    if(!network || !network->messages.contains(id))
    {
        return nullptr;
    }
    return network->messages[id].get();
}

ASAM::LDF::File *DataBaseManager::getLdfHandle(const QString &chnName)
{
    Channel chn(LIN,chnName);
    return m_dbFileMap.value(chn,{NotLoad,nullptr}).first==Loaded ? static_cast<ASAM::LDF::File*>(m_dbFileMap[chn].second) : nullptr;
}

ASAM::LDF::LdfNetwork *DataBaseManager::getLdfNetwork(const QString &chnName)
{
    Channel chn(LIN,chnName);
    if(m_dbFileMap.value(chn,{NotLoad,nullptr}).first==Loaded) return static_cast<ASAM::LDF::File*>(m_dbFileMap[chn].second)->network();
    return nullptr;
}

ASAM::LDF::LdfFrame *DataBaseManager::getLdfFrame(const QString &chnName, quint8 id)
{
    auto network = getLdfNetwork(chnName);
    if(!network) return nullptr;
    return network->getFrameById(id);
}

ASAM::FIBEX::File *DataBaseManager::getFibexHandle(const QString &chnName)
{
    Channel chn(FLEXRAY,chnName);
    if(m_dbFileMap.value(chn,{NotLoad,nullptr}).first==Loaded) return static_cast<ASAM::FIBEX::File*>(m_dbFileMap[chn].second);
    return nullptr;
}

ASAM::FIBEX::Fibex *DataBaseManager::getFibexNetwork(const QString &chnName)
{
    Channel chn(FLEXRAY,chnName);
    if(m_dbFileMap.value(chn,{NotLoad,nullptr}).first==Loaded) return static_cast<ASAM::FIBEX::File*>(m_dbFileMap[chn].second)->fibex();
    return nullptr;
}

ASAM::FIBEX::FBFrame *DataBaseManager::getFbFrame(const QString &chnName, const FibexFrameKey &key)
{
    auto network = getFibexNetwork(chnName);
    if(!network) return nullptr;

    const auto *fbChannel = network->getChannelByName();
    return fbChannel->m_frames.value(key,nullptr);
}

ASAM::FIBEX::FBFrame *DataBaseManager::getFbFrame(const QString &chnName,int slotId, quint8 cycle)
{
    auto fxrFile = AppSingleton<DataBaseManager>::instance().getFibexHandle(chnName);
    if(!fxrFile) return nullptr;

    auto fxrChannel = fxrFile->fibex()->m_channels.begin().value();
    auto fxrFrames = fxrChannel->m_slotFrames.values(slotId);
    ASAM::FIBEX::FBFrame *fxrFrame = nullptr;
    for(auto &frame : fxrFrames)
    {
        if((cycle - frame->m_baseCycle) % frame->m_cycleRepetition==0)
        {
            fxrFrame = frame;
            break;
        }
    }
    return fxrFrame;
}

//根据端口名称和数据库路径进行数据库的加载
void DataBaseManager::loadDatabase(const Channel &chn, const QString &dbName, loadResultNotice noticeFunction,bool isSync)
{
    unLoadDatabase(chn);
    QString vChnName = chn.name;
    QString rChnName = AppSingleton<DeviceLinkManager>::instance().getRealName(vChnName);
    static QByteArray rChnArray;
    static QByteArray dbArray;
    rChnArray = rChnName.toUtf8();
    dbArray = dbName.toUtf8();

    if(isSync)
    {
        if(chn.type == CAN)
        {
            if (!LoadCanDbFile(rChnName.toUtf8().data(), dbName.toUtf8().data()))
            {
                PDatabase handle;
                int handleType = 0;
                if (!GetCanDbHandle(rChnName.toUtf8().data(), &handle, &handleType))
                {
                    if (QFileInfo(dbName).suffix() == "arxml")
                    {
                        m_arxmlFileMap[chn] = qMakePair(Loaded,(void*)handle);
                        m_arxmlFilePathMap.insert(chn.name, dbName);
                        emit networkArxmlUpdated(m_arxmlFileMap[chn].second,chn);
                    }
                    else
                    {
                        m_dbFileMap[chn] = qMakePair(Loaded,(void*)handle);
                        m_dbFilePathMap.insert(chn.name, dbName);
                        emit networkDbUpdated(m_dbFileMap[chn].second, chn);
                    }
                }
                noticeFunction(1);
            }
            else
            {
                noticeFunction(0);
            }
        }
        else if (chn.type == LIN)
        {
            if (!LoadLinDbFile(rChnName.toUtf8().data(), dbName.toUtf8().data()))
            {
                PDatabase handle;
                int handleType = 0;
                if (!GetLinDbHandle(rChnName.toUtf8().data(), &handle, &handleType))
                {
                    if (QFileInfo(dbName).suffix() == "arxml")
                    {
                        m_arxmlFileMap[chn] = qMakePair(Loaded,(void*)handle);
                        m_arxmlFilePathMap.insert(chn.name, dbName);
                        emit networkArxmlUpdated(m_arxmlFileMap[chn].second,chn);
                    }
                    else
                    {
                        m_dbFileMap[chn] = qMakePair(Loaded,(void*)handle);
                        m_dbFilePathMap.insert(chn.name, dbName);
                        emit networkDbUpdated(m_dbFileMap[chn].second, chn);
                    }
                }
                noticeFunction(1);
            }
            else
            {
                noticeFunction(0);
            }
        }
        else if (chn.type == FLEXRAY)
        {
            if (!LoadFrDbFile(rChnName.toUtf8().data(), dbName.toUtf8().data()))
            {
                PDatabase handle;
                int handleType = 0;
                if (!GetFrDbHandle(rChnName.toUtf8().data(), &handle, &handleType))
                {
                    if (QFileInfo(dbName).suffix() == "arxml")
                    {
                        m_arxmlFileMap[chn] = qMakePair(Loaded,(void*)handle);
                        m_arxmlFilePathMap.insert(chn.name, dbName);
                        emit networkArxmlUpdated(m_arxmlFileMap[chn].second,chn);
                    }
                    else
                    {
                        m_dbFileMap[chn] = qMakePair(Loaded,(void*)handle);
                        m_dbFilePathMap.insert(chn.name, dbName);
                        emit networkDbUpdated(m_dbFileMap[chn].second, chn);
                    }
                }
                noticeFunction(1);
            }
            else
            {
                noticeFunction(0);
            }
        }
    }
    else
    {
        if(chn.type == CAN)
        {

            if (QFileInfo(dbName).suffix() == "arxml")
            {
                m_arxmlFileMap[chn] = qMakePair(IsLoding,nullptr);
            }
            else
            {
                m_dbFileMap[chn] = qMakePair(IsLoding,nullptr);
            }
            auto func=std::bind(LoadCanDbFile, rChnArray.data(), dbArray.data());
            QFuture<int> future = QtConcurrent::run(func);
            QFutureWatcher<int>* watcher(new QFutureWatcher<int>());
            watcher->setFuture(future);
            connect(watcher,&QFutureWatcher<int>::finished,this,[=](){
                if(future.result() == 0)
                {
                    PDatabase handle;
                    int handleType = 0;
                    if (!GetCanDbHandle(rChnArray.data(), &handle, &handleType))
                    {
                        if (QFileInfo(dbName).suffix() == "arxml")
                        {
                            m_arxmlFileMap[chn] = qMakePair(Loaded, (void*)handle);
                            m_arxmlFilePathMap.insert(chn.name, dbName);
                            emit networkDbUpdated(m_arxmlFileMap[chn].second, chn);
                            noticeFunction(1);
                        }
                        else
                        {
                            m_dbFileMap[chn] = qMakePair(Loaded, (void*)handle);
                            m_dbFilePathMap.insert(chn.name, dbName);
                            emit networkDbUpdated(m_dbFileMap[chn].second, chn);
                            noticeFunction(1);
                        }
                    }

                }
                else
                {
                    if (QFileInfo(dbName).suffix() == "arxml")
                    {
                        m_arxmlFileMap[chn] = qMakePair(NotLoad, nullptr);
                        noticeFunction(0);
                    }
                    else
                    {
                        m_dbFileMap[chn] = qMakePair(NotLoad, nullptr);
                        noticeFunction(0);
                    }
                }

                watcher->deleteLater();
            });
        }
        else if (chn.type == LIN)
        {

            if (QFileInfo(dbName).suffix() == "arxml")
            {
                m_arxmlFileMap[chn] = qMakePair(IsLoding,nullptr);
            }
            else
            {
                m_dbFileMap[chn] = qMakePair(IsLoding,nullptr);
            }
            auto func=std::bind(LoadLinDbFile, rChnArray.data(), dbArray.data());
            QFuture<int> future = QtConcurrent::run(func);
            QFutureWatcher<int>* watcher(new QFutureWatcher<int>());
            watcher->setFuture(future);
            connect(watcher,&QFutureWatcher<int>::finished,this,[=](){
                if(future.result() == 0)
                {
                    PDatabase handle;
                    int handleType = 0;
                    if (!GetLinDbHandle(rChnArray.data(), &handle, &handleType))
                    {
                        if (QFileInfo(dbName).suffix() == "arxml")
                        {
                            m_arxmlFileMap[chn] = qMakePair(Loaded, (void*)handle);
                            m_arxmlFilePathMap.insert(chn.name, dbName);
                            emit networkDbUpdated(m_arxmlFileMap[chn].second, chn);
                            noticeFunction(1);
                        }
                        else
                        {
                            m_dbFileMap[chn] = qMakePair(Loaded, (void*)handle);
                            m_dbFilePathMap.insert(chn.name, dbName);
                            emit networkDbUpdated(m_dbFileMap[chn].second, chn);
                            noticeFunction(1);
                        }
                    }

                }
                else
                {
                    if (QFileInfo(dbName).suffix() == "arxml")
                    {
                        m_arxmlFileMap[chn] = qMakePair(NotLoad, nullptr);
                        noticeFunction(0);
                    }
                    else
                    {
                        m_dbFileMap[chn] = qMakePair(NotLoad, nullptr);
                        noticeFunction(0);
                    }
                }

                watcher->deleteLater();
            });
        }
        else if (chn.type == FLEXRAY)
        {
            if (QFileInfo(dbName).suffix() == "arxml")
            {
                m_arxmlFileMap[chn] = qMakePair(IsLoding,nullptr);
            }
            else
            {
                m_dbFileMap[chn] = qMakePair(IsLoding,nullptr);
            }
            auto func=std::bind(LoadFrDbFile, rChnArray.data(), dbArray.data());
            QFuture<int> future = QtConcurrent::run(func);
            QFutureWatcher<int>* watcher(new QFutureWatcher<int>());
            watcher->setFuture(future);
            connect(watcher,&QFutureWatcher<int>::finished,this,[=](){
                if(future.result() == 0)
                {
                    PDatabase handle;
                    int handleType = 0;
                    if (!GetFrDbHandle(rChnArray.data(), &handle, &handleType))
                    {
                        if (QFileInfo(dbName).suffix() == "arxml")
                        {
                            m_arxmlFileMap[chn] = qMakePair(Loaded, (void*)handle);
                            m_arxmlFilePathMap.insert(chn.name, dbName);
                            emit networkDbUpdated(m_arxmlFileMap[chn].second, chn);
                            noticeFunction(1);
                        }
                        else
                        {
                            m_dbFileMap[chn] = qMakePair(Loaded, (void*)handle);
                            m_dbFilePathMap.insert(chn.name, dbName);
                            emit networkDbUpdated(m_dbFileMap[chn].second, chn);
                            noticeFunction(1);
                        }
                    }

                }
                else
                {
                    if (QFileInfo(dbName).suffix() == "arxml")
                    {
                        m_arxmlFileMap[chn] = qMakePair(NotLoad, nullptr);
                        noticeFunction(0);
                    }
                    else
                    {
                        m_dbFileMap[chn] = qMakePair(NotLoad, nullptr);
                        noticeFunction(0);
                    }
                }

                watcher->deleteLater();
            });
        }
    }
}

//卸载对应端口的数据库
void DataBaseManager::unLoadDatabase(const Channel &chn)
{
    if(m_dbFileMap.value(chn,qMakePair(NotLoad,nullptr)).first!=Loaded&&(m_arxmlFileMap.value(chn,qMakePair(NotLoad,nullptr)).first!=Loaded)) return;
    QString vChnName = chn.name;
    QString rChnName = AppSingleton<DeviceLinkManager>::instance().getRealName(vChnName);
    if(chn.type==CAN)
    {
        UnloadCanDbFile(rChnName.toUtf8().data());
    }
    else if(chn.type==LIN)
    {
        UnloadLinDbFile(rChnName.toUtf8().data());
    }
    else if(chn.type==FLEXRAY)
    {
        UnloadFrDbFile(rChnName.toUtf8().data());
    }
    else if(chn.type==A2B)
    {
        return;
    }
    else
    {
        Q_ASSERT(false);
    }
    m_dbFileMap.remove(chn);
    m_dbFilePathMap.remove(chn.name);
    m_arxmlFileMap.remove(chn);
    m_arxmlFilePathMap.remove(chn.name);
    emit networkDbUpdated(nullptr,chn);
}

bool DataBaseManager::loadDatabase(const Channel &chn, const QString &rChnName, const QString &dbName)
{
    static QByteArray rChnArray;
    static QByteArray dbArray;
    rChnArray = rChnName.toUtf8();
    dbArray = dbName.toUtf8();

    if(chn.type == CAN)
    {
        if (!LoadCanDbFile(rChnName.toUtf8().data(), dbName.toUtf8().data()))
        {
            PDatabase handle;
            int handleType = 0;
            if (!GetCanDbHandle(rChnName.toUtf8().data(), &handle, &handleType))
            {
                if (QFileInfo(dbName).suffix() == "arxml")
                {
                    m_arxmlFileMap[chn] = qMakePair(Loaded,(void*)handle);
                    m_arxmlFilePathMap.insert(chn.name, dbName);
                    emit networkArxmlUpdated(m_arxmlFileMap[chn].second,chn);
                }
                else
                {
                    m_dbFileMap[chn] = qMakePair(Loaded,(void*)handle);
                    m_dbFilePathMap.insert(chn.name, dbName);
                    emit networkDbUpdated(m_dbFileMap[chn].second, chn);
                }
                return true;
            }
        }
        else
        {
            return false;
        }
    }
    else if (chn.type == LIN)
    {
        if (!LoadLinDbFile(rChnName.toUtf8().data(), dbName.toUtf8().data()))
        {
            PDatabase handle;
            int handleType = 0;
            if (!GetLinDbHandle(rChnName.toUtf8().data(), &handle, &handleType))
            {
                if (QFileInfo(dbName).suffix() == "arxml")
                {
                    m_arxmlFileMap[chn] = qMakePair(Loaded,(void*)handle);
                    m_arxmlFilePathMap.insert(chn.name, dbName);
                    emit networkArxmlUpdated(m_arxmlFileMap[chn].second,chn);
                }
                else
                {
                    m_dbFileMap[chn] = qMakePair(Loaded,(void*)handle);
                    m_dbFilePathMap.insert(chn.name, dbName);
                    emit networkDbUpdated(m_dbFileMap[chn].second, chn);
                }
                return true;
            }
        }
        else
        {
            return false;
        }
    }
    else if (chn.type == FLEXRAY)
    {
        if (!LoadFrDbFile(rChnName.toUtf8().data(), dbName.toUtf8().data()))
        {
            PDatabase handle;
            int handleType = 0;
            if (!GetFrDbHandle(rChnName.toUtf8().data(), &handle, &handleType))
            {
                if (QFileInfo(dbName).suffix() == "arxml")
                {
                    m_arxmlFileMap[chn] = qMakePair(Loaded,(void*)handle);
                    m_arxmlFilePathMap.insert(chn.name, dbName);
                    emit networkArxmlUpdated(m_arxmlFileMap[chn].second,chn);
                }
                else
                {
                    m_dbFileMap[chn] = qMakePair(Loaded,(void*)handle);
                    m_dbFilePathMap.insert(chn.name, dbName);
                    emit networkDbUpdated(m_dbFileMap[chn].second, chn);
                }
                return true;
            }

        }
        else
        {
            return false;
        }
    }
    return false;
}

bool DataBaseManager::unLoadDatabase(const Channel &chn, const QString &rChnName)
{
    if(m_dbFileMap.value(chn,qMakePair(NotLoad,nullptr)).first != Loaded
            &&(m_arxmlFileMap.value(chn,qMakePair(NotLoad,nullptr)).first != Loaded))
        return true;
    if (!rChnName.isEmpty())
    {
        if(chn.type==CAN)
        {
            if (UnloadCanDbFile(rChnName.toUtf8().data()))
                return false;
        }
        else if(chn.type==LIN)
        {
            if (UnloadLinDbFile(rChnName.toUtf8().data()))
                return false;
        }
        else if(chn.type==FLEXRAY)
        {
            if (!UnloadFrDbFile(rChnName.toUtf8().data()))
                return false;
        }
        else if(chn.type==A2B)
        {
            return true;
        }
        else
        {
            return false;
        }
    }

    m_dbFileMap.remove(chn);
    m_dbFilePathMap.remove(chn.name);
    m_arxmlFileMap.remove(chn);
    m_arxmlFilePathMap.remove(chn.name);
    emit networkDbUpdated(nullptr,chn);
    return true;
}

//卸载所有的数据库，加载新项目时使用
void DataBaseManager::unLoadAllDatabases()
{
    auto m = m_dbFileMap;
    for(auto it = m.cbegin();it!=m.cend();++it)
    {
        unLoadDatabase(it.key());
    }
}

//判断一个端口是否加载数据库了
DataBaseLoadState DataBaseManager::getDataBaseLoadState(const Channel &chn)
{
    if((m_dbFileMap.value(chn,qMakePair(NotLoad,nullptr)).first==Loaded)||(m_arxmlFileMap.value(chn,qMakePair(NotLoad,nullptr)).first==Loaded))
        return Loaded;
    if(m_dbFileMap.value(chn,qMakePair(NotLoad,nullptr)).first==IsLoding||m_arxmlFileMap.value(chn,qMakePair(NotLoad,nullptr)).first==IsLoding)
        return IsLoding;
    return m_dbFileMap.value(chn,qMakePair(NotLoad,nullptr)).first;
}

bool DataBaseManager::isLoadArxml(const Channel &chn)
{
    if(m_arxmlFileMap.contains(chn))
        return true;
    return false;
}

//返回CAN的ECU节点中的id列表
QList<quint32> DataBaseManager::getIdByDbNodeName(Vector::DBC::Network *network, const QString &dbNodeName)
{
    QList<quint32> idList;
    if(!network) return idList;

    for(const auto &message : std::as_const(network->messages))
    {
        bool isExist = false;
        if(message->transmitter.isEmpty())
        {
            if(message->transmitters.contains(dbNodeName)) isExist = true;
        }
        else
        {
            if(message->transmitter == dbNodeName) isExist = true;
        }

        if(isExist)
        {
            idList.push_back(message->id);
        }
    }
    return idList;
}

//返回LIN的ECU节点中的id列表
QList<quint32> DataBaseManager::getIdByDbNodeName(ASAM::LDF::LdfNetwork *network, const QString &dbNodeName)
{
    QList<quint32> idList;
    if(!network) return idList;

    auto *ldfNode = network->getNodeByName(dbNodeName);
    if(!ldfNode) return idList;

    auto txFrames = network->getTxFramesForNode(ldfNode->name());
    for(const auto &frame : txFrames)
    {
        idList.push_back(frame->id());
    }
    return idList;
}

//返回FlexRay的ECU节点中的id列表
QList<quint32> DataBaseManager::getIdByDbNodeName(ASAM::FIBEX::Fibex *network, const QString &dbNodeName)
{
    QList<quint32> idList;
    if(!network) return idList;

    auto *frNode = network->getNodeByName(dbNodeName);
    if(!frNode) return idList;
    for(const auto &frame : frNode->m_outputFrames)
    {
        idList.push_back(frame->m_slotId);
    }
    return idList;
}
