#include "ResponseMappingModel.h"
#include"lasaLog.h"
#include"RequestWidget.h"
#include<QColor>


const QMap<int,QPair<QString,QString>> ResponseMappingModel::m_responseList
{
    //10
    {0,{"5001","defaultSession positive response."}},
    {1,{"5002009600c8","ProgrammingSession positive response.P2Server_max=150ms,P2*Server_max=2000ms"}},
    {2,{"5003009600c8","extendedDiagnosticSession positive response.(150ms,2000ms)"}},
    {3,{"5004","safetySystemDiagnosticSession positive response."}},
    {4,{"7f0112","sub-functionNotSupported"}},
    {5,{"7f0113","incorrectMessageLengthOrInvalidFormat"}},
    {6,{"7f0122","conditionsNotCorrect"}},
    //11
    {7,{"5101","hardReset positive response."}},
    {8,{"5102","keyOffOnReset positive response."}},
    {9,{"5103","softReset positive response."}},
    {10,{"51040a","enableRapidPowerShutDown positive response.powerDownTime=10s"}},
    {11,{"5105","disableRapidPowerShutDown positive response."}},
    {12,{"7f1112","sub-functionNotSupported"}},
    {13,{"7f1113","incorrectMessageLengthOrInvalidFormat"}},
    {14,{"7f1122","conditionsNotCorrect"}},
    {15,{"7f1133","securityAccessDenied"}},
    //27
    {16,{"67013657","requestSeed1 positive response.Seed=3657"}},
    {17,{"6702","requestSeed1 positive response.key=c9a9"}},
    {18,{"67033657","requestSeed2 positive response.Seed=3657"}},
    {19,{"6704","requestSeed2 positive response.key=c9a9"}},
    {20,{"7f2712","sub-functionNotSupported"}},
    {21,{"7f2713","incorrectMessageLengthOrInvalidFormat"}},
    {22,{"7f2722","conditionsNotCorrect"}},
    {23,{"7f2724","requestSequenceError"}},
    {24,{"7f2731","requestOutOfRange"}},
    {25,{"7f2735","invalidKey"}},
    {26,{"7f2736","exceededNumberOfAttempts"}},
    {27,{"7f2737","requiredTimeDelayNotExpired"}},

    //28
    {28,{"6800","enableRxAndTx positive response"}},
    {29,{"6801","enableRxAndDisableTx positive response"}},
    {30,{"6802","disableRxAndEnableTx positive response"}},
    {31,{"6803","disableRxAndTx positive response"}},
    {32,{"6804","enableRxAndDisableTxWithEnhancedAddressInformation positive response"}},
    {33,{"6805","enableRxAndTxWithEnhancedAddressInformation positive response"}},
    {34,{"7f2812","sub-functionNotSupported"}},
    {35,{"7f2813","incorrectMessageLengthOrInvalidFormat"}},
    {36,{"7f2822","conditionsNotCorrect"}},
    {37,{"7f2831","requestOutOfRange"}},

    //3e
    {38,{"7e00","TesterPresent positive response"}},
    {39,{"7f3e12","sub-functionNotSupported"}},
    {40,{"7f3e13","incorrectMessageLengthOrInvalidFormat"}},

    //83
    {41,{"c3010a","readExtendedTimingParameterSet positive response,time=10"}},
    {42,{"c302","setTimingParametersToDefaultValues positive response"}},
    {43,{"c3030a","readCurrentlyActiveTimingParameters positive response,time=10"}},
    {44,{"c304","setTimingParametersToGivenValues positive response"}},
    {45,{"7f8312","sub-functionNotSupported"}},
    {46,{"7f8313","incorrectMessageLengthOrInvalidFormat"}},
    {47,{"7f8322","conditionsNotCorrect"}},
    {48,{"7f8331","requestOutOfRange"}},

};

