#ifndef DOIPADU_H
#define DOIPADU_H
/// @date: 2023.08.30 change by name
/// @brief:
#define DOIP_PORT_TCP_DATA                     13400
#define DOIP_PORT_UDP_DISCOVERY                13400
#define DOIP_PORT_UDP_TEST_EQUIPMENT_REQUEST   0

#define DOIP_GENERIC_HEADER_VERSION            0x02
#define DOIP_GENERIC_HEADER_REV_VERSION        0x02^0xFF
#define DOIP_VIN_LENGTH                        17
#define DOIP_EID_LENGTH                        6
#define DOIP_GID_LENGTH                        6
#include <cstdint>
#include <vector>
#include <string>
#include <algorithm>
#include <iostream>
#include "Debus_Doip_global.h"

typedef std::vector<char> ByteArray;

using namespace std;
void coutVectorData(const std::vector<char>& data,const std::string& head );

template <typename T>
T changeEndian(T& t){
    T t1(t);
    std::reverse((char*)&t1,(char*)&t1+sizeof(T));
    return t1;
}

template<typename T>
void streamArrayBigEndian(ByteArray& arr,T t)
{
   T t1= changeEndian(t);
   arr.insert(arr.end(),(char*)&t1,(char*)&t1+sizeof(T));
}

template<typename T>
void streamArrayLittleEndian(ByteArray& arr,T t)
{
    arr.insert(arr.end(),(char*)&t,(char*)&t+sizeof(T));
}

template <typename T>
void print_vec(const vector<T> &vec)
{
    cout << "printf vector:" << endl;
    typename vector<T>::const_iterator iter = vec.cbegin();
    while (iter != vec.cend()) {
        cout << *iter++ << "\x20";
    }
    cout << endl;
}

enum IpAddressType{
    IpIsV4,
    IpIsV6,
    Neither
};


class DOIPAdu
{
public:
    DOIPAdu();

    enum doip_payload_type {
        DOIP_PT_HEADER_NACK             = 0x0000,
        DOIP_PT_VID_REQ                 = 0x0001,
        DOIP_PT_VID_REQ_WITH_EID        = 0x0002,
        DOIP_PT_VID_REQ_WITH_VIN        = 0x0003,
        DOIP_PT_VID_RSP                 = 0x0004,
        DOIP_PT_VID_ANNOUNCE            = 0x0004,
        DOIP_PT_RA_REQ                  = 0x0005, //路由激活请求
        DOIP_PT_RA_RSP                  = 0x0006, //路由激活回复
        DOIP_PT_ALIVE_CHECK_REQ         = 0x0007,
        DOIP_PT_ALIVE_CHECK_RSP         = 0x0008,
        DOIP_PT_ENTITY_STATUS_REQ       = 0x4001,
        DOIP_PT_ENTITY_STATUS_RSP       = 0x4002,
        DOIP_PT_DIAG_PM_REQ             = 0x4003,
        DOIP_PT_DIAG_PM_RSP             = 0x4004,
        DOIP_PT_DIAG_MESSAGE            = 0x8001,  //诊断请求 或诊断数据响应
        DOIP_PT_DIAG_MESSAGE_PACK       = 0x8002,  //诊断请求肯定响应
        DOIP_PT_DIAG_MESSAGE_NACK       = 0x8003,  //诊断请求否定响应
    };

    struct doip_header {
        uint8_t version;
        uint8_t version_xor;
        uint16_t payload_type;
        uint32_t payload_length;
    };

    enum doip_header_nack_code {
        DOIP_NACK_CODE_INCORRECT_PATTERN_FORMAT = 0x00,
        DOIP_NACK_CODE_UNKNOWN_PAYLOAD_TYPE     = 0x01,
        DOIP_NACK_CODE_MESSAGE_TOO_LARGE        = 0x02,
        DOIP_NACK_CODE_OUT_OF_MEMORY            = 0x03,
        DOIP_NACK_CODE_INVALID_PAYLOAD_LENGTH   = 0x04,
    };

    struct doip_header_nack {
        struct doip_header header;
        uint8_t code;
    };

