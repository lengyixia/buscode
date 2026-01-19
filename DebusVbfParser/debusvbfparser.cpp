#include "debusvbfparser.h"

#include <QDebug>
#include <QFile>
#include <QBuffer>

DebusVbfParser::DebusVbfParser()
{
}

int DebusVbfParser::parseVbfFile(const QString &filePath, VbfInfo &vbfInfo)
{
    qInfo() << "Opening file " << filePath << " ... ";
    QFile infile(filePath);
    if (!infile.open(QIODevice::ReadOnly)) {
        qWarning() << "Can't open file " << filePath;
        return false;
    }
    qDebug() << "file size:" << infile.size();

    QByteArray h = infile.read(sizeof("vbf_version = 99.99;"));
    int offset = h.indexOf("vbf_version");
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
            vbfInfo.vbfVersion = list[2];

        if (list[0] == "sw_part_number")
            vbfInfo.swPartNumber = list[2];

        if (list[0] == "sw_part_type")
            vbfInfo.swPartType = list[2];

        if (list[0] == "can_frame_format")
            vbfInfo.can_frame_format = list[2];

        //vbf_version 2.2 and above
        if (list[0] == "frame_format") {

            header.can_frame_format = list[2];
            header.frame_format = true;
        }

        if (list[0] == "network")
            header.network = list[2];

        bool ok;
        if (list[0] == "erase") {

            list.removeAt(0);
            list.removeAt(0);
            //qDebug() << list;

            for (int i = 0; i < list.size()/2; i++) {

                erase_t erase;
                erase.addr = list[2 * i].toLongLong(&ok, 16);
                erase.size = list[2 * i + 1].toLongLong(&ok, 16);
                header.erases.push_back(erase);
            }
        }

        if (list[0] == "ecu_address")
            header.ecu_address = list[2].toLongLong(&ok, 16);

        if (list[0] == "call")
            header.call = list[2].toLongLong(&ok, 16);

        if (list[0] == "file_checksum") {
            header.file_checksum = list[2].toLongLong(&ok, 16);
            file_checksum_offset = header.data.indexOf("0x", pos);
        }

        if (list[0] == "data_format_identifier") {

            header.data_format_identifier_exist = true;
            header.data_format_identifier = list[2].toLongLong(&ok, 16);
        }
    }

    qDebug() << "file_checksum_offset:" << file_checksum_offset;
    if (file_checksum_offset == -1) {
        qWarning() << "can't find checksum offset";
        infile.close();
        return false;
    }
    header.file_checksum_offset = file_checksum_offset;

    qbuf.close();

    vbf.filename = fileName;
    vbf.header = header;
    vbf.size = 0;

    //read all blocks
    uint32_t crc32 = crc32_init();
    infile.seek(offset);
    while (1) {

        block_t block;

        char _addr[4];
        if (4 != infile.read(_addr, 4))
            break;
        crc32 = crc32_calc(crc32, QByteArray(_addr, 4));
        block.addr = qFromBigEndian<quint32>(_addr);

        char _len[4];
        if (4 != infile.read(_len, 4))
            break;
        crc32 = crc32_calc(crc32, QByteArray(_len, 4));
        block.len = qFromBigEndian<quint32>(_len);

        quint64 pos = infile.pos();
        quint64 rem = infile.size() - pos;

        qDebug().nospace() << "block found at position:0x" << hex << pos << " with addr:0x" << hex << block.addr << " and len:0x" << hex << block.len;
        qDebug().nospace() << "rest of file " << dec << rem << "(0x" << hex << rem <<")" << ", loading ...";

        block.data.reserve((block.len < BLOCK_LIMIT_SIZE) ? block.len : BLOCK_LIMIT_SIZE);

        block.offset = pos;
        uint16_t crc16 = crc16_init();
        size_t nums = block.len/CHUNK_SIZE;
        nums = block.len % CHUNK_SIZE ? (nums + 1) : nums;
        for (size_t i = 0; i < nums; i++) {

            size_t sz = CHUNK_SIZE;
            //last chank
            if (i == (nums - 1))
                sz = (block.len % CHUNK_SIZE) ? (block.len % CHUNK_SIZE) : CHUNK_SIZE;

            QByteArray chunk = infile.read(sz);
            QCoreApplication::processEvents();

            crc16 = crc16_calc(crc16, chunk);
            crc32 = crc32_calc(crc32, chunk);
            if (block.data.size() < BLOCK_LIMIT_SIZE)
                block.data += chunk;
        }

        if (block.len > BLOCK_LIMIT_SIZE)
            qWarning() << "Only first 1GB will be loaded";

        if (vbf.header.data_format_identifier_exist && vbf.header.data_format_identifier == 0x10) {

            qDebug() << "uncompress block data ...";
            QByteArray udata = decode(block.data);
            block.data = udata;
            qDebug() << "block data was uncompessed from " << block.len << " to "<< udata.size() << " bytes";
            crc16 = crc16_init();
            crc16 = crc16_calc(crc16, block.data);
        }

        char _crc[2];
        if (2 != infile.read(_crc, 2))
            break;
        crc32 = crc32_calc(crc32, QByteArray(_crc, 2));
        uint16_t _crc16 = qFromBigEndian<quint16>(_crc);

        qDebug().nospace() << "block loaded with addr: 0x" << hex << block.addr << " len: 0x" << block.len << " data: 0x" << block.data.size() << " crc16: 0x" << _crc16 << "(0x" << crc16 << ")";
        if (_crc16 == crc16) {

            vbf.blocks.push_back(block);
            vbf.size += block.data.size();
        }
        else {

            qWarning() << "mismatch crc16:" << hex << crc16 << "block crc:" << hex << _crc16;
        }
    }

    infile.close();

    crc32 = crc32_finit(crc32);

    if (crc32 != header.file_checksum) {

        qWarning() << "mismatch crc32:" << hex << crc32 << "header crc:" << hex << header.file_checksum;
        return false;
    }
    qInfo() << "crc32 is OK";

    qInfo() << "vbf with " << vbf.blocks.size() << " block(s) successfully loaded";

    return true;
}