const QMultiMap<QString,QPair<QString,QString>> ResponseMappingModel::m_mapping
{
    {"1001",m_responseList.value(0)},
    {"1001",m_responseList.value(4)},
    {"1001",m_responseList.value(5)},
    {"1001",m_responseList.value(6)},

    {"1002",m_responseList.value(1)},
    {"1002",m_responseList.value(4)},
    {"1002",m_responseList.value(5)},
    {"1002",m_responseList.value(6)},

    {"1003",m_responseList.value(2)},
    {"1003",m_responseList.value(4)},
    {"1003",m_responseList.value(5)},
    {"1003",m_responseList.value(6)},
    //11
    {"1101",m_responseList.value(7)},
    {"1101",m_responseList.value(12)},
    {"1101",m_responseList.value(13)},
    {"1101",m_responseList.value(14)},
    {"1101",m_responseList.value(15)},

    {"1102",m_responseList.value(8)},
    {"1102",m_responseList.value(12)},
    {"1102",m_responseList.value(13)},
    {"1102",m_responseList.value(14)},
    {"1102",m_responseList.value(15)},

    {"1103",m_responseList.value(9)},
    {"1103",m_responseList.value(12)},
    {"1103",m_responseList.value(13)},
    {"1103",m_responseList.value(14)},
    {"1103",m_responseList.value(15)},

    {"1104",m_responseList.value(10)},
    {"1104",m_responseList.value(12)},
    {"1104",m_responseList.value(13)},
    {"1104",m_responseList.value(14)},
    {"1104",m_responseList.value(15)},

    {"1105",m_responseList.value(11)},
    {"1105",m_responseList.value(12)},
    {"1105",m_responseList.value(13)},
    {"1105",m_responseList.value(14)},
    {"1105",m_responseList.value(15)},

    //27
    {"2701",m_responseList.value(16)},
    {"2701",m_responseList.value(20)},
    {"2701",m_responseList.value(21)},
    {"2701",m_responseList.value(22)},
    {"2701",m_responseList.value(23)},
    {"2701",m_responseList.value(24)},
    {"2701",m_responseList.value(25)},
    {"2701",m_responseList.value(26)},
    {"2701",m_responseList.value(27)},

    {"2702",m_responseList.value(17)},
    {"2702",m_responseList.value(20)},
    {"2702",m_responseList.value(21)},
    {"2702",m_responseList.value(22)},
    {"2702",m_responseList.value(23)},
    {"2702",m_responseList.value(24)},
    {"2702",m_responseList.value(25)},
    {"2702",m_responseList.value(26)},
    {"2702",m_responseList.value(27)},

    {"2703",m_responseList.value(18)},
    {"2703",m_responseList.value(20)},
    {"2703",m_responseList.value(21)},
    {"2703",m_responseList.value(22)},
    {"2703",m_responseList.value(23)},
    {"2703",m_responseList.value(24)},
    {"2703",m_responseList.value(25)},
    {"2703",m_responseList.value(26)},
    {"2703",m_responseList.value(27)},

    {"2704",m_responseList.value(19)},
    {"2704",m_responseList.value(20)},
    {"2704",m_responseList.value(21)},
    {"2704",m_responseList.value(22)},
    {"2704",m_responseList.value(23)},
    {"2704",m_responseList.value(24)},
    {"2704",m_responseList.value(25)},
    {"2704",m_responseList.value(26)},
    {"2704",m_responseList.value(27)},

    //28
    {"280001",m_responseList.value(28)},
    {"280001",m_responseList.value(34)},
    {"280001",m_responseList.value(35)},
    {"280001",m_responseList.value(36)},
    {"280001",m_responseList.value(37)},

    {"280101",m_responseList.value(29)},
    {"280101",m_responseList.value(34)},
    {"280101",m_responseList.value(35)},
    {"280101",m_responseList.value(36)},
    {"280101",m_responseList.value(37)},

    {"280201",m_responseList.value(30)},
    {"280201",m_responseList.value(34)},
    {"280201",m_responseList.value(35)},
    {"280201",m_responseList.value(36)},
    {"280201",m_responseList.value(37)},

    {"280301",m_responseList.value(31)},
    {"280301",m_responseList.value(34)},
    {"280301",m_responseList.value(35)},
    {"280301",m_responseList.value(36)},
    {"280301",m_responseList.value(37)},

    {"280401",m_responseList.value(32)},
    {"280401",m_responseList.value(34)},
    {"280401",m_responseList.value(35)},
    {"280401",m_responseList.value(36)},
    {"280401",m_responseList.value(37)},

    {"280501",m_responseList.value(33)},
    {"280501",m_responseList.value(34)},
    {"280501",m_responseList.value(35)},
    {"280501",m_responseList.value(36)},
    {"280501",m_responseList.value(37)},

    {"280002",m_responseList.value(28)},
    {"280002",m_responseList.value(34)},
    {"280002",m_responseList.value(35)},
    {"280002",m_responseList.value(36)},
    {"280002",m_responseList.value(37)},

    {"280102",m_responseList.value(29)},
    {"280102",m_responseList.value(34)},
    {"280102",m_responseList.value(35)},
    {"280102",m_responseList.value(36)},
    {"280102",m_responseList.value(37)},

    {"280202",m_responseList.value(30)},
    {"280202",m_responseList.value(34)},
    {"280202",m_responseList.value(35)},
    {"280202",m_responseList.value(36)},
    {"280202",m_responseList.value(37)},

    {"280302",m_responseList.value(31)},
    {"280302",m_responseList.value(34)},
    {"280302",m_responseList.value(35)},
    {"280302",m_responseList.value(36)},
    {"280302",m_responseList.value(37)},

    {"280402",m_responseList.value(32)},
    {"280402",m_responseList.value(34)},
    {"280402",m_responseList.value(35)},
    {"280402",m_responseList.value(36)},
    {"280402",m_responseList.value(37)},

    {"280502",m_responseList.value(33)},
    {"280502",m_responseList.value(34)},
    {"280502",m_responseList.value(35)},
    {"280502",m_responseList.value(36)},
    {"280502",m_responseList.value(37)},

    {"280003",m_responseList.value(28)},
    {"280003",m_responseList.value(34)},
    {"280003",m_responseList.value(35)},
    {"280003",m_responseList.value(36)},
    {"280003",m_responseList.value(37)},

    {"280103",m_responseList.value(29)},
    {"280103",m_responseList.value(34)},
    {"280103",m_responseList.value(35)},
    {"280103",m_responseList.value(36)},
    {"280103",m_responseList.value(37)},

    {"280203",m_responseList.value(30)},
    {"280203",m_responseList.value(34)},
    {"280203",m_responseList.value(35)},
    {"280203",m_responseList.value(36)},
    {"280203",m_responseList.value(37)},

    {"280303",m_responseList.value(31)},
    {"280303",m_responseList.value(34)},
    {"280303",m_responseList.value(35)},
    {"280303",m_responseList.value(36)},
    {"280303",m_responseList.value(37)},

    {"280403",m_responseList.value(32)},
    {"280403",m_responseList.value(34)},
    {"280403",m_responseList.value(35)},
    {"280403",m_responseList.value(36)},
    {"280403",m_responseList.value(37)},

    {"280503",m_responseList.value(33)},
    {"280503",m_responseList.value(34)},
    {"280503",m_responseList.value(35)},
    {"280503",m_responseList.value(36)},
    {"280503",m_responseList.value(37)},

    //3e
    {"3e00",m_responseList.value(38)},
    {"3e00",m_responseList.value(39)},
    {"3e00",m_responseList.value(40)},
    {"3e80",m_responseList.value(39)},
    {"3e80",m_responseList.value(40)},

    //83
    {"8301",m_responseList.value(41)},
    {"8301",m_responseList.value(45)},
    {"8301",m_responseList.value(46)},
    {"8301",m_responseList.value(47)},
    {"8301",m_responseList.value(48)},

    {"8302",m_responseList.value(42)},
    {"8302",m_responseList.value(45)},
    {"8302",m_responseList.value(46)},
    {"8302",m_responseList.value(47)},
    {"8302",m_responseList.value(48)},

    {"8303",m_responseList.value(43)},
    {"8303",m_responseList.value(45)},
    {"8303",m_responseList.value(46)},
    {"8303",m_responseList.value(47)},
    {"8303",m_responseList.value(48)},

    {"8304",m_responseList.value(44)},
    {"8304",m_responseList.value(45)},
    {"8304",m_responseList.value(46)},
    {"8304",m_responseList.value(47)},
    {"8304",m_responseList.value(48)},
};

