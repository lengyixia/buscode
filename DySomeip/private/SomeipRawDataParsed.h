#ifndef SOMEIPRAWDATAPARSED_H
#define SOMEIPRAWDATAPARSED_H

#include "someipsd.h"
#include "someipmessagehead.h"
#include "SomeipForDy_global.h"

using namespace DySomeIp;

struct SomeIpSdData{
    union{
        struct{
            uint8_t reserved:5;
            uint8_t explicitInitDataCtrFlag:1;
            uint8_t unicastFlag:1;
            uint8_t rebootFlag:1;
        }flagbit;
        uint8_t flagByte;
    }flags;
    uint32_t entriesLenth;
    std::vector<PSdEntryBase> SdEntries;
    uint32_t optionLenth;
    std::vector<POption> SdOptions;
};

class SOMEIPFORDY_EXPORT SomeIpRawDataParsed{
public:
    SomeIpMessageHead head;
    ByteArray e2eData;
    ByteArray msgData;
    SomeIpSdData sdData;
};

using PSomeIpRawDataParsed=std::unique_ptr<SomeIpRawDataParsed>;
using SomeIpRawDataParsedVec=vector<PSomeIpRawDataParsed>;
#endif // SOMEIPRAWDATAPARSED_H
