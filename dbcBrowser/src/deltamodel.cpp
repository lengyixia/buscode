#include "deltamodel.h"
#include "gbldata.h"

#include <QDebug>

DeltaModel::DeltaModel(QObject *parent) :
    QAbstractTableModel(parent)
{
}

QVariant DeltaModel::headerData(int section, Qt::Orientation orientation, int role) const
{
    if (role != Qt::DisplayRole)
        return QVariant();

    if (orientation == Qt::Horizontal)
    {
        switch (section)
        {
        case 0:
            return QString(tr("Name"));
            break;
        case 1:
            return QString(tr("Message"));
            break;
        case 2:
            return QString(tr("Multiplexing/Group"));
            break;
        case 3:
            return QString(tr("Startbit"));
            break;
        case 4:
            return QString(tr("Length"));
            break;
        case 5:
            return QString(tr("Byte Order"));
            break;
        case 6:
            return QString(tr("Value Type"));
            break;
        case 7:
            return QString(tr("Factor"));
            break;
        case 8:
            return QString(tr("Offset"));
            break;
        case 9:
            return QString(tr("Minimum"));
            break;
        case 10:
            return QString(tr("Maximum"));
            break;
        case 11:
            return QString(tr("Unit"));
            break;
        case 12:
            return QString(tr("Comment"));
            break;
        }
    }

    else
        return QString::number(section + 1);

    return QVariant();
}

int DeltaModel::rowCount(const QModelIndex &parent) const
{
    int rows = 0;

    /*
    if (!parent.isValid())
        return 0;
    */
    Q_UNUSED(parent);

#ifdef TRY_DELTA_MODEL
    if (m_pNetwork)
    {
        const QList<Vector::DBC::Signal*> &sigList = m_pNetwork->pSignals.values();

        rows = sigList.size();
    }

    //qDebug() << "m_pNetwork = " << m_pNetwork << ", total rows = " << rows;
#endif

    return rows;
}

int DeltaModel::columnCount(const QModelIndex &parent) const
{
    Q_UNUSED(parent);

    return 13;
}

QVariant DeltaModel::data(const QModelIndex &index, int role) const
{
    if (!index.isValid())
        return QVariant();

#ifdef TRY_DELTA_MODEL
    QString tempString;
    const Vector::DBC::Signal *pSignal;
    const QList<Vector::DBC::Signal*> &sigList = m_pNetwork->pSignals.values();

    if (index.row() >= (sigList.size()))
        return QVariant();

    if (role == Qt::DisplayRole)
    {
        if(m_pNetwork == NULL)
        {
#ifndef F_NO_DEBUG
            qDebug() << "call data(), m_pNetwork = " << m_pNetwork;
#endif
            return QVariant();
        }

        pSignal = sigList.at(index.row());
        //qDebug() << "index.row() = "<< index.row() << ", pSignal = " << pSignal;

        switch (index.column())
        {
        case 0: //
            return pSignal->name;
            break;
        case 1: //
            return pSignal->parentMessage->name;
            break;
        case 2: //
        {
            tempString = GblData::dbcGetMessageSignalGroup(
                pSignal->name,
                pSignal->parentMessage
                );

            if (tempString.isEmpty())
            {
                return QStringLiteral("-");
            }
            else
            {
                return tempString;
            }
            break;
        }
        case 3: //
            return QString::number(pSignal->startBit, 10);
            break;
        case 4: //
            return QString::number(pSignal->bitSize, 10);
            break;
        case 5: //
        {
            if (pSignal->byteOrder == Vector::DBC::ByteOrder::BigEndian)
                tempString = QObject::tr("Motorola");
            else
                tempString = QObject::tr("Intel");

            return tempString;
            break;
        }
        case 6: //
        {
            if (pSignal->valueType == Vector::DBC::ValueType::Unsigned)
                tempString = QObject::tr("Unsigned");
            else
                tempString = QObject::tr("Signed");
            return tempString;
            break;
        }
        case 7: //
            return QString::number(pSignal->factor, 10, 0);
            break;
        case 8: //
            return QString::number(pSignal->offset, 10, 0);
            break;
        case 9: //
            return QString::number(pSignal->minimumPhysicalValue, 10, 0);
            break;
        case 10: //
        {
            if (pSignal->maximumPhysicalValue < 65535)
                return QString::number(pSignal->maximumPhysicalValue, 10, 0);
            else
                return QObject::tr("%1").arg(pSignal->maximumPhysicalValue,0,'e',3);
            break;
        }
        case 11: //
            return pSignal->unit;
            break;
        case 12: //
            return pSignal->comment;
            break;
        default:
            return QVariant();
        }
    }
#endif

    return QVariant();
}
