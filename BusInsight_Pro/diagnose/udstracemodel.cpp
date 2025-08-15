#include "udstracemodel.h"
#include "qdebug.h"
#include "bscore.h"
#include "appsingleton.h"

QMap<int,QString> wizbusResultMap={
    {0,"SUCCESS"},
    {-1,"NO_PORT_FOUND"},
    {-2,"PORT_NOT_OPEN"},
    {-3,"NO_DEVICE_FOUND"},
    {-4,"IENGINE_CONNECT_FAIL"},
    {-5,"NO_MESSAGE_RECIEVED"},
    {-6,"DEVICE_NOT_SUPORT"},
    {-7,"LAUCH_IENGINE_FAIL"},
    {-8,"INIT_SPDLOG_FAIL"},
    {-9,"NOT_ENOUGH_MSG_RECV_IN_TIME"},
    {-100,"ERR_OPERATE_NOT_MATCH_PROTOCOL"},
    {-101,"ERR_FUNCTION_WRONG_PARAMIT"},
    {-102,"ERR_NO_ENOUGH_SPACE"},
    {-103,"ERR_NO_ENOUGH_MEMORY"},
    {-104,"ERR_DEVICE_RESPONSE_TIMEOUT"},
    {-105,"ERR_DEVICE_EXEC_COMMAND_FAIL"},
    {-106,"ERR_DEVICE_RESPONSE_INVALID"},
    {-107,"ERR_PARA_NOT_CONFIGURED"},
    {-108,"ERR_INVALID_HANDLE"},
    {-109,"ERR_TOO_MANY_HANDLE_CREATED"},
    {-110,"ERR_TOO_MANY_FR_MSG"},
    {-111,"ERR_BLF_CREATE_FAIL"},
    {-112,"ERR_BLF_FRAME_TYPE"},
    {-113,"ERR_BLF_WRITE_FRAME"},
    {-114,"ERR_COMPRESSION_FAILED"},
    {-115,"ERR_DATA_DETRYPT_ERROR"},
    {-116,"ERR_INDEX_NOT_SUPPORT"},
    {-120,"NAME_NOT_FOUND_IN_DATABASE"},
    {-121,"LOAD_DLL_ERROR"},
    {-122,"GET_DLL_FUNC_ERROR"},
    {-123,"OPEN_DATABASE_FILE_FAIL"},
    {-124,"DATABASE_NOT_LOADED"},
    {-125,"WRITE_FILE_FAIL"},
    {-126,"DATABASE_PARSE_FAIL"},
    {-127,"VALUE_OVER_RANGE"},
    {-128,"DATABASE_ALREADY_LOADED"},
    {-129,"SIGNAL_NAME_NOT_FOUND"},
    {-201,"SCHEDULE_NOT_FOUND"},
    {-202,"SCHEDULE_IS_EMPTY"},
    {-301,"FRAME_E2E_OPTION_NOT_CONFIG"},
    {-302,"FRAME_E2ESIG_NAME_NOT_FOUND"},
    {-303,"FIND_SIGS_TO_CAL_FAIL"},
    {-304,"FRAME_ROLLSIG_NAME_NOT_FOUND"},
    {0x01,"WB_FAIL"},
    {0x02,"WB_FRAME_LEN_TOO_LONG"},
    {0x03,"WB_FRAME_LEN_TOO_SMALL"},
    {0x05,"WB_FRAME_WRONG_FORMAT"},
    {0x06,"WB_FRAME_WRONG_SEQ_NUM"},
    {0x07,"WB_FRAME_WRONG_PRO_VER"},
    {0x08,"WB_FRAME_WRONG_PRO_ID"},
    {0x09,"GET_MSG_128_NULL"},
    {0x0A,"GET_MSG_512_NULL"},
    {0x0B,"GET_MSG_4096_NULL"},
    {0x0C,"GET_MSG_CFG_NULL"},
    {0x0D,"WB_QUEUE_FULL"},
    {0x0E,"HOST_TX_QUEUE_FULL"},
    {0x0F,"HOST_RX_QUEUE_FULL"},
    {0x10,"WB_HOST_TX_SW_BUF_FULL"},
    {0x11,"MSG_WRONG_BUF_TYPE"},
    {0x12,"MSG_WRONG_OFFSET"},
    {0x13,"APP_MEM_PUT_PTR_NULL"},
    {0x14,"APP_MEM_PUT_WRONG_SIZE"},
    {0x15,"CHANNEL_USB_IS_DISABLE"},
    {0x16,"CHANNEL_LWIP_IS_DISABLE"},
    {0x17,"PARAM_PTR_NULL"},
    {0x18,"USER_CONFIG_SIZE_TOO_BIG"},
    {0x19,"CAN_TX_FIFO_NO_ROOM"},
    {0x1A,"CAN_TX_AFTER_QUEUE_FULL"},
    {0x1B,"CAN_SEND_FIFO_FAIL"},
    {0x1C,"CAN_WRONG_LEN"},
    {0x1D,"CAN_WRONG_CAN_ID"},
    {0x1E,"CAN_TX_AFTER_QUEUE_GET_MSG_NULL"},
    {0x1F,"CAN_SEND_HOST_TX_DATA_QUEUE_ERR"},
    {0x20,"CAN_WRONG_BAUDRATE_ERROR"},
    {0x21,"CAN_WRONG_SAMPLEPOINT_ERROR"},
    {0x22,"CAN_ACK_ERR"},
    {0x23,"CAN_BIT0_ERR"},
    {0x24,"CAN_STUFF_ERR"},
    {0x25,"CAN_FORM_ERR"},
    {0x26,"CAN_CRC_ERR"}
};

