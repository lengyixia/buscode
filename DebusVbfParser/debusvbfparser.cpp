#include "debusvbfparser.h"
#include "lzss.h"

#include <QDebug>
#include <QFile>
#include <QBuffer>
#include <QtEndian>

#define CHUNK_SIZE (1*1024*1024)
#define HEADER_LIMIT_SIZE (1*1024*1024)
#define BLOCK_LIMIT_SIZE (1*1024*1024*1024)

static const uint32_t crc32_poly = 0xedb88320;
static uint32_t crc32_table[256];
static uint32_t crc32_init(void)
{
    for (int i = 0; i < 256; ++i) {

        uint32_t cr = i;
        for (int j = 8; j > 0; --j)
            cr = cr & 0x00000001 ? (cr >> 1) ^ crc32_poly : (cr >> 1);
        crc32_table[i] = cr;
    }

    return ~0U;
}

static uint32_t crc32_calc(uint32_t crc, const QByteArray & data)
{
    for (int32_t i = 0; i < data.size(); i++)
        crc = (crc >> 8) ^ crc32_table[( crc ^ (data[i]) ) & 0xff];

    return crc;
}

static uint32_t crc32_finit(uint32_t crc)
{
    return ~crc;
}

static uint32_t crc32(const QByteArray & data)
{
    uint32_t crc = crc32_init();

    crc = crc32_calc(crc, data);

    return crc32_finit(crc);
}

//CRC-16/CCITT-FALSE
static const uint16_t crc16_poly = 0x1021;
static uint16_t crc16_init(void)
{
    return 0xffff;
}

static uint16_t crc16_calc(uint16_t crc, const QByteArray & data)
{
    for (int32_t i = 0; i < data.size(); i++) {

        crc ^= data[i] << 8;
        for (uint8_t j = 0; j < 8; j++) {

            if (crc & 0x8000)
                crc = (crc << 1) ^ crc16_poly;
            else
                crc = crc << 1;
        }
        crc &= 0xffff;
    }

    return crc;
}

static uint16_t crc16(const QByteArray & data)
{
    uint16_t crc = crc16_init();

    crc = crc16_calc(crc, data);

    return crc;
}

DebusVbfParser::DebusVbfParser()
{
}

