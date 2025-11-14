#ifndef XCOMMDEFINE_H
#define XCOMMDEFINE_H

#include <QString>
#include <QMap>



#define LIN_VER_2_0                 0x20
#define LIN_VER_1_3                 0x13

#define PROTOCOL_ID_MASK        	0xF8
#define PROTOCOL_ID_CAN_MASK 		0x78
#define COMMAND_MASK		 		0x04
#define TXRX_MASK					0x02
#define TIMESTAMP_MASK				0x01

#define LIN_CHECKSUM_LEN            1
#define COMPLETE_CODE_LEN			1
#define TIME_STAMP_LEN			 	2
#define MSG_END_STR_LEN				2

#define DIRECTION_RX 				0
#define DIRECTION_TX 				1

#define IS_BIT_SET(data, bit)		(((data)>>(bit))&0x1)
#define SET_BIT(data, bit) 			(data) = (data)|(1<<(bit))
#define CLEAR_BIT(data, bit) 		(data) = (data)&(~(1<<(bit)))

#define EXTENTED_ID_BIT             31
#define EXTENTED_ID_MASK            0x7FFFFFFFUL
#define IS_EXTENDED(id)             ((id & 0x1FFFF800U)?1:0)  //((id > 0x7FF)?1:0)

#define ARRAY_SIZE(x)               sizeof((x))/sizeof((x)[0])

#define MAX_FRAMELEN_CANSTD         8
#define MAX_FRAMELEN_CANFD          64


#define infNamesSize                10

class XCD_CONSTANTS {
public:
    static const char* const infNames[];
    static int getBusIndex(QString BusName);
    static bool isRootNode(QString BusName);
};

enum {
    DB_TYPE_DBC                     = 0,
    DB_TYPE_FIBEX,
    DB_TYPE_LIN,
    DB_TYPE_OTHER
};

#endif // XCOMMDEFINE_H
