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

    unLoadDatabase(chn);    //解绑当前的数据库
    if(chn.type == CAN)
    {
        using DBCFile=Vector::DBC::DbcFile;
        /// @date: 2024.05.08 change by mahg
        /// @brief:放在单独线程加载数据库，防止数据库过大导致卡顿
        // Vector::DBC::File *file = new Vector::DBC::File;
        // if(file->load(dbName)==Vector::DBC::Status::Ok) m_dbFileMap[chn] = (void*)file;
        // else { delete file; return false; }
        if(isSync)
        {
            if(QFileInfo(dbName).suffix()=="arxml")
            {
                AutosarArxmlHandle *autosarArxmlHandle=new AutosarArxmlHandle;
                if(!autosarArxmlHandle->parse(dbName.toUtf8().data()))
                {
                    m_arxmlFileMap[chn]=qMakePair(Loaded,(void*)autosarArxmlHandle);
                    m_arxmlFilePathMap.insert(chn.name,dbName);
                    emit networkArxmlUpdated(m_arxmlFileMap[chn].second,chn);
                    noticeFunction(1);
                }
                else
                {
                    noticeFunction(0);
                    delete autosarArxmlHandle;
                    autosarArxmlHandle = nullptr;
                }
                QString realChannel = AppSingleton<DeviceLinkManager>::instance().getRealName(chn.name);
                auto ret{SetCanDbHandle(realChannel.toUtf8().data(),autosarArxmlHandle,0)};
                if(ReturnCode::SUCCESS!=ret)
                {
                    qWarning()<<"SetCanDbHandle:"<<ret;
                }
            }
            else
            {
                DBCFile *file = new DBCFile;
                if(file->load(dbName)==Vector::DBC::Status::Ok)
                {
                    m_dbFileMap[chn] = qMakePair(Loaded,(void*)file);
                    m_dbFilePathMap.insert(chn.name,dbName);
                    emit networkDbUpdated(m_dbFileMap[chn].second,chn);
                    noticeFunction(1);
                }
               else
                {
                    noticeFunction(0);
                    delete file;
                    file = nullptr;
                }
                //解析结果发送到SDK
                QString realChannel = AppSingleton<DeviceLinkManager>::instance().getRealName(chn.name);
                auto ret{SetCanDbHandle(realChannel.toUtf8().data(),file,0)};
                if(ReturnCode::SUCCESS!=ret)
                {
                    qWarning()<<"SetCanDbHandle:"<<ret;
                }
            }

        }
        else
        {
            if(QFileInfo(dbName).suffix()=="arxml")
            {
                m_arxmlFileMap[chn]=qMakePair(IsLoding,nullptr);
                AutosarArxmlHandle *autosarArxmlHandle=new AutosarArxmlHandle;
                auto func=std::bind((int(AutosarArxmlHandle::*)(const std::string &))&AutosarArxmlHandle::parse,autosarArxmlHandle,dbName.toStdString());
                QFuture<int> future=QtConcurrent::run(func);
                QFutureWatcher<int>* watcher(new QFutureWatcher<int>());
                connect(watcher,&QFutureWatcher<int>::finished,this,[=](){
                    if(future.result()==0)
                    {
                        m_arxmlFileMap[chn]=qMakePair(Loaded,(void*)autosarArxmlHandle);
                        m_arxmlFilePathMap.insert(chn.name,dbName);
                        emit networkArxmlUpdated(m_arxmlFileMap[chn].second,chn);
                        noticeFunction(1);
                        QString realChannel = AppSingleton<DeviceLinkManager>::instance().getRealName(chn.name);
                        auto ret{SetCanDbHandle(realChannel.toUtf8().data(),autosarArxmlHandle,0)};
                        if(ReturnCode::SUCCESS!=ret)
                        {
                            qWarning()<<"SetCanDbHandle:"<<ret;
                        }
                    }
                    else
                    {
                        m_arxmlFileMap[chn]=qMakePair(NotLoad,nullptr);
                        noticeFunction(0);
                        delete autosarArxmlHandle;
                        QString realChannel = AppSingleton<DeviceLinkManager>::instance().getRealName(chn.name);
                        auto ret{SetCanDbHandle(realChannel.toUtf8().data(),nullptr,0)};
                        if(ReturnCode::SUCCESS!=ret)
                        {
                            qWarning()<<"SetCanDbHandle:"<<ret;
                        }
                    }
                    watcher->deleteLater();
                });
                watcher->setFuture(future);
            }
            else
            {
                m_dbFileMap[chn] = qMakePair(IsLoding,nullptr);
                DBCFile *file = new DBCFile;
                auto func=std::bind((Vector::DBC::Status(DBCFile::*)(const QString&))&DBCFile::load,file,dbName);
                QFuture<Vector::DBC::Status> future=QtConcurrent::run(func);
                QFutureWatcher<Vector::DBC::Status>* watcher(new QFutureWatcher<Vector::DBC::Status>());
                connect(watcher,&QFutureWatcher<Vector::DBC::Status>::finished,this,[=](){
                    if(future.result()==Vector::DBC::Status::Ok)
                    {
                        m_dbFileMap[chn] = qMakePair(Loaded,(void*)file);
                        m_dbFilePathMap.insert(chn.name,dbName);
                        emit networkDbUpdated(m_dbFileMap[chn].second,chn);
                        noticeFunction(1);
                        const QString rChnName = AppSingleton<DeviceLinkManager>::instance().getRealName(chn.name);
                        if(!rChnName.isEmpty())
                        {
                            int ret = 0;
                            ret = SetCanDbHandle(rChnName.toLatin1().data(),file);

                        }
                    }
                    else
                    {
                        m_dbFileMap[chn] = qMakePair(NotLoad,nullptr);
                        noticeFunction(0);
                        delete file;
                        const QString rChnName = AppSingleton<DeviceLinkManager>::instance().getRealName(chn.name);
                        if(!rChnName.isEmpty())
                        {
                            int ret = 0;
                            ret = SetCanDbHandle(rChnName.toLatin1().data(),nullptr);

                        }
                    }

                    watcher->deleteLater();
                });
                watcher->setFuture(future);
            }
        }
    }
    else if(chn.type == LIN)
    {
        using LDFFile=ASAM::LDF::File;

        if(isSync)//同步
        {
            if(QFileInfo(dbName).suffix()=="arxml")
            {
                AutosarArxmlHandle *autosarArxmlHandle=new AutosarArxmlHandle;
                if(!autosarArxmlHandle->parse(dbName.toUtf8().data()))
                {
                    noticeFunction(1);
                    m_arxmlFileMap[chn]=qMakePair(Loaded,(void*)autosarArxmlHandle);
                    m_arxmlFilePathMap.insert(chn.name,dbName);
                    emit networkArxmlUpdated(m_arxmlFileMap[chn].second,chn);
                }
                else
                {
                    delete autosarArxmlHandle;
                    autosarArxmlHandle = nullptr;
                    noticeFunction(0);
                }
                QString realChannel = AppSingleton<DeviceLinkManager>::instance().getRealName(chn.name);
                auto ret{SetLinDbHandle(realChannel.toUtf8().data(),autosarArxmlHandle,0)};
                if(ReturnCode::SUCCESS!=ret)
                {
                    qWarning()<<"SetLinDbHandle:"<<ret;
                }
            }
            else
            {
                LDFFile *file = new LDFFile;
                if(file->load(dbName))
                {
                    noticeFunction(1);
                    m_dbFileMap[chn] = qMakePair(Loaded,(void*)file);
                    m_dbFilePathMap.insert(chn.name,dbName);
                    emit networkDbUpdated(m_dbFileMap[chn].second,chn);
                }
                else
                {
                    delete file;
                    file = nullptr;
                    noticeFunction(0);
                }
                //解析结果发送到SDK
                QString realChannel = AppSingleton<DeviceLinkManager>::instance().getRealName(chn.name);
                auto ret{SetLinDbHandle(realChannel.toUtf8().data(),file,0)};
                if(ReturnCode::SUCCESS!=ret)
                {
                    qWarning()<<"SetLinDbHandle:"<<ret;
                }
            }
        }
        else//异步
        {
            if(QFileInfo(dbName).suffix()=="arxml")
            {
                AutosarArxmlHandle *autosarArxmlHandle=new AutosarArxmlHandle;
                m_arxmlFileMap[chn]=qMakePair(IsLoding,nullptr);
                auto func=std::bind((int(AutosarArxmlHandle::*)(const std::string&))&AutosarArxmlHandle::parse,autosarArxmlHandle,dbName.toStdString());
                QFuture<int> result=QtConcurrent::run(func);
                QFutureWatcher<int>* watch(new QFutureWatcher<int>());
                connect(watch,&QFutureWatcher<int>::finished,this,[=](){
                    if(result.result()==0)
                    {
                        m_arxmlFileMap[chn] = qMakePair(Loaded,(void*)autosarArxmlHandle);
                        m_arxmlFilePathMap.insert(chn.name,dbName);
                        emit networkDbUpdated(m_dbFileMap[chn].second,chn);
                        noticeFunction(1);
                        const QString rChnName = AppSingleton<DeviceLinkManager>::instance().getRealName(chn.name);
                        if(!rChnName.isEmpty())
                        {
                            int ret = 0;
                            ret = SetLinDbHandle(rChnName.toLatin1().data(),autosarArxmlHandle,0);

                        }
                    }
                    else
                    {
                        m_arxmlFileMap[chn] = qMakePair(NotLoad,nullptr);
                        delete autosarArxmlHandle;
                        noticeFunction(0);
                        const QString rChnName = AppSingleton<DeviceLinkManager>::instance().getRealName(chn.name);
                        if(!rChnName.isEmpty())
                        {
                            int ret = 0;
                            ret = SetLinDbHandle(rChnName.toLatin1().data(),nullptr,0);

                        }
                    }
                    watch->deleteLater();
                });
                watch->setFuture(result);
            }
            else
            {
                LDFFile *file = new LDFFile;
                m_dbFileMap[chn] = qMakePair(IsLoding,nullptr);
                auto func=std::bind((bool(LDFFile::*)(const QString&))&LDFFile::load,file,dbName);
                QFuture<bool> result=QtConcurrent::run(func);
                QFutureWatcher<bool>* watch(new QFutureWatcher<bool>());
                connect(watch,&QFutureWatcher<bool>::finished,this,[=](){
                    if(result.result())
                    {
                        noticeFunction(1);
                        m_dbFileMap[chn] = qMakePair(Loaded,(void*)file);
                        m_dbFilePathMap.insert(chn.name,dbName);
                        emit networkDbUpdated(m_dbFileMap[chn].second,chn);
                        const QString rChnName = AppSingleton<DeviceLinkManager>::instance().getRealName(chn.name);
                        if(!rChnName.isEmpty())
                        {
                            int ret = 0;
                            ret = SetLinDbHandle(rChnName.toLatin1().data(),file,0);

                        }
                    }
                    else
                    {
                        m_dbFileMap[chn] = qMakePair(NotLoad,nullptr);
                        delete file;
                        noticeFunction(0);
                        const QString rChnName = AppSingleton<DeviceLinkManager>::instance().getRealName(chn.name);
                        if(!rChnName.isEmpty())
                        {
                            int ret = 0;
                            ret = SetLinDbHandle(rChnName.toLatin1().data(),nullptr,0);

                        }
                    }
                    watch->deleteLater();
                });
                watch->setFuture(result);
            }
        }
    }
    else if(chn.type == FLEXRAY)
    {
        using FibexFile=ASAM::FIBEX::File;
        FibexFile *file = new FibexFile;
        if(isSync)
        {
            if(QFileInfo(dbName).suffix()=="arxml")
            {
                const QString rChnName = AppSingleton<DeviceLinkManager>::instance().getRealName(chn.name);
                AutosarArxmlHandle *autosarArxmlHandle=new AutosarArxmlHandle;
                if(!autosarArxmlHandle->parse(dbName.toUtf8().data()))
                {                
                    m_arxmlFileMap[chn]=qMakePair(Loaded,(void*)autosarArxmlHandle);
                    m_arxmlFilePathMap.insert(chn.name,dbName);
                    emit networkArxmlUpdated(m_arxmlFileMap[chn].second,chn);
                    noticeFunction(1);

                    if(!rChnName.isEmpty())
                    {
                        int ret = 0;
                        ret = SetFrDbHandle(rChnName.toLatin1().data(),autosarArxmlHandle);
                    }
                }
                else
                {
                    delete autosarArxmlHandle;
                    noticeFunction(0);

                    if(!rChnName.isEmpty())
                    {
                        int ret = 0;
                        ret = SetFrDbHandle(rChnName.toLatin1().data(),nullptr);
                    }
                }
            }
            else
            {
                const QString rChnName = AppSingleton<DeviceLinkManager>::instance().getRealName(chn.name);

                if(file->load(dbName,QApplication::applicationDirPath() + "/DCS.dat"))
                {
                    noticeFunction(1);
                    m_dbFileMap[chn] = qMakePair(Loaded,(void*)file);
                    m_dbFilePathMap.insert(chn.name,dbName);
                    emit networkDbUpdated(m_dbFileMap[chn].second,chn);
                    //把数据库指针交给sdk
                    if(!rChnName.isEmpty())
                    {
                        int ret = 0;
                        ret = SetFrDbHandle(rChnName.toLatin1().data(),file);
                    }
                }
                else
                {
                    delete file;
                    noticeFunction(0);
                    if(!rChnName.isEmpty())
                    {
                        int ret = 0;
                        ret = SetFrDbHandle(rChnName.toLatin1().data(),nullptr);
                    }
                }

            }
        }
        else
        {
            if(QFileInfo(dbName).suffix()=="arxml")
            {
                m_arxmlFileMap[chn]=qMakePair(IsLoding,(void*)nullptr);
                AutosarArxmlHandle *autosarArxmlHandle=new AutosarArxmlHandle;
                auto func=std::bind((int(AutosarArxmlHandle::*)(const std::string&))&AutosarArxmlHandle::parse,autosarArxmlHandle,dbName.toStdString());
                QFuture<int> result=QtConcurrent::run(func);
                QFutureWatcher<int>* watch(new QFutureWatcher<int>());
                connect(watch,&QFutureWatcher<bool>::finished,this,[=](){
                    const QString rChnName = AppSingleton<DeviceLinkManager>::instance().getRealName(chn.name);
                    if(result.result()==0)
                    {
                        m_arxmlFileMap[chn] = qMakePair(Loaded,(void*)autosarArxmlHandle);
                        m_arxmlFilePathMap.insert(chn.name,dbName);
                        noticeFunction(1);
                        emit networkArxmlUpdated(m_arxmlFileMap[chn].second,chn);
                        if(!rChnName.isEmpty())
                        {
                            int ret = 0;
                            ret = SetFrDbHandle(rChnName.toLatin1().data(),autosarArxmlHandle);
                        }
                    }
                    else
                    {
                        m_arxmlFileMap[chn] = qMakePair(NotLoad,(void*)nullptr);
                        delete autosarArxmlHandle;
                        noticeFunction(0);
                        if(!rChnName.isEmpty())
                        {
                            int ret = 0;
                            ret = SetFrDbHandle(rChnName.toLatin1().data(),nullptr);
                        }
                    }
                    watch->deleteLater();
                });
                watch->setFuture(result);
            }
            else
            {
                const QString rChnName = AppSingleton<DeviceLinkManager>::instance().getRealName(chn.name);
                m_dbFileMap[chn] = qMakePair(IsLoding,(void*)nullptr);
                QFuture<bool> result=QtConcurrent::run(file,&FibexFile::load,dbName,QApplication::applicationDirPath() + "/DCS.dat");
                QFutureWatcher<bool>* watch(new QFutureWatcher<bool>());
                connect(watch,&QFutureWatcher<bool>::finished,this,[=](){
                    if(result.result())
                    {
                        noticeFunction(1);
                        m_dbFileMap[chn] = qMakePair(Loaded,(void*)file);
                        m_dbFilePathMap.insert(chn.name,dbName);
                        emit networkDbUpdated(m_dbFileMap[chn].second,chn);
                        //把数据库指针交给sdk

                        if(!rChnName.isEmpty())
                        {
                            int ret = 0;
                            ret = SetFrDbHandle(rChnName.toLatin1().data(),file);

                        }
                    }
                    else{
                        m_dbFileMap[chn] = qMakePair(NotLoad,(void*)nullptr);
                        delete file;
                        noticeFunction(0);
                        if(!rChnName.isEmpty())
                        {
                            int ret = 0;
                            ret = SetFrDbHandle(rChnName.toLatin1().data(),nullptr);

                        }
                    }
                    watch->deleteLater();
                });
                watch->setFuture(result);
            }
        }
    }
    else
    {
        noticeFunction(1);
    }
}