int DebusVbfParser::parseVbfFile(const string &filePath, VBF *vbfInfo)
{
    qInfo() << "Opening file " << filePath.data() << " ... ";
    QFile infile(filePath.data());
    if (!infile.open(QIODevice::ReadOnly)) {
        qWarning() << "Can't open file " << filePath.data();
        return false;
    }
    qDebug() << "file size:" << infile.size();

    QByteArray h = infile.read(sizeof("vbf_version = 99.99;"));
    int offset = h.indexOf("vbf_version");
    // vbf_version为必选项，没有解析到证明文件有问题直接退出
    if (offset == -1) {
        qWarning() << "can't find header 'vbf_version' in file";
        infile.close();
        return false;
    }

    infile.seek(0);
    h = infile.read(HEADER_LIMIT_SIZE);

    //looking for such template: header { }
    offset = h.indexOf("header {");
    if (offset < 0)
        offset = h.indexOf("header\n{");
    if (offset == -1) {
        qWarning() << "can't find begin of header";
        infile.close();
        return false;
    }
    offset += sizeof("header {");
    size_t left_braces = 1;
    size_t right_braces = 0;
    while (offset < h.size()) {
        if (h[offset] == '}')
            right_braces++;
        if (h[offset] == '{')
            left_braces++;
        if (left_braces == right_braces)
            break;
        offset++;
    }
    //qDebug().nospace() << "offset: 0x" << hex << offset << " left_braces:" << left_braces << " right_braces:" << right_braces;

    if (left_braces != right_braces) {
        qWarning() << "can't find end of header";
        infile.close();
        return false;
    }

    offset = h.indexOf("}", offset);
    if (offset != -1)
        offset += 1;

    QByteArray headerData = h.left(offset);
    qDebug() << "header:" << headerData;

    //parsing header
    QBuffer qbuf(&headerData);
    qbuf.open(QBuffer::ReadOnly);

    int file_checksum_offset = -1;

    QString line;
    while (!qbuf.atEnd()) {

        quint64 pos = qbuf.pos();

        QString l = qbuf.readLine();
        //qDebug() << l;
        // 注释/header行跳过
        if ((-1 != l.indexOf("//")) || (-1 != l.indexOf("header"))) {

            line.clear();
            continue;
        }

        line += l;

        //multiline
        if (-1 == line.indexOf(";"))
            continue;

        line = line.left(line.indexOf(";"));
        line.replace("=", " = ");

        QStringList list = line.split(QRegExp("[\r\n\t\",{} ]+"), QString::SkipEmptyParts);

        qDebug() << line;
        line.clear();
        qDebug() << list;

        //qDebug() << line << list.size();
        if (list.size() < 3)
            continue;

        if (list[1] != QString('='))
            continue;

        if (list[0] == "vbf_version")
            vbfInfo->vbfVersion = list[2].toStdString();

        if (list[0] == "sw_part_number")
            vbfInfo->swPartNumber = list[2].toStdString();

        if (list[0] == "sw_part_type")
            vbfInfo->swPartType = list[2].toStdString();

        if (list[0] == "frame_format")
            vbfInfo->frameFormat = list[2].toStdString();

        if (list[0] == "network")
            vbfInfo->network = list[2].toStdString();

        bool ok;
        if (list[0] == "erase") {

            list.removeAt(0);
            list.removeAt(0);
            //qDebug() << list;

            for (int i = 0; i < list.size()/2; i++) {
                EraseBlock eraseBlock;
                eraseBlock.startAddress = list[2 * i].toLongLong(&ok, 16);
                eraseBlock.length = list[2 * i + 1].toLongLong(&ok, 16);
                vbfInfo->eraseBlocks.push_back(eraseBlock);
            }
        }

        if (list[0] == "ecu_address")
            vbfInfo->ecuAddress = list[2].toLongLong(&ok, 16);

        if (list[0] == "call")
            vbfInfo->callAddr = list[2].toLongLong(&ok, 16);

        if (list[0] == "file_checksum") {
            vbfInfo->fileChecksum = list[2].toLongLong(&ok, 16);
            file_checksum_offset = qbuf.data().indexOf("0x", pos);
        }

        if (list[0] == "data_format_identifier") {

            vbfInfo->dataFormatId = list[2].toLongLong(&ok, 16);
        }
    }

    qDebug() << "file_checksum_offset:" << file_checksum_offset;
    if (file_checksum_offset == -1) {
        qWarning() << "can't find checksum offset";
        infile.close();
        return false;
    }

    qbuf.close();

    //read all blocks
    uint32_t crc32 = crc32_init();
    infile.seek(offset);
    while (1) {

        DataBlock dataBlock;

        char _addr[4];
        if (4 != infile.read(_addr, 4))
            break;
        crc32 = crc32_calc(crc32, QByteArray(_addr, 4));
        dataBlock.startAddress = qFromBigEndian<quint32>(_addr);

        char _len[4];
        if (4 != infile.read(_len, 4))
            break;
        crc32 = crc32_calc(crc32, QByteArray(_len, 4));
        dataBlock.length = qFromBigEndian<quint32>(_len);

        quint64 pos = infile.pos();
        quint64 rem = infile.size() - pos;

        qDebug().nospace() << "block found at position:0x" << hex << pos << " with addr:0x" << hex << dataBlock.startAddress << " and len:0x" << hex << dataBlock.length;
        qDebug().nospace() << "rest of file " << dec << rem << "(0x" << hex << rem <<")" << ", loading ...";

        dataBlock.data.reserve((dataBlock.length < BLOCK_LIMIT_SIZE) ? dataBlock.length : BLOCK_LIMIT_SIZE);

        uint16_t crc16 = crc16_init();
        size_t nums = dataBlock.length/CHUNK_SIZE;
        nums = dataBlock.length % CHUNK_SIZE ? (nums + 1) : nums;
        for (size_t i = 0; i < nums; i++) {

            size_t sz = CHUNK_SIZE;
            //last chank
            if (i == (nums - 1))
                sz = (dataBlock.length % CHUNK_SIZE) ? (dataBlock.length % CHUNK_SIZE) : CHUNK_SIZE;

            QByteArray chunk = infile.read(sz);
            crc16 = crc16_calc(crc16, chunk);
            crc32 = crc32_calc(crc32, chunk);
            if (dataBlock.data.size() < BLOCK_LIMIT_SIZE)
                for (auto &dataInChunk: chunk)
                {
                    dataBlock.data.push_back(dataInChunk);
                }
        }

        if (dataBlock.length > BLOCK_LIMIT_SIZE)
            qWarning() << "Only first 1GB will be loaded";

        if (vbfInfo->dataFormatId == 0x10) {

            qDebug() << "uncompress block data ...";
            QByteArray udata = decode(QByteArray::fromRawData(dataBlock.data.data(), dataBlock.length));
            dataBlock.data = vector<char>(udata.constData(), udata.constData() + udata.size());
            qDebug() << "block data was uncompessed from " << dataBlock.length << " to "<< udata.size() << " bytes";
            crc16 = crc16_init();
            crc16 = crc16_calc(crc16, QByteArray::fromRawData(dataBlock.data.data(), dataBlock.data.size()));
        }

        char _crc[2];
        if (2 != infile.read(_crc, 2))
            break;
        crc32 = crc32_calc(crc32, QByteArray(_crc, 2));
        uint16_t _crc16 = qFromBigEndian<quint16>(_crc);

        qDebug().nospace() << "block loaded with addr: 0x" << hex << dataBlock.startAddress << " len: 0x" << dataBlock.length << " data: 0x" << dataBlock.data.size() << " crc16: 0x" << _crc16 << "(0x" << crc16 << ")";
        if (_crc16 == crc16) {
            vbfInfo->dataBlocks.push_back(dataBlock);
        }
        else {

            qWarning() << "mismatch crc16:" << hex << crc16 << "block crc:" << hex << _crc16;
        }
    }

    infile.close();

    crc32 = crc32_finit(crc32);

    if (crc32 != vbfInfo->fileChecksum) {

        qWarning() << "mismatch crc32:" << hex << crc32 << "header crc:" << hex << vbfInfo->fileChecksum;
        return false;
    }
    qInfo() << "crc32 is OK";

    qInfo() << "vbf with " << vbfInfo->dataBlocks.size() << " block(s) successfully loaded";

    return true;
}
