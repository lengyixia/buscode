#ifndef ECUTYPES_H
#define ECUTYPES_H
/// @date: 2023.08.30 change by name
/// @brief:
//#include <QtGlobal>

typedef signed char sint8;
typedef signed short sint16;
typedef signed int sint32;
typedef unsigned char uint8;
typedef unsigned short uint16;
typedef unsigned int uint32;
//typedef unsigned char bool;

typedef uint8 Com_PduGroupIdType;
typedef uint16 Com_SignalIdType;
typedef uint8 Com_SignalGroupIdType;
typedef uint16 Com_BitPositionType;

typedef uint16 PduIdType;
typedef uint16 PduLengthType;

typedef enum {
    COM_RECEIVE,
    COM_SEND
} Com_IPduDirection;

typedef enum {
    COM_SIGNAL_TYPE_BOOLEAN,
    COM_SIGNAL_TYPE_UINT8,
    COM_SIGNAL_TYPE_UINT16,
    COM_SIGNAL_TYPE_UINT32,
    COM_SIGNAL_TYPE_UINT8_N,
    COM_SIGNAL_TYPE_UINT8_DYN,
    COM_SIGNAL_TYPE_SINT8,
    COM_SIGNAL_TYPE_SINT16,
    COM_SIGNAL_TYPE_SINT32
} Com_SignalType;

#define COM_SIGNALTYPE_UNSIGNED  FALSE
#define COM_SIGNALTYPE_SIGNED    TRUE

typedef enum {
    COM_BIG_ENDIAN,
    COM_LITTLE_ENDIAN,
    COM_OPAQUE
} ComEndianess_type;

#define SignalTypeToSize(type,length) \
    (type == COM_SIGNAL_TYPE_UINT8   ? sizeof(uint8) : \
    type == COM_SIGNAL_TYPE_UINT16  ? sizeof(uint16) : \
    type == COM_SIGNAL_TYPE_UINT32  ? sizeof(uint32) : \
    type == COM_SIGNAL_TYPE_UINT8_N  ? sizeof(uint8) * length : \
    type == COM_SIGNAL_TYPE_SINT8   ? sizeof(sint8) : \
    type == COM_SIGNAL_TYPE_SINT16  ? sizeof(sint16) : \
    type == COM_SIGNAL_TYPE_SINT32  ? sizeof(sint32) : sizeof(boolean))

#define SignalTypeSignedness(type) \
        (( (type == COM_SIGNAL_TYPE_SINT8) || (type == COM_SIGNAL_TYPE_SINT16) || (type == COM_SIGNAL_TYPE_SINT32) ) ? \
                COM_SIGNALTYPE_SIGNED : COM_SIGNALTYPE_UNSIGNED)

struct ComSignalBase_type {
    char name[64];

    /** Starting position (bit) of the signal within the IPDU.
     * Range 0 to 63.
     */
    const Com_BitPositionType ComBitPosition;

    /** The size of the signal in bits.
     * Range 0 to 64.
     */
    const uint8 ComBitSize;

    /** Identifier for the group signal.
     * Should be the same value as the index in the COM group signal array.
     */
    const uint16 ComHandleId;

    /** Identifier for the RTE group signal.
     */
    const uint16 RteHandleId;

    /** Defines the endianess of the signal's network representation. */
    const ComEndianess_type ComSignalEndianess;

    /** Value used to initialize this signal. */
    const double ComSignalInitValue;

    /** Defines the type of the signal. */
    const Com_SignalType ComSignalType;

    const double ComSignalFactor;

    const double ComSignalOffset;

    /** Marks the end of list for the configuration array. */
    const uint8 Com_Arc_EOL;
};

/** Configuration structure for group signals */
typedef ComSignalBase_type ComGroupSignal_type;

/** Configuration structure for signals and signal groups. */
typedef struct {
    char name[64];

    /** Starting position (bit) of the signal within the IPDU.
     * Range 0 to 63.
     */
    const Com_BitPositionType ComBitPosition;

    /** The size of the signal in bits.
     * Range 0 to 64.
     */
    const uint8 ComBitSize;

    /** Identifier for the group signal.
     * Should be the same value as the index in the COM group signal array.
     */
    const uint16 ComHandleId;

    /** Identifier for the RTE group signal.
     */
    const uint16 RteHandleId;

    /** Defines the endianess of the signal's network representation. */
    const ComEndianess_type ComSignalEndianess;

    /** Value used to initialize this signal. */
    const double ComSignalInitValue;

    /** Defines the type of the signal. */
    const Com_SignalType ComSignalType;

    const double ComSignalFactor;

    const double ComSignalOffset;

    /** Marks the end of list for the configuration array. */
    const uint8 Com_Arc_EOL;

    /** First timeout period for deadline monitoring. */
    const uint32 ComFirstTimeoutFactor;

    /** Timeout period for deadline monitoring. */
    const uint32 ComTimeoutFactor;

    /** The bit position in the PDU for this signal's update bit.
     * Range 0 to 2031.
     * Only applicable if an update bit is used. NULL otherwise.
     */
    const Com_BitPositionType ComUpdateBitPosition;

    /** Marks if this signal uses an update bit.
     * Should be set to one if an update bit is used.
     */
    const uint8 ComSignalArcUseUpdateBit;

    /** Marks if this signal is a signal group.
     * Should be set to 1 if the signal is a signal group.
     */
    const uint8 Com_Arc_IsSignalGroup;

    /** Array of group signals.
     * Only applicable if this signal is a signal group.
     */
    const ComGroupSignal_type * const *ComGroupSignal;

    /* IPDU id of the IPDU that this signal belongs to.
     * This is initialized by Com_Init() and should not be configured.
     */
    const uint16 ComFrameHandleId;
} ComSignal_type;