UdsTraceModel::UdsTraceModel(QObject *parent)
    : QAbstractTableModel(parent)
{
    headName<<tr("Time")<<tr("Type")<<tr("Result")<<tr("Data");

}

QVariant UdsTraceModel::headerData(int section, Qt::Orientation orientation, int role) const
{
    // FIXME: Implement me!
    if(orientation==Qt::Horizontal)
    {
        switch (role) {
        case Qt::DisplayRole:
            return headName.at(section);

            break;
        default:
            break;
        }
    }else {
        return QString::number(section + 1);
    }

    return QVariant();
}

int UdsTraceModel::rowCount(const QModelIndex &) const
{
    return modelData.size();
}

int UdsTraceModel::columnCount(const QModelIndex &) const
{
    return headName.size();
}

QVariant UdsTraceModel::data(const QModelIndex &index, int role) const
{
    if (!index.isValid())
        return QVariant();

    int row=index.row();
    int colunm=index.column();
    switch (role) {
    case Qt::DisplayRole:
    {
        switch (colunm) {
        case Time:
            return modelData.at(row)->time;

            break;
        case Type:
            return modelData.at(row)->type?"Response":"Request";

            break;
        case Result:
            return "("+QString::number(modelData.at(row)->ret)+")"+parseWizbusLibResult(modelData.at(row)->ret);

            break;
        case Data:
            return modelData.at(row)->data.toHex(' ');

            break;
        default:
            break;
        }

    }

        break;
    default:
        break;
    }
    return QVariant();
}

void UdsTraceModel::repaintPage()
{
    beginResetModel();
    endResetModel();
}

void UdsTraceModel::appendData(const pUTD &&data)
{
    BsCore &bsCore = AppSingleton<BsCore>::instance();
    bsCore.eventUdsDataOperation("csvLogModule",BsCore::eUds, QVariant::fromValue(data.get()));

    beginResetModel();
    if(modelData.size()>10000)
        modelData.removeFirst();
    modelData.append(data);
    endResetModel();
}

void UdsTraceModel::clearData()
{
    beginResetModel();
    modelData.clear();
    endResetModel();
}

QString UdsTraceModel::parseWizbusLibResult(int result)
{
    if(wizbusResultMap.contains(result))
        return wizbusResultMap[result];
    ErrCode errCode;
    errCode.errCodeRaw=result;
    if(wizbusResultMap.contains(errCode.errCode.codeNumber))
        return wizbusResultMap[errCode.errCode.codeNumber];
    return "Unknow";
}
