#ifndef VBFSTRUCT_H
#define VBFSTRUCT_H

#include <QString>
#include <QList>
#include <QPair>

// VBF头字段结构体（覆盖所有必选/可选字段）
struct VbfHeader {
    // 必选字段
    QString vbfVersion;          // VBF版本
    QString swPartNumber;        // 软件零件号
    QString swVersion;           // 软件版本
    QString swPartType;          // 软件类型
    uint16_t ecuAddress;         // ECU物理地址（2字节）
    uint32_t fileChecksum;       // 文件校验和（4字节）

    // 可选字段
    QString description;         // 文件描述
    QString swCurrentPartNumber; // 差分升级基准零件号
    QString swCurrentVersion;    // 差分升级基准版本
    uint8_t dataFormatId;        // 数据压缩/加密标识
    QList<QPair<uint32_t, uint32_t>> eraseBlocks; // 擦除块（起始地址+长度）
    uint32_t callAddr;           // 调用地址（SBL/SSBL必选）
    uint32_t verificationStart;  // 签名验证起始地址
    uint32_t verificationLength; // 签名验证长度
    QByteArray swSignature;      // 软件签名（VBF2.5+）

    // 数据块信息（从二进制数据块解析）
    QList<QPair<uint32_t, uint32_t>> dataBlocks; // 数据块（起始地址+长度）
};

#endif // VBFSTRUCT_H