typedef enum {
    FR_CHANNEL_A = 0,
    FR_CHANNEL_B,
    FR_CHANNEL_AB
} ComFrChannelType;

/** Definition of Rx FlexRay Frame */
typedef struct {
    char name[64];
    const uint16            ComHandleId;
    ComEndianess_type       ComByteOrder;                 /* Byte Order used */
    uint16                  ComSlotId;                    /* Slot Id in which this Frame is Tx */
    uint8                   ComBaseCycle;                 /* Base cycle used to transmit the frame */
    uint8                   ComCycleRepetition;           /* Flexray repetition cycle */
    uint16                  ComNumberPdusInFrame;         /* Number of IPdus part of a frame */
    uint8                   ComLSduLength;                /* Total length of the Frame */
    ComFrChannelType        ComChannel;                   /* Kind of channel on which this frame is transmitted A, B or AB */
    const ComSignal_type * const *ComSignalRef;
    const uint8             Com_Arc_EOL;                  /* Marks the end of list for the configuration array. */
} ComFrFrame_type;

typedef struct {
    /** Identifier for the group signal
     */
    const uint8 ComIsGroupSignal;
    /** Identifier for the signal
     */
    const uint16 ComHandleId;

    const uint16 ComSignalGroupId;
} RteComSignalIdMap_type;

/** Top-level configuration container for COM. Exists once per configuration. */
typedef struct {
    /** Signal definitions */
    const ComSignal_type *ComSignal;

    /** Group signal definitions */
    const ComGroupSignal_type *ComGroupSignal;

    /** FlexRay frame definitions */
    const ComFrFrame_type *ComFrFrame;

    const RteComSignalIdMap_type *RteComSignalIdMap;
} Com_ConfigType;

typedef struct {
    uint32 Com_Arc_DeadlineCounter;
    uint8 ComSignalTimeouted;
    //uint8 ComSignalUpdated;
} Com_Arc_Signal_type;

typedef struct {
    Com_Arc_Signal_type *ComSignal;
} Com_Arc_Config_type;

//#define TESTBIT(source,bit)	( *( (uint8 *)source  + (bit / 8) ) &  (uint8)(1u << (bit % 8)) )
//#define SETBIT(dest,bit)      ( *( (uint8 *)dest    + (bit / 8) ) |= (uint8)(1u << (bit % 8)) )
//#define CLEARBIT(dest,bit)	( *( (uint8 *)dest    + (bit / 8) ) &= (uint8)~(uint8)(1u << (bit % 8)) )

#define SETBIT(dest,bit)	( *( reinterpret_cast<uint8 *>(dest)    + (bit / 8) ) |= static_cast<uint8>(1u << (bit % 8)) )
#define CLEARBIT(dest,bit)	( *( reinterpret_cast<uint8 *>(dest)    + (bit / 8) ) &= static_cast<uint8>(~static_cast<uint8>(1u << (bit % 8))) )
#define TESTBIT(source,bit)	( *( reinterpret_cast<const uint8 *>(source)  + (bit / 8) ) &  static_cast<uint8>(1u << (bit % 8)) )

#define RTE_GET_Signal(RteSignalId) \
    ComConfig.RteComSignalIdMap[RteSignalId].ComIsGroupSignal \
    ? reinterpret_cast<const ComSignalBase_type *>(&ComConfig.ComGroupSignal[ComConfig.RteComSignalIdMap[RteSignalId].ComHandleId]) \
    : reinterpret_cast<const ComSignalBase_type *>(&ComConfig.ComSignal[ComConfig.RteComSignalIdMap[RteSignalId].ComHandleId])

#define GET_Signal(SignalId) \
    (&ComConfig.ComSignal[SignalId])

#define GET_FrFrame(FrFrameId) \
    (&ComConfig.ComFrFrame[FrFrameId])

#define GET_GroupSignal(GroupSignalId) \
    (&ComConfig.ComGroupSignal[GroupSignalId])

#define GET_RteComSignalMap(RteSignalId) \
    (&ComConfig.RteComSignalIdMap[RteSignalId])

#define GET_ArcSignal(SignalId) \
    (&Com_Arc_Config.ComSignal[SignalId])

#define GET_FrFrameByCycle(id, cycle) \
    ComFrFrameIdMap[id]?ComFrFrameIdMap[id][cycle]:nullptr


#endif // ECUTYPES_H
