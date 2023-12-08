#ifndef XCOMMTYPE_H
#define XCOMMTYPE_H

#include <QString>
#include <QPair>
/// @date: 2023.08.30 change by name
/// @brief:
typedef QPair<int, QString> IntStringPair;
typedef QList<IntStringPair> IntStringPairList;

enum class ItemType {
    ROOT                    = 0,
    REAL,
    NODE_START,
    NODE_CAN                = ItemType::NODE_START,
    NODE_LIN,
    NODE_FLEXRAY,
	NODE_END                = ItemType::NODE_FLEXRAY,
    CAPL,
    IGB_START,
    IGB_CAN                 = ItemType::IGB_START,
    IGB_LIN,
	IGB_FlEXYRAY,
    IGB_END                 = ItemType::IGB_FlEXYRAY,

    REPLAY,
    DIAGNOSTIC,
    PANEL,
    SCHEDULETABLE,
    NULLITEM
};

enum UDSTPType {
    UDSOverCan,
    UDSOverLIN,
    UDSOverIP,
    UDSInvalid
};

enum UdsSendThreadState {
    RUNNING,
    STOPPED,
    STATE_INVALID
};

#define IS_ITEM_RNODE(x)        (((x) == ItemType::REAL))
#define IS_ITEM_VNODE(x)        (((x) >= ItemType::NODE_START) && ((x) <= ItemType::NODE_END))
#define IS_ITEM_IGB(x)          (((x) >= ItemType::IGB_START) && ((x) <= ItemType::IGB_END))
#define IS_ITEM_REPLAY(x)       ((x) == ItemType::REPLAY)
#define IS_ITEM_DIGNOSTIC(x)    ((x) == ItemType::DIAGNOSTIC)

enum MdiWindowType {
    eMWT_INVALID            = -1,
    eMWT_TRACE,
    eMWT_DATA,
    eMWT_GRAPHIC,
    eMWT_MAX_NUMBER,
};

enum {
	OPEN_SUCC = 0, 
	OPEN_ERR = 1, 
	CLOSE_SUCC = 2, 
	CLOSE_ERR = 3, 
	DEV_UNKNOWN
};

enum {
    BUS_TYPE_CAN                    = 0,
    BUS_TYPE_LIN,
    BUS_TYPE_FLEXRAY
};

#endif