ResponseMappingModel::ResponseMappingModel(QObject *parent):
    QAbstractTableModel{parent}
{
}

int ResponseMappingModel::rowCount(const QModelIndex &parent) const
{
    Q_UNUSED(parent);
    return m_mappingResultList.count();
}

int ResponseMappingModel::columnCount(const QModelIndex &parent) const
{
    Q_UNUSED(parent);
    return m_columnCount;
}

QVariant ResponseMappingModel::data(const QModelIndex &index, int role) const
{
    if(!index.isValid())
    {
        return QVariant{};
    }
    auto row{index.row()};
    auto column{index.column()};
    if(role==Qt::DisplayRole)
    {
        auto tmp{m_mappingResultList.cbegin()+row};
        if(column==(int)TableColumn::Value)
        {
            return tmp->first;
        }
        else
        {
            return tmp->second;
        }
    }
    return QVariant{};
}

QVariant ResponseMappingModel::headerData(int section, Qt::Orientation orientation, int role) const
{
    if(Qt::DisplayRole!=role)
    {
        return QVariant{};
    }
    if(Qt::Horizontal==orientation)
    {
        switch ((TableColumn)section)
        {
        case TableColumn::Value:
        {
            return tr("Value");
            break;
        }
        case TableColumn::Description:
        {
            return tr("Description");
            break;
        }
        }
    }
    return QVariant{};
}

