#ifndef VBFSTRUCT_H
#define VBFSTRUCT_H

#include <string>
#include <vector>
using namespace std;

enum FileType {
    S19_FILE, BIN_FILE, HEX_FILE, VBF_FILE
};

struct UserDefineService{
    string serviceName;
    char serviceId; //服务Id
    vector<char> reqdata;//服务数据
    vector<char> checkedRespData; //需要检验的回复
};


struct EraseBlock
{
    uint32_t startAddress;
    uint32_t length;
};

struct DataBlock
{
    uint32_t startAddress;
    uint32_t length;
    vector<char> data;
    vector<char> checksum;
    bool needErease;
    bool needCalcCrc=true; //默认刷完都需要校验CRC
    int crcRoutingRunTime=30000;//crc 校验最长时间，CRC计算比较慢，定义时间较短可能会导致我们诊断返回错误
};

// VBF头字段结构体（覆盖所有必选/可选字段）
struct FileInfo {
    string filePath;
    FileType fileType;
    // VBF文件专用
    // 必选字段
    string vbfVersion;          // VBF版本
    string swPartNumber;        // 软件零件号
    string swVersion;           // 软件版本
    string swPartType;          // 软件类型
    uint16_t ecuAddress;         // ECU物理地址（2字节）
    uint32_t fileChecksum;       // 文件校验和（4字节）
    string frameFormat;
    string network;

    // 可选字段
    string description;         // 文件描述
    string swCurrentPartNumber; // 差分升级基准零件号
    string swCurrentVersion;    // 差分升级基准版本
    uint8_t dataFormatId;        // 数据压缩/加密标识
    vector<EraseBlock> eraseBlocks; // 擦除块（起始地址+长度）
    uint32_t callAddr=0;           // 调用地址（SBL/SSBL必选）
    uint32_t verificationStart;  // 签名验证起始地址
    uint32_t verificationLength; // 签名验证长度
    vector<char> swSignature;      // 软件签名（VBF2.5+）
    uint32_t startAdress; // bin文件由用戶指定内容

    // 支持bin、s19、hex
    // 数据块信息（从二进制数据块解析）
    vector<DataBlock> dataBlocks; // 数据块（起始地址+长度）
};

enum RESULT
{
    PARSE_SUCCESS,
    INVAILD_FILE_TYPE,
    OPENFILE_ERROR,
    PARSEVERSION_ERROR,
    PARSEHEADER_ERROR,
    PARSECHECKSUM_ERROR,
    CRC16_ERROR,
    CRC32_ERROR,
    UPPERLOAD_ERROR
};

#endif // VBFSTRUCT_H