    struct doip_vid_req {
        struct doip_header header;
    };

    struct doip_vid_req_with_eid {
        struct doip_header header;
        uint8_t eid[6];
    };

    struct doip_vid_req_with_vin {
        struct doip_header header;
        uint8_t vin[17];
    };

    enum doip_vid_further_action {
        DOIP_VID_FA_NO   = 0x00,
        DOIP_VID_FA_RA   = 0x10,
    };

    enum doip_vin_sync_status {
        DOIP_VSS_SYNCHRONIZED = 0x00,
        DOIP_VSS_INCOMPLETE   = 0x10,
    };

    struct doip_vid_rsp {
        struct doip_header header;
        uint8_t  vin[17];
        uint16_t logical_address;
        uint8_t  eid[6];
        uint8_t  gid[6];
        uint8_t  further_action;
    //	uint8_t  vin_sync_status;//optional
    };

    enum doip_ra_type {
        DOIP_RA_TYPE_DEFAULT           = 0x00,
        DOIP_RA_TYPE_WWH_OBD           = 0x01,
        DOIP_RA_TYPE_CENTRAL_SECURITY  = 0xE0,
    };

    struct doip_ra_req {
        struct doip_header header;
        uint16_t sa;
        uint8_t  type;
        uint8_t  res[4];
    //	uint8_t  res2[4];//optional
    };

    enum doip_ra_rsp_code {
        DOIP_RA_RC_UNKNOWN_SA          = 0x00,
        DOIP_RA_RC_NO_SOCKET           = 0x01,
        DOIP_RA_RC_SA_INVALID          = 0x02,
        DOIP_RA_RC_SA_ALREADY_USED     = 0x03,
        DOIP_RA_RC_MISSING_AUTH        = 0x04,
        DOIP_RA_RC_REJECTED_CONFIRM    = 0x05,
        DOIP_RA_RC_UNSUPPORTED_RA_TYPE = 0x06,
        DOIP_RA_RC_SUCCESS             = 0x10,
        DOIP_RA_RC_CONFIRM_REQUIRED    = 0x11,
    };

    struct doip_ra_rsp {
        struct doip_header header;
        uint16_t te;//logical address of external test equipment
        uint16_t entity;//
        uint8_t  code;
        uint8_t  res[4];
    //	uint8_t  res2[4];//optional
    };

    struct doip_diag_message {
        struct doip_header header;
        uint16_t sa;
        uint16_t ta;
        uint8_t  ud[0];
    };

    enum doip_diag_pack_code {
        DOIP_DIAG_PACK_CODE_OK                 = 0x00,
    };

    enum doip_diag_nack_code {
        DOIP_DIAG_NACK_CODE_INVALID_SA         = 0x02,
        DOIP_DIAG_NACK_CODE_UNKNOWN_TA         = 0x03,
        DOIP_DIAG_NACK_CODE_TOO_LARGE          = 0x04,
        DOIP_DIAG_NACK_CODE_OOM                = 0x05,
        DOIP_DIAG_NACK_CODE_TARGET_UNREACHABLE = 0x06,
        DOIP_DIAG_NACK_CODE_UNKNOWN_NETWORK    = 0x07,
        DOIP_DIAG_NACK_CODE_TRANSPORT_ERROR    = 0x08,
    };

    struct doip_diag_ack {
        struct doip_header header;
        uint16_t sa;
        uint16_t ta;
        uint8_t  code;
    //	uint8_t  ud[0];
    };

    struct doip_alive_check_req {
        struct doip_header header;
    };

    struct doip_alive_check_rsp {
        struct doip_header header;
        uint16_t sa;
    };

    struct doip_diag_pm_req {
        struct doip_header header;
    };

    void doip_header_set_version();
    bool doip_header_is_version_invalid();

    static  ByteArray buildDoIPHeader(UINT8 version, UINT8 inverseVersion, UINT16 msgType, UINT32 payLoadLen);
    static IpAddressType validIPAddress(const string& queryIP);

private:
    struct doip_header *header;
};

#endif // DOIPADU_H
