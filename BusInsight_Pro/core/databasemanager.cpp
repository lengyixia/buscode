#include "databasemanager.h"
#include "File.h"
#include "LdfFile.h"
#include "devicelinkmanager.h"

#include <QApplication>

#include "wizbus_flexray.h"
#include "wizbus_error.h"

DataBaseManager::DataBaseManager(QObject *parent):QObject(parent)
{
    fxrExternalPath=QApplication::applicationDirPath() + "/DCS.dat";
}

QMap<QString, QString> DataBaseManager::getDbFilePathMap()
{
    return m_dbFilePathMap;
}

QString DataBaseManager::getDbFilePath(const QString &chnName)
{
    if(!m_dbFilePathMap.contains(chnName)) return QString();
    return m_dbFilePathMap[chnName];
}

Vector::DBC::File *DataBaseManager::getDbcHandle(const QString &chnName)
{
    Channel chn(Channel::CanChannel,chnName);
    return m_dbFileMap.contains(chn) ? static_cast<Vector::DBC::File*>(m_dbFileMap[chn]) : nullptr;
}

Vector::DBC::Network *DataBaseManager::getDbcNetwork(const QString &chnName)
{
    Channel chn(Channel::CanChannel,chnName);
    if(m_dbFileMap.contains(chn)) return static_cast<Vector::DBC::File*>(m_dbFileMap[chn])->network();
    return nullptr;
}

Vector::DBC::Message DataBaseManager::getDbcMessage(const QString &chnName,quint32 id,bool &ok)
{
    Vector::DBC::Message msg;
    auto network = getDbcNetwork(chnName);
    if(!network || !network->messages.contains(id))
    {
        ok = false;
        return msg;
    }
    ok = true;
    return network->messages[id];
}

ASAM::LDF::File *DataBaseManager::getLdfHandle(const QString &chnName)
{
    Channel chn(Channel::LinChannel,chnName);
    return m_dbFileMap.contains(chn) ? static_cast<ASAM::LDF::File*>(m_dbFileMap[chn]) : nullptr;
}

ASAM::LDF::LdfNetwork *DataBaseManager::getLdfNetwork(const QString &chnName)
{
    Channel chn(Channel::LinChannel,chnName);
    if(m_dbFileMap.contains(chn)) return static_cast<ASAM::LDF::File*>(m_dbFileMap[chn])->network();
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
    Channel chn(Channel::FxrChannel,chnName);
    if(m_dbFileMap.contains(chn)) return static_cast<ASAM::FIBEX::File*>(m_dbFileMap[chn]);
    return nullptr;
}

ASAM::FIBEX::Fibex *DataBaseManager::getFibexNetwork(const QString &chnName)
{
    Channel chn(Channel::FxrChannel,chnName);
    if(m_dbFileMap.contains(chn)) return static_cast<ASAM::FIBEX::File*>(m_dbFileMap[chn])->fibex();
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

bool DataBaseManager::loadDatabase(const Channel &chn, const QString &dbName)
{
    unLoadDatabase(chn);    //如果传入空路径，相当于解除绑定，返回true
    if(dbName.isEmpty()) return true;

    if(chn.type == Channel::CanChannel)
    {
        Vector::DBC::File *file = new Vector::DBC::File;
        if(file->load(dbName)==Vector::DBC::Status::Ok) m_dbFileMap[chn] = (void*)file;
        else { delete file; return false; }
    }
    else if(chn.type == Channel::LinChannel)
    {
        ASAM::LDF::File *file = new ASAM::LDF::File;
        if(file->load(dbName)) m_dbFileMap[chn] = (void*)file;
        else { delete file; return false; }
    }
    else if(chn.type == Channel::FxrChannel)
    {
        ASAM::FIBEX::File *file = new ASAM::FIBEX::File;
        if(file->load(dbName,fxrExternalPath))
        {
            m_dbFileMap[chn] = (void*)file;
            //把数据库指针交给sdk
            const QString rChnName = AppSingleton<DeviceLinkManager>::instance().getRealName(chn.name);
            if(!rChnName.isEmpty())
            {
                int ret = 0;
                ret = wbSetFibexHandle(rChnName.toLatin1().data(),file);
                if(ret!=SUCCESS) qDebug() << __LINE__ << ret;
            }
        }
        else { delete file; return false; }
    }
    else
    {
        return false;
    }

    m_dbFilePathMap.insert(chn.name,dbName);
    emit networkDbUpdated(m_dbFileMap[chn],chn);
    return true;
}

void DataBaseManager::unLoadDatabase(const Channel &chn)
{
    if(!m_dbFileMap.contains(chn)) return;
    if(chn.type==Channel::CanChannel)
    {
        Vector::DBC::File *file = (Vector::DBC::File *)m_dbFileMap[chn];
        delete file;
    }
    else if(chn.type==Channel::LinChannel)
    {
        ASAM::LDF::File *file = (ASAM::LDF::File *)m_dbFileMap[chn];
        delete file;
    }
    else if(chn.type==Channel::FxrChannel)
    {
        ASAM::FIBEX::File *file = (ASAM::FIBEX::File *)m_dbFileMap[chn];
        delete file;
    }
    else
    {
        Q_ASSERT(false);
    }
    m_dbFileMap.remove(chn);
    m_dbFilePathMap.remove(chn.name);
    emit networkDbUpdated(nullptr,chn);
}

void DataBaseManager::unLoadAllDatabases()
{
    auto m = m_dbFileMap;
    for(auto it = m.cbegin();it!=m.cend();++it)
    {
        unLoadDatabase(it.key());
    }
}

bool DataBaseManager::isLoadDatabase(const Channel &chn)
{
    return m_dbFileMap.contains(chn);
}

QList<quint32> DataBaseManager::getIdByDbNodeName(Vector::DBC::Network *network, const QString &dbNodeName)
{
    QList<quint32> idList;
    if(!network) return idList;

    for(const auto &message : network->messages)
    {
        bool isExist = false;
        if(message.transmitter.isEmpty())
        {
            if(message.transmitters.contains(dbNodeName)) isExist = true;
        }
        else
        {
            if(message.transmitter == dbNodeName) isExist = true;
        }

        if(isExist)
        {
            idList.push_back(message.id);
        }
    }
    return idList;
}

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