//卸载对应端口的数据库
void DataBaseManager::unLoadDatabase(const Channel &chn)
{
    if(m_dbFileMap.value(chn,qMakePair(NotLoad,nullptr)).first!=Loaded&&(m_arxmlFileMap.value(chn,qMakePair(NotLoad,nullptr)).first!=Loaded)) return;
    if(chn.type==CAN)
    {
        //删除已经发送给SDK的解析结果
        QString realChannel = AppSingleton<DeviceLinkManager>::instance().getRealName(chn.name);
        auto ret{SetCanDbHandle(realChannel.toUtf8().data(),nullptr,0)};
        if(ReturnCode::SUCCESS!=ret)
        {
            qWarning()<<"SetCanDbHandle:"<<ret;
        }
        Vector::DBC::DbcFile *file = (Vector::DBC::DbcFile *)m_dbFileMap[chn].second;
        AutosarArxmlHandle *arxmlHanlde=(AutosarArxmlHandle *)m_arxmlFileMap[chn].second;
        m_arxmlFileMap.remove(chn);
        m_arxmlFilePathMap.remove(chn.name);
        if (arxmlHanlde)
            delete arxmlHanlde;
        delete file;
    }
    else if(chn.type==LIN)
    {
        QString realChannel = AppSingleton<DeviceLinkManager>::instance().getRealName(chn.name);
        auto ret{SetLinDbHandle(realChannel.toUtf8().data(),nullptr,0)};
        if(ReturnCode::SUCCESS!=ret)
        {
            qWarning()<<"SetLinDbHandle:"<<ret;
        }

        ASAM::LDF::File *file = (ASAM::LDF::File *)m_dbFileMap[chn].second;
        AutosarArxmlHandle *arxmlHanlde=(AutosarArxmlHandle *)m_arxmlFileMap[chn].second;
        m_arxmlFileMap.remove(chn);
        m_arxmlFilePathMap.remove(chn.name);
        if (arxmlHanlde)
            delete arxmlHanlde;
        delete file;
    }
    else if(chn.type==FLEXRAY)
    {
        const QString rChnName = AppSingleton<DeviceLinkManager>::instance().getRealName(chn.name);
        UnloadFrDbFile(rChnName.toLatin1().data());
        ASAM::FIBEX::File *file = (ASAM::FIBEX::File *)m_dbFileMap[chn].second;
        AutosarArxmlHandle *arxmlHanlde=(AutosarArxmlHandle *)m_arxmlFileMap[chn].second;
        m_arxmlFileMap.remove(chn);
        m_arxmlFilePathMap.remove(chn.name);
        if (arxmlHanlde)
            delete arxmlHanlde;
        delete file;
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
    emit networkDbUpdated(nullptr,chn);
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

    for(const auto &message : network->messages)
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
