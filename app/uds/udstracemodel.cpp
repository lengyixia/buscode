#include "UdsTraceModel.h"
#include <QDebug>
#include "serviceinfo.h"

/// @date: 2023.08.30 change by name
/// @brief:

UdsTraceModel::UdsTraceModel(QObject *parent)
    : QAbstractTableModel(parent),
//      m_logger(new XUDSFrameLogger),
      m_logEnabled(false)
{
    initUdsTable();
}

UdsTraceModel::~UdsTraceModel()
{
//    delete m_logger;
}

void UdsTraceModel::initUdsTable()
{
    for (int i = 0; i < UDS_SERVICE_NUM; i++) {
        if (!Uds_Names[i].isEmpty()) {
            m_udsNameTable[Uds_Type[i]] = Uds_Names[i].right(Uds_Names[i].size() - 6);
        }
    }
}

int UdsTraceModel::rowCount(const QModelIndex &parent) const
{
    Q_UNUSED(parent);
    return m_pUdsLog.size();
}

int UdsTraceModel::columnCount(const QModelIndex &parent) const
{
    Q_UNUSED(parent);
    return eCOL_MAX;
}

QVariant UdsTraceModel::data(const QModelIndex &index, int role) const
{
    UdsLogFormat logItem = m_pUdsLog.at(index.row());
    if (role == Qt::DisplayRole) {
        switch (index.column()) {
            case eCOL_TIMESTAMP:
                return logItem.timestamp.toString("hh:mm:ss.zzz");
                break;
            case eCOL_DIRECTION:
                if (logItem.dir == SEND) {
                    return QString("TX");
                } else if (logItem.dir == RECEIVE) {
                    return QString("RX");
                }
                break;
            case eCOL_STATE:
            {
                if (logItem.state == (int)UDSReply::NoError) {
                    return QString("Success");
                } else if (logItem.state == (int)UDSReply::TimeoutError){
                    return QString("Timeout");
                } else if (logItem.state == (int)UDSReply::NegativePending) {
                    return QString("Pending");
                } else if (logItem.state == (int)UDSReply::ProtocolError) {
                    return QString("Protocol Error");
                }
                break;
                //        case eCOL_SERVICEID:
                //            return QString::number(logItem.id, 16).toUpper();
            }

            case eCOL_ID:
            {
                return QString("0x") + QString::number(logItem.reqResId, 16);
            }
            case eCOL_SERVICEDATA:
            {
                if (logItem.service->getType() == DelayService) {
                    return QVariant();
                }
                return QString::fromLatin1(logItem.data.toHex(' ').toUpper());
            }
            case eCOL_DESCRIPTION:
            {
                //TODO including in UDSInterpreter
                if (logItem.serviceId == static_cast<quint8>(DelayService)) {
                    switch (logItem.dir) {
                    case SEND:
                        return QString("Delay Start");
                    case RECEIVE:
                        return QString("Delay End");
                    }
                }

                if (logItem.noResponseRequested && logItem.dir == RECEIVE) {
                    return QString("No Response Message Requested");
                }
                return m_udsNameTable[static_cast<ServiceType>(logItem.serviceId)];
            }
        }
    }
    return QVariant();
}

QVariant UdsTraceModel::headerData(int section, Qt::Orientation orientation, int role) const
{
    if (role != Qt::DisplayRole)
        return QVariant();

    if (orientation == Qt::Horizontal) {
        switch (section) {
            case eCOL_TIMESTAMP:
                return QString("Time");
                break;
            case eCOL_DIRECTION:
                return QString("Dir");
                break;
            case eCOL_STATE:
                return QString("State");
                break;
            case eCOL_ID:
                return QString("ID");
                break;
            case eCOL_SERVICEDATA:
                return QString("Data");
                break;
            case eCOL_DESCRIPTION:
                return QString("Description");
        }
    } else {
        return QString("%1").arg(section + 1);
    }
    return QVariant();
}



void UdsTraceModel::handleUdsLogInfo(const UdsLogFormat &logData)
{
   //m_curLogData = logData;
   //insertRows(m_pUdsLog.size(), 1, QModelIndex());
   beginInsertRows(QModelIndex(), m_pUdsLog.size(), m_pUdsLog.size());
   m_pUdsLog.append(logData);
   emit sigNewDataArrived();
#ifdef F_NO_DEBUG
   qDebug() << "uds log:" << "Id:" << QString::number(logData.serviceId, 16) << " data:" << logData.data.toHex(' ')
            << " Error No:" << logData.state;
#endif
//   m_logger->writeFrame(logData);

   endInsertRows();
}

void UdsTraceModel::clearData()
{
    beginResetModel();
    m_pUdsLog.clear();
    endResetModel();
}