bool ResponseMappingModel::removeRows(int position, int rows, const QModelIndex &index)
{
//    beginRemoveRows(index,position,position+rows-1);
//    for(auto row{0};row<rows;++row)
//    {
//        m_sysVarList->removeAt(position+row);
//    }
//    updateFilteredList();
//    endRemoveRows();
//    updataPythonSrc();
    return true;
}

Qt::ItemFlags ResponseMappingModel::flags(const QModelIndex &index) const
{
    if(!index.isValid())
    {
        return Qt::ItemIsEnabled;
    }
    return QAbstractTableModel::flags(index)&(~Qt::ItemIsEditable);
}

bool ResponseMappingModel::appendRow(const QPair<QString, QString> &newPair)
{
//    emit AppSingleton<BsCore>::instance().sigSysVarUpdated();
//    beginInsertRows(QModelIndex{},m_sysVarList->length(),m_sysVarList->length());
//    m_sysVarList->append(variable);
//    updateFilteredList();
//    endInsertRows();
//    updataPythonSrc();
//    return insertRows(m_sysVarList->length(),1,QModelIndex{});
    //m_mapping.insert(newPair.first,newPair.second);
    return true;
}

QPair<QString, QString> ResponseMappingModel::getData(const QModelIndex &index)
{
    auto dataIterator(m_mappingResultList.cbegin()+index.row());
    return qMakePair<QString,QString>(dataIterator->first,dataIterator->second);
}

void ResponseMappingModel::setRequestDataItem(const QTableWidgetItem * requestDataItem)
{
    m_requestDataItem=requestDataItem;
    beginResetModel();
    m_mappingResultList=m_mapping.values(m_requestDataItem->text());
    endResetModel();
    sabug<<"m_requestDataItem->text():"<<m_requestDataItem->text();
}

//void ResponseMappingModel::initMapping()
//{
//    m_mapping.insert("1001",m_responseList.value(0));
//    m_mapping.insert("1001",m_responseList.value(4));
//    m_mapping.insert("1001",m_responseList.value(5));
//    m_mapping.insert("1001",m_responseList.value(6));

//    m_mapping.insert("1002",m_responseList.value(1));
//    m_mapping.insert("1002",m_responseList.value(4));
//    m_mapping.insert("1002",m_responseList.value(5));
//    m_mapping.insert("1002",m_responseList.value(6));

//    m_mapping.insert("1003",m_responseList.value(2));
//    m_mapping.insert("1003",m_responseList.value(4));
//    m_mapping.insert("1003",m_responseList.value(5));
//    m_mapping.insert("1003",m_responseList.value(6));
//}

