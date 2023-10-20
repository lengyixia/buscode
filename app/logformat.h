#ifndef CANOELOGFORMAT_H
#define CANOELOGFORMAT_H
/// @date: 2023.08.30 change by name
/// @brief:
enum FR_ASC_FRAME_FLAG {
    FLAG_NULL_FRAME             = 0x000001,
    FLAG_DATA_VALID             = 0x000002,
    FLAG_SYNC_BIT               = 0x000004,
    FLAG_STARTUP                = 0x000008,
    FLAG_PAYLOAD_PREAMBLE       = 0x000010,
    FLAG_RESERVED_BIT           = 0x000020,
    FLAG_ASYNC_MONITORING       = 0x008000,
    FLAG_PDU_EVENT              = 0x010000,
    FLAG_PDU_VALID              = 0x020000,
    FLAG_RAW_FRAME              = 0x080000,
    FLAG_DYNAMIC_SEGMENT        = 0x100000,
    FLAG_SEPARATE_LOGGING       = 0x200000,
    FLAG_PDU_WITH_UPDATE_BIT    = 0x400000
};

enum FR_ASC_LOG_HEADER_INDEX {
    FR_ASC_LOG_TIMESTAMP        = 0,
    FR_ASC_LOG_BUS_TYPE,
    FR_ASC_LOG_EVENT_TYPE,
    FR_ASC_LOG_CLUSTER_NR,
    FR_ASC_LOG_CLIENT_ID,
    FR_ASC_LOG_CHANNEL_NR,
    FR_ASC_LOG_CHANNEL_MASK     // 0:reserved or invalid 1:A 2:B 3:A and B
};

enum FR_ASC_LOG_MESSAGE_EVENT_INDEX {
    FR_ASC_LOG_SLOT_ID          = FR_ASC_LOG_CHANNEL_MASK + 1,
    FR_ASC_LOG_CYCLE_NO,
    FR_ASC_LOG_DIRECTION,
    FR_ASC_LOG_APP_PARAM,       // reserved 0
    FR_ASC_LOG_FLAGS,           // define by FR_ASC_FRAME_FLAG
    FR_ASC_LOG_CC_TYPE,
    FR_ASC_LOG_CC_DATA,
    FR_ASC_LOG_HEADER_CRC,
    FR_ASC_LOG_NAME,
    FR_ASC_LOG_PAYLOAD_LENGTH,
    FR_ASC_LOG_BUFFER_LENGTH,
    FR_ASC_LOG_DATA_N           // N = buffer length

    //follow 4 elements actually index controlled by N
    //FR_ASC_LOG_FRAME_CRC
    //FR_ASC_LOG_SPY_FLAG
    //FR_ASC_LOG_FRAME_LENGTH_NS
    //FR_ASC_LOG_PDU_OFFSET     // for PDUs only
};

enum FR_EVENT_TYPE {
    FR_EVENT_MESSAGE,
    FR_EVENT_PDU
};

#endif // CANOELOGFORMAT_H
