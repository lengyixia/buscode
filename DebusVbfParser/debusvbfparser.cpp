#include "debusvbfparser.h"
#include "lzss.h"

#include <QDebug>
#include <QFile>
#include <QBuffer>
#include <QtEndian>
#include <QDataStream>
#include <QFileInfo>
#include <QProcess>
#include "srecfile.h"
#include "utils.h"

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

QString getRealBaseName(const QString& fileName) {
    int lastDotPos = fileName.lastIndexOf('.'); // 找最后一个半角点的位置
    return (lastDotPos == -1) ? fileName : fileName.left(lastDotPos);
}

DebusVbfParser::DebusVbfParser()
{
}

int DebusVbfParser::parseDownloadFile(const string &filePath, FileInfo *fileInfo)
{
    QFile infile(filePath.data());
    if (!infile.open(QIODevice::ReadOnly)) {
        return OPENFILE_ERROR;
    }
    fileInfo->filePath = filePath;
    string suffixBin = ".bin";
    string suffixS19 = ".s19";
    string suffixHex = ".hex";
    string suffixVbf = ".vbf";

    if (search(filePath.begin(), filePath.end(), suffixBin.begin(), suffixBin.end()) != filePath.end()) {
        fileInfo->fileType = FileType::BIN_FILE;
    }
    else if (search(filePath.begin(), filePath.end(), suffixHex.begin(), suffixHex.end()) != filePath.end()) {
        fileInfo->fileType = FileType::HEX_FILE;
    }
    else if (search(filePath.begin(), filePath.end(), suffixS19.begin(), suffixS19.end()) != filePath.end()) {
        fileInfo->fileType = FileType::S19_FILE;
    }
    else if (search(filePath.begin(), filePath.end(), suffixVbf.begin(), suffixVbf.end()) != filePath.end()) {
        fileInfo->fileType = FileType::VBF_FILE;
    }
    else {
        return INVAILD_FILE_TYPE;
    }
    switch (fileInfo->fileType) {
        case FileType::BIN_FILE: {
            QDataStream stream(&infile);
            fileInfo->dataBlocks.resize(1);
            fileInfo->dataBlocks[0].data.resize(infile.size());
            stream.readRawData(fileInfo->dataBlocks[0].data.data(), infile.size());
            break;
        }
        case FileType::HEX_FILE: {
            QString program = "./bin/srec_cat.exe";
            QFileInfo fileInf(filePath.data());
            QFileInfo programInfo(program);
            if (!programInfo.exists()) {
                //            AppMessageBox::information(nullptr,tr("Tip"),tr("There are added signals that have been ignored."));
                return -1;
            }
            // hex转s19
            qDebug() << getRealBaseName(filePath.data());
            QString outputfileName = getRealBaseName(filePath.data()) + ".s19";
            QStringList args;
            QSharedPointer<QProcess> m_process(new QProcess());
            args.append(filePath.data());

            args.append("-intel");
                        args.append("-address-length=2");
            args.append("-output");
            args.append(outputfileName);
            args.append("-Motorola");
            args.append("-address-length=3");
            m_process->start(program, args);
            if (!m_process->waitForFinished(300000))
                return OPENFILE_ERROR;
            qDebug() << "exitcode: " << m_process->exitCode();
            QSharedPointer<SrecFile> m_pFullSrecordFile(new SrecFile());
            if (m_pFullSrecordFile->load(outputfileName.toStdString().data()) == -1) {
                return -1;
            }


            QByteArray block;
            quint32 startAddr = 0;
            while (m_pFullSrecordFile->getNextContinuousBlock(&startAddr, &block) != -1)
            {
                DataBlock datablock;
                datablock.startAddress = startAddr;
                datablock.length = block.size();
                datablock.data.insert(datablock.data.end(), block.begin(), block.end());
                fileInfo->dataBlocks.push_back(datablock);
                startAddr = startAddr + block.size();
            }
            break;
        }
        case FileType::S19_FILE: {
            QSharedPointer<SrecFile> m_pFullSrecordFile(new SrecFile());
            if (m_pFullSrecordFile->load(filePath.data()) == -1) {
                return -1;
            }

            QByteArray block;
            quint32 startAddr = 0;
            while (m_pFullSrecordFile->getNextContinuousBlock(&startAddr, &block) != -1)
            {
                DataBlock datablock;
                datablock.startAddress = startAddr;
                datablock.length = block.size();
                datablock.data.insert(datablock.data.end(), block.begin(), block.end());
                fileInfo->dataBlocks.push_back(datablock);
                startAddr = startAddr + block.size();
            }
            break;
        }
        case FileType::VBF_FILE: {
            QByteArray h = infile.read(sizeof("vbf_version = 99.99;"));
            int offset = h.indexOf("vbf_version");
            if (offset == -1) {
                infile.close();
                return PARSEVERSION_ERROR;
            }
            infile.seek(0);
            h = infile.read(HEADER_LIMIT_SIZE);
            //looking for such template: header { }
            offset = h.indexOf("header {");
            if (offset < 0) {
                offset = h.indexOf("header\n{");
            }
            if (offset < 0) {
                infile.close();
                return PARSEHEADER_ERROR;
            }
            offset += sizeof("header {");
            size_t left_braces = 1;
            size_t right_braces = 0;
            while (offset < h.size()) {
                if (h[offset] == '}') {
                    right_braces++;
                }
                if (h[offset] == '{') {
                    left_braces++;
                }
                if (left_braces == right_braces) {
                    break;
                }
                offset++;
            }
            if (left_braces != right_braces) {
                infile.close();
                return PARSEHEADER_ERROR;
            }
            offset = h.indexOf("}", offset);
            if (offset != -1) {
                offset += 1;
            }
            QByteArray headerData = h.left(offset);
            //parsing header
            QBuffer qbuf(&headerData);
            qbuf.open(QBuffer::ReadOnly);
            int file_checksum_offset = -1;
            QString line;
            while (!qbuf.atEnd()) {
                quint64 pos = qbuf.pos();
                QString l = qbuf.readLine();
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
                line.clear();
                if (list.size() < 3)
                    continue;
                if (list[1] != QString('='))
                    continue;
                if (list[0] == "vbf_version")
                    fileInfo->vbfVersion = list[2].toStdString();
                if (list[0] == "sw_part_number")
                    fileInfo->swPartNumber = list[2].toStdString();
                if (list[0] == "sw_part_type")
                    fileInfo->swPartType = list[2].toStdString();
                if (list[0] == "frame_format")
                    fileInfo->frameFormat = list[2].toStdString();
                if (list[0] == "network")
                    fileInfo->network = list[2].toStdString();
                bool ok;
                if (list[0] == "erase") {
                    list.removeAt(0);
                    list.removeAt(0);
                    for (int i = 0; i < list.size()/2; i++) {
                        EraseBlock eraseBlock;
                        eraseBlock.startAddress = list[2 * i].toLongLong(&ok, 16);
                        eraseBlock.length = list[2 * i + 1].toLongLong(&ok, 16);
                        fileInfo->eraseBlocks.push_back(eraseBlock);
                    }
                }
                if (list[0] == "ecu_address") {
                    fileInfo->ecuAddress = list[2].toLongLong(&ok, 16);
                }
                if (list[0] == "call") {
                    fileInfo->callAddr = list[2].toLongLong(&ok, 16);
                }
                if (list[0] == "file_checksum") {
                    fileInfo->fileChecksum = list[2].toLongLong(&ok, 16);
                    file_checksum_offset = qbuf.data().indexOf("0x", pos);
                }
                if (list[0] == "data_format_identifier") {
                    fileInfo->dataFormatId = list[2].toLongLong(&ok, 16);
                }
            }
            if (file_checksum_offset == -1) {
                infile.close();
                return PARSECHECKSUM_ERROR;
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
                    return UPPERLOAD_ERROR;
                if (fileInfo->dataFormatId == 0x10) {
                    QByteArray udata = decode(QByteArray::fromRawData(dataBlock.data.data(), dataBlock.length));
                    dataBlock.data = vector<char>(udata.constData(), udata.constData() + udata.size());
                    crc16 = crc16_init();
                    crc16 = crc16_calc(crc16, QByteArray::fromRawData(dataBlock.data.data(), dataBlock.data.size()));
                }
                char _crc[2];
                if (2 != infile.read(_crc, 2))
                    break;
                crc32 = crc32_calc(crc32, QByteArray(_crc, 2));
                uint16_t _crc16 = qFromBigEndian<quint16>(_crc);
                dataBlock.checksum = vector<char>(_crc, _crc + 2);
                if (_crc16 == crc16) {
                    fileInfo->dataBlocks.push_back(dataBlock);
                }
                else {
                    return CRC16_ERROR;
                }
            }
            infile.close();
            crc32 = crc32_finit(crc32);
            if (crc32 != fileInfo->fileChecksum) {
                return CRC32_ERROR;
            }
            return PARSE_SUCCESS;
            break;
        }
    }
    return PARSE_SUCCESS;
}
