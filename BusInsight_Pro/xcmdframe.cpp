#include "utils.h"
#include "xcmdframe.h"
#include "time.h"
#include <QDataStream>
/// @date: 2023.08.30 change by name
/// @brief:
/*

PMSG Delay
--------------

request 08 7X A0: request specified message delay value
response 08 7X A0 T1 T2

request 08 7X A0 T1 T2 set specified message delay value
response 08 7X A0 T1 T2

request all delay message: 08 7X A1
reponse: 08 70 A0 T1 T2
               08 71 A0 T1 T2
               ................
               08 7F A0 T1 T2

*/

XCmdFrame::XCmdFrame(const QByteArray &data):
    XBusFrame(data, XBusFrame::ParseOnlyCommand)
{

}

struct operationWarningCodeMapping_t {
	quint8 dataMin;
	quint8 dataMax;
	QString description;
};
static const struct operationWarningCodeMapping_t g_OWCMapping[] = {
	{0x01, 0x01, QStringLiteral("Loop overrun detected")},
	{0x02, 0x02, QStringLiteral("USB buffer full detected")},
    {0x03, 0x03, QStringLiteral("Escape sequence error")},
    {0x04, 0x04, QStringLiteral("Message Too Long")},
    {0x05, 0x05, QStringLiteral("Message Buffer Full")},
    {0x06, 0x06, QStringLiteral("Message Truncated")},
    {0x08, 0x0F, QStringLiteral("Configuration setting warning")},
    {0x10, 0x17, QStringLiteral("Keyword 82 operation warning")},
    {0x18, 0x1F, QStringLiteral("Keyword 71 operation warning")},
    {0x20, 0x27, QStringLiteral("IIC operation warning")},
    {0x28, 0x2F, QStringLiteral("Keyword 2000 operation warning")},
    {0x30, 0x37, QStringLiteral("IDB operation warning")},
    {0x38, 0x3F, QStringLiteral("ACP operation warning")},
    {0x40, 0x47, QStringLiteral("E&C operation warning")},
    {0x48, 0x4F, QStringLiteral("J1708 operation warning")},
    {0x50, 0x50, QStringLiteral("The CAN1 TX buffer has overrun and CAN frames have been discarded")},
    {0x51, 0x51, QStringLiteral("The CAN1 RX buffer has overrun and CAN frames have been discarded")},
    {0x52, 0x57, QStringLiteral("reserved for CAN 1")},
    {0x58, 0x58, QStringLiteral("The CAN2 TX buffer has overrun and CAN frames have been discarded")},
    {0x59, 0x59, QStringLiteral("The CAN2 RX buffer has overrun and CAN frames have been discarded")},
    {0x5A, 0x5F, QStringLiteral("reserved for CAN 2")},
    {0x60, 0x67, QStringLiteral("Class 2 operation warning")},
    {0x68, 0x6F, QStringLiteral("AOS operation warning")},
    {0x70, 0x77, QStringLiteral("SPI operation warning")},
    {0x78, 0x7F, QStringLiteral("Not Used")},
    {0x80, 0x87, QStringLiteral("UART operation warning")},
    {0x88, 0x8F, QStringLiteral("J1850 operation warning")},
    {0x90, 0x97, QStringLiteral("BEAN1 operation warning")},
    {0x98, 0x9F, QStringLiteral("BEAN2 operation warning")},
    {0xA0, 0xA7, QStringLiteral("Not Used")},
    {0xA8, 0xAF, QStringLiteral("Not Used")},
    {0xB0, 0xB7, QStringLiteral("IE bus operation warning")},
    {0xB8, 0xBF, QStringLiteral("LIN operation warning")},
    {0xC0, 0xC0, QStringLiteral("CAN packet buffer busy - rx message dropped (ISO15765-2)")},
    {0xC1, 0xC1, QStringLiteral("TX FIFO full - CAN packet message dropped (can't send FC - ISO15765-2)")},
    {0xC2, 0xC7, QStringLiteral("reserved")},
    {0xC8, 0xCF, QStringLiteral("reserved")},
    {0xD0, 0xD7, QStringLiteral("Not Used")},
    {0xD8, 0xDF, QStringLiteral("Not Used")},
    {0xE0, 0xE7, QStringLiteral("Not Used")},
    {0xE8, 0xEF, QStringLiteral("Not Used")},
    {0xF0, 0xF7, QStringLiteral("Not Used")},
	{0xF8, 0xFF, QStringLiteral("reserved")}
};

static QString getOperationWarningCodeStr(quint8 code)
{
    for (quint8 i = 0; i < ARRAY_SIZE(g_OWCMapping); i++) {
		if ((g_OWCMapping[i].dataMin <= code)
			&& (g_OWCMapping[i].dataMax >= code))
			return g_OWCMapping[i].description;
	}

    return QStringLiteral("Unknown");
}

struct crcErrorCodeMapping_t {
	quint8 error;
	QString description;
};

static const struct crcErrorCodeMapping_t g_crcECMapping[] = {
	{0x00, QStringLiteral("Emulation is executing or CRC calculation is executing ")},
	{0x01, QStringLiteral("Undefined SD card error")},
	{0x02, QStringLiteral("No such file or directory - SD card")},
	{0x05, QStringLiteral("I/O Error - SD card")},
	{0x09, QStringLiteral("Bad file number - SD card")},
	{0x0D, QStringLiteral("Permission denied - SD card")},
	{0x11, QStringLiteral("File Exists - SD card")},
	{0x13, QStringLiteral("No such device - SD card")},
	{0x16, QStringLiteral("Invalid Argument - SD card")},
	{0x18, QStringLiteral("Too many files open - SD card")},
	{0x1C, QStringLiteral("No space left on device - SD card")},
	{0x1E, QStringLiteral("Read only file system (Sharing error) - SD card")},
	{0x20, QStringLiteral("Buffer is busy")}
};

static QString getCRCErrorStr(const QByteArray &data)
{
	if ((data.count() != 2) || ((quint8)data.at(0) != 0xEE))
		return QString();

	quint8 error = data.at(1);
    for (quint8 i = 0; i < ARRAY_SIZE(g_crcECMapping); i++) {
		if (g_crcECMapping[i].error == error)
			return g_crcECMapping[i].description;
	}

    return QStringLiteral("Unknown Error");
}

struct StdBaudRateMapping_t {
	int index;
	int baudrate;
    QString description;
    bitTimingParameter_t btp;
	const char data[2];
};

// tseg1 = propSeg + pseg1
// tseg2 = pseg2
// tseg1 = TSEG1 + 1
// tseg2 = TSEG2 + 1
// brp = 1 + BRP
// sjw = 1 + SJW
static const struct StdBaudRateMapping_t g_baudRateMapping[] = {
    // REG: SJW=2, BRP=13, TSEG1 = 15, TSEG2=2, DIV8=1
    {0, 33482, "33.33 kBaud", {7, 9, 3, 14, 3, 1, 0}, {(char)0x8D, (char)0xAF}},
    // REG: SJW=2, BRP=49, TSEG1 = 13, TSEG2=2, DIV8=0
    {1, 83333, "83.3 kBaud", {7, 7, 3, 50, 3, 0, 0}, {(char)0xB1, (char)0x2D}},
    // REG: SJW=3, BRP=48, TSEG1 = 10, TSEG2=3, DIV8=0
    {2, 95200, "95.2 kBaud", {7, 4, 4, 49, 4, 0, 0}, {(char)0xF0, (char)0x3A}},
    // REG: SJW=3, BRP=49, TSEG1 = 9, TSEG2=3, DIV8=0
    {3, 100000, "100 kBaud", {7, 3, 4, 50, 4, 0, 0}, {(char)0xF1, (char)0x39}},
    // REG: SJW=3, BRP=29, TSEG1 = 14, TSEG2=3, DIV8=0
    {4, 125000, "125 kBaud", {7, 8, 4, 30, 4, 0, 0}, {(char)0xDD, (char)0x3E}},
    // REG: SJW=3, BRP=24, TSEG1 = 9, TSEG2=3, DIV8=0
    {5, 200000, "200 kBaud", {7, 3, 4, 25, 4, 0, 0}, {(char)0xD8, (char)0x39}},
    // REG: SJW=3, BRP=14, TSEG1 = 14, TSEG2=3, DIV8=0
    {6, 250000, "250 kBaud", {7, 8, 4, 15, 4, 0, 0}, {(char)0xCE, (char)0x3E}},
    // REG: SJW=3, BRP=9, TSEG1 = 9, TSEG2=3, DIV8=0
    {7, 500000, "500 kBaud", {7, 3, 4, 10, 4, 0, 0}, {(char)0xC9, (char)0x39}},
    // REG: SJW=2, BRP=4, TSEG1 = 10, TSEG2=2, DIV8=0
    {8, 1000000, "1 MBaud", {7, 4, 3, 5, 3, 0, 0}, {(char)0x84, (char)0x2A}}
};

QByteArray XCmdFrame::getBaudRateDataByValue(int baudrate)
{
    for (quint8 i = 0; i < ARRAY_SIZE(g_baudRateMapping); i++) {
		if (g_baudRateMapping[i].baudrate == baudrate)
			return QByteArray::fromRawData(g_baudRateMapping[i].data, 2);
	}

    return QByteArray();
}

int XCmdFrame::getBaudRateValueByData(quint16 data)
{
    for (quint8 i = 0; i < ARRAY_SIZE(g_baudRateMapping); i++) {
    	quint16 v = ((g_baudRateMapping[i].data[0])<<8) | (g_baudRateMapping[i].data[1]&0xFF);   	
		if (v == data)
			return g_baudRateMapping[i].baudrate;
	}

    return -1;
}

int XCmdFrame::getBaudRateIndexByData(quint16 data)
{
    for (quint8 i = 0; i < ARRAY_SIZE(g_baudRateMapping); i++) {
        quint16 v = ((g_baudRateMapping[i].data[0])<<8) | (g_baudRateMapping[i].data[1]&0xFF);
        if (v == data)
            return i;
    }

    return -1;
}

bool XCmdFrame::getStdBitTimingByIndex(int index, bitTimingParameter_t *btp)
{
    if ((index < 0) || (index >= ARRAY_SIZE(g_baudRateMapping)))
        return false;

    const StdBaudRateMapping_t &brm = g_baudRateMapping[index];
    *btp = brm.btp;

    return true;
}

bool XCmdFrame::getStdBaudrateByIndex(int index, int *baudrate)
{
    if ((index < 0) || (index >= ARRAY_SIZE(g_baudRateMapping)))
        return false;

    const StdBaudRateMapping_t &brm = g_baudRateMapping[index];
    *baudrate = brm.baudrate;

    return true;
}

bool XCmdFrame::getStdBaudrateDataByIndex(int index, quint16 *data)
{
    if ((index < 0) || (index >= ARRAY_SIZE(g_baudRateMapping)))
        return false;

    const StdBaudRateMapping_t &brm = g_baudRateMapping[index];
    *data = ((brm.data[0])<<8) | (brm.data[1]&0xFF);

    return true;
}

QVector<QPair<QString, int>> XCmdFrame::getStdBaudrateList()
{
    QVector<QPair<QString, int>> vec;
    for (quint8 i = 0; i < ARRAY_SIZE(g_baudRateMapping); i++) {
        const StdBaudRateMapping_t &brm = g_baudRateMapping[i];
        QPair<QString, int> pair(brm.description, brm.baudrate);
        vec.append(pair);
    }

    return vec;
}

struct linVersionMapping_t {
	int version;
	QString description;
};

static const struct linVersionMapping_t g_linVersionMapping[] = {
	{0x13, QStringLiteral("LIN ver 1.3")},
    {0x20, QStringLiteral("LIN ver 2.0")}
//    {0x80, QStringLiteral("SAE J2602 ver 0.0")},
//    {0x92, QStringLiteral("SAE J2602 ver 1.2")}
};

QString XCmdFrame::getLinVersionDescription(quint8 version)
{
    for (quint8 i = 0; i < ARRAY_SIZE(g_linVersionMapping); i++) {
		if (version == g_linVersionMapping[i].version)
			return g_linVersionMapping[i].description;
	}

    return QString();
}

quint8 XCmdFrame::getLinVersionByDescription(QString s)
{
    for (quint8 i = 0; i < ARRAY_SIZE(g_linVersionMapping); i++) {
		if (s == g_linVersionMapping[i].description)
			return g_linVersionMapping[i].version;
	}

    return 0;
}

QString XCmdFrame::linVersion2String(quint8 version)
{
    QString s;

    s.clear();
    if ((version >> 7)&0x01) {
//        s.append("SAE J2602");
    } else {
        s.append("LIN");
    }

    s += QString(" ver %1.%2").arg((version>>4)&0x07).arg(version&0x0F);

    return s;
}

struct FDBaudRateMapping_t {
    int index;
    int baudrate;
    QString description;
    bitTimingParameter_t btp;
};

// prog_seg = PROG_SEG+1
// pseg1 = PSEG1+1
// pseg2 = PSEG2+1
// brp = BRP+1
// sjw = RJW+1
//static const struct FDBaudRateMapping_t g_fdArbitrationRateMapping[] = {
//    // REG: PROG_SEG=7, PSEG1=7, PSEG2=2, BRP=1, RJW=1
//    {0, 1000000, "1 MBaud", {8, 8, 3, 2, 2, 0, 0}},
//    // REG: PROG_SEG=4, PSEG1=1, PSEG2=1, BRP=4, RJW=1
//    {1, 800000, "800 kBaud", {5, 2, 2, 5, 2, 0, 0}},
//    // REG: PROG_SEG=7, PSEG1=7, PSEG2=2, BRP=3, RJW=1, SPT=85%
//    {2, 500000, "500 kBaud", {8, 8, 3, 4, 2, 0, 0}},
//    // REG: PROG_SEG=7, PSEG1=6, PSEG2=3, BRP=4, RJW=1
//    {3, 400000, "400 kBaud", {8, 7, 4, 5, 2, 0, 0}},
//    // REG: PROG_SEG=7, PSEG1=6, PSEG2=3, BRP=7, RJW=1
//    {4, 250000, "250 kBaud", {8, 7, 4, 8, 2, 0, 0}},
//    // REG: PROG_SEG=7, PSEG1=6, PSEG2=3, BRP=9, RJW=1
//    {5, 200000, "200 kBaud", {8, 7, 4, 10, 2, 0, 0}},
//    // REG: PROG_SEG=4, PSEG1=1, PSEG2=1, BRP=24, RJW=1
//    {6, 160000, "160 kBaud", {5, 2, 2, 25, 2, 0, 0}},

//    // REG: PROG_SEG=7, PSEG1=4, PSEG2=1, BRP=19, RJW=1
//    {7, 125000, "125 kBaud", {8, 5, 2, 20, 2, 0, 0}},
//    // REG: PROG_SEG=7, PSEG1=4, PSEG2=1, BRP=24, RJW=1
//    {8, 100000, "100 kBaud", {8, 5, 2, 25, 2, 0, 0}},
//    // REG: PROG_SEG=7, PSEG1=4, PSEG2=1, BRP=29, RJW=1
//    {9, 83333, "83.3 kBaud", {8, 5, 2, 30, 2, 0, 0}},
//    // REG: PROG_SEG=7, PSEG1=7, PSEG2=2, BRP=24, RJW=1
//    {10, 80000, "80 kBaud", {8, 8, 3, 25, 2, 0, 0}},
//    // REG: PROG_SEG=7, PSEG1=7, PSEG2=2, BRP=31, RJW=1
//    {11, 62500, "62.5 kBaud", {8, 8, 3, 32, 2, 0, 0}},
//    // REG: PROG_SEG=7, PSEG1=7, PSEG2=2, BRP=39, RJW=1
//    {12, 50000, "50 kBaud", {8, 8, 3, 40, 2, 0, 0}},
//    // REG: PROG_SEG=7, PSEG1=7, PSEG2=2, BRP=49, RJW=1
//    {13, 40000, "40 kBaud", {8, 8, 3, 50, 2, 0, 0}},
//    // REG: PROG_SEG=6, PSEG1=1, PSEG2=1, BRP=100, RJW=1
//    {14, 33333, "33.33 kBaud", {7, 2, 2, 101, 2, 0, 0}},
//};

static const struct FDBaudRateMapping_t g_fdArbitrationRateMapping[] = {            //new calculate solution
    // REG: PROG_SEG=7, PSEG1=7, PSEG2=2, BRP=1, RJW=1
    {0, 1000000, "1 MBaud", {8, 8, 3, 2, 2, 0, 0}},
    // REG: PROG_SEG=4, PSEG1=1, PSEG2=1, BRP=4, RJW=1
    {1, 800000, "800 kBaud", {5, 2, 2, 5, 2, 0, 0}},
    // REG: PROG_SEG=7, PSEG1=7, PSEG2=2, BRP=3, RJW=1, SPT=85%
    {2, 500000, "500 kBaud", {8, 8, 3, 4, 2, 0, 0}},
    // REG: PROG_SEG=7, PSEG1=6, PSEG2=3, BRP=4, RJW=1
    {3, 400000, "400 kBaud", {8, 7, 4, 5, 2, 0, 0}},
    // REG: PROG_SEG=7, PSEG1=6, PSEG2=3, BRP=7, RJW=1
    {4, 250000, "250 kBaud", {8, 7, 4, 8, 2, 0, 0}},
    // REG: PROG_SEG=7, PSEG1=6, PSEG2=3, BRP=9, RJW=1
    {5, 200000, "200 kBaud", {8, 7, 4, 10, 2, 0, 0}},
    // REG: PROG_SEG=4, PSEG1=1, PSEG2=1, BRP=24, RJW=1
    {6, 160000, "160 kBaud", {5, 2, 2, 25, 2, 0, 0}},

    // REG: PROG_SEG=7, PSEG1=4, PSEG2=1, BRP=19, RJW=1
    {7, 125000, "125 kBaud", {8, 5, 2, 20, 2, 0, 0}},
    // REG: PROG_SEG=7, PSEG1=4, PSEG2=1, BRP=24, RJW=1
    {8, 100000, "100 kBaud", {8, 5, 2, 25, 2, 0, 0}},
    // REG: PROG_SEG=7, PSEG1=4, PSEG2=1, BRP=29, RJW=1
//    {9, 83333, "83.3 kBaud", {8, 5, 2, 30, 2, 0, 0}},
    // REG: PROG_SEG=7, PSEG1=7, PSEG2=2, BRP=24, RJW=1
//    {10, 80000, "80 kBaud", {8, 8, 3, 25, 2, 0, 0}},
    // REG: PROG_SEG=7, PSEG1=7, PSEG2=2, BRP=31, RJW=1
//    {11, 62500, "62.5 kBaud", {8, 8, 3, 32, 2, 0, 0}},
    // REG: PROG_SEG=7, PSEG1=7, PSEG2=2, BRP=39, RJW=1
//    {12, 50000, "50 kBaud", {8, 8, 3, 40, 2, 0, 0}},
    // REG: PROG_SEG=7, PSEG1=7, PSEG2=2, BRP=49, RJW=1
//    {13, 40000, "40 kBaud", {8, 8, 3, 50, 2, 0, 0}},
    // REG: PROG_SEG=6, PSEG1=1, PSEG2=1, BRP=100, RJW=1
//    {14, 33333, "33.33 kBaud", {7, 2, 2, 101, 2, 0, 0}},
};

static const struct FDBaudRateMapping_t g_fdDataRateMapping[] = {
    // REG: PROG_SEG=3, PSEG1=1, PSEG2=1, BRP=0, RJW=1
    {0, 5000000, "5 MBaud", {3, 2, 2, 1, 2, 0, 0}},
    // REG: PROG_SEG=5, PSEG1=1, PSEG2=1, BRP=0, RJW=1
    {1, 4000000, "4 MBaud", {5, 2, 2, 1, 2, 0, 0}},
    // REG: PROG_SEG=8, PSEG1=1, PSEG2=1, BRP=0, RJW=1
//    {2, 3000000, "3 MBaud", {8, 2, 2, 1, 2, 0, 0}},
    // REG: PROG_SEG=11, PSEG1=1, PSEG2=1, BRP=0, RJW=1
    {2, 2500000, "2.5 MBaud", {11, 2, 2, 1, 2, 0, 0}},
    // REG: PROG_SEG=15, PSEG1=1, PSEG2=1, BRP=0, RJW=1
    {3, 2000000, "2 MBaud", {15, 2, 2, 1, 2, 0, 0}},
    // REG: PROG_SEG=18, PSEG1=2, PSEG2=2, BRP=0, RJW=1
    {4, 1600000, "1.6 MBaud", {18, 3, 3, 1, 2, 0, 0}},
    // REG: PROG_SEG=23, PSEG1=3, PSEG2=3, BRP=0, RJW=1
    {5, 1250000, "1.25 MBaud", {23, 4, 4, 1, 2, 0, 0}},

    // REG: PROG_SEG=29, PSEG1=4, PSEG2=4, BRP=0, RJW=1
    {6, 1000000, "1 MBaud", {29, 5, 5, 1, 2, 0, 0}},
    // REG: PROG_SEG=16, PSEG1=3, PSEG2=3, BRP=1, RJW=1
    {7, 800000, "800 kBaud", {16, 4, 4, 2, 2, 0, 0}},
    // REG: PROG_SEG=29, PSEG1=4, PSEG2=4, BRP=1, RJW=1
    {8, 500000, "500 kBaud", {29, 5, 5, 2, 2, 0, 0}},
    // REG: PROG_SEG=16, PSEG1=3, PSEG2=3, BRP=3, RJW=1
    {9, 400000, "400 kBaud", {16, 4, 4, 4, 2, 0, 0}},
    // REG: PROG_SEG=21, PSEG1=4, PSEG2=4, BRP=4, RJW=1
    {10, 250000, "250 kBaud", {21, 5, 5, 5, 2, 0, 0}},
    // REG: PROG_SEG=16, PSEG1=3, PSEG2=3, BRP=7, RJW=1
    {11, 200000, "200 kBaud", {16, 4, 4, 8, 2, 0, 0}},
};

static const QStringList g_stdArbitrationRateStrList = (
    QStringList()
    << "33482" << "83333" << "95200" << "100000" << "125000" << "200000" << "250000" << "500000"
    );

static const QStringList g_fdArbitrationRateStrList = (
    QStringList()
    << "1 MBaud" << "800 kBaud" << "500 kBaud"
    << "400 kBaud" << "250 kBaud" << "200 kBaud"
    << "160 kBaud" << "125 kBaud" << "100 kBaud"
    << "83.3 kBaud" << "80 kBaud" << "62.5 kBaud"
    << "50 kBaud" << "40 kBaud" << "33.33 kBaud"
    );

static const QStringList g_fdDataRateStrList = (
    QStringList()
    << "5 MBaud" << "4 MBaud" << "3 MBaud" << "2.5 MBaud"
    << "2 MBaud" << "1.6 MBaud" << "1.25 MBaud"
    << "1 MBaud" << "800 kBaud" << "500 kBaud"
    << "400 kBaud" << "250 kBaud" << "200 kBaud"
    );

QStringList XCmdFrame::getStdArbiRateStrList()
{
    return g_stdArbitrationRateStrList;
}

QStringList XCmdFrame::getFdArbiRateStrList()
{
    QStringList sl;
    for (quint8 i = 0; i < ARRAY_SIZE(g_fdArbitrationRateMapping); i++) {
        const FDBaudRateMapping_t &brm = g_fdArbitrationRateMapping[i];
        sl << brm.description;
    }

    return sl;
    //return g_fdArbitrationRateStrList;
}

bool XCmdFrame::getFdArbiRateGetRateByIndex(int index, int *baudrate)
{
    if ((index < 0) || (index >= ARRAY_SIZE(g_fdArbitrationRateMapping)))
        return false;

    const FDBaudRateMapping_t &brm = g_fdArbitrationRateMapping[index];
    *baudrate = brm.baudrate;

    return true;
}

bool XCmdFrame::getFdArbiRateBitTimingByIndex(int index, bitTimingParameter_t *btp)
{
    if ((index < 0) || (index >= ARRAY_SIZE(g_fdArbitrationRateMapping)))
        return false;

    const FDBaudRateMapping_t &brm = g_fdArbitrationRateMapping[index];
    *btp = brm.btp;

    return true;
}

bool XCmdFrame::getFdArbiRateBitTimingByRate(int baudrate, bitTimingParameter_t *bt)
{
    for (quint8 i = 0; i < ARRAY_SIZE(g_fdArbitrationRateMapping); i++) {
        const FDBaudRateMapping_t &brm = g_fdArbitrationRateMapping[i];
        if (brm.baudrate == baudrate) {
            *bt = brm.btp;
            return true;
        }
    }

    return false;
}

QVector<QPair<QString, int>> XCmdFrame::getFdArbiBaudrateList()
{
    QVector<QPair<QString, int>> vec;
    for (quint8 i = 0; i < ARRAY_SIZE(g_fdArbitrationRateMapping); i++) {
        const FDBaudRateMapping_t &brm = g_fdArbitrationRateMapping[i];
        QPair<QString, int> pair(brm.description, brm.baudrate);
        vec.append(pair);
    }

    return vec;
}

QStringList XCmdFrame::getFdDataRateStrList()
{
    QStringList sl;
    for (quint8 i = 0; i < ARRAY_SIZE(g_fdDataRateMapping); i++) {
        const FDBaudRateMapping_t &brm = g_fdDataRateMapping[i];
        sl << brm.description;
    }

    return sl;
    //return g_fdArbitrationRateStrList;
}

bool XCmdFrame::getFdDataRateGetRateByIndex(int index, int *baudrate)
{
    if ((index < 0) || (index >= ARRAY_SIZE(g_fdDataRateMapping)))
        return false;

    const FDBaudRateMapping_t &brm = g_fdDataRateMapping[index];
    *baudrate = brm.baudrate;

    return true;
}

bool XCmdFrame::getFdDataRateBitTimingByIndex(int index, bitTimingParameter_t *btp)
{
    if ((index < 0) || (index >= ARRAY_SIZE(g_fdDataRateMapping)))
        return false;

    const FDBaudRateMapping_t &brm = g_fdDataRateMapping[index];
    *btp = brm.btp;

    return true;
}

bool XCmdFrame::getFdDataRateBitTimingByRate(int baudrate, bitTimingParameter_t *bt)
{
    for (quint8 i = 0; i < ARRAY_SIZE(g_fdDataRateMapping); i++) {
        const FDBaudRateMapping_t &brm = g_fdDataRateMapping[i];
        if (brm.baudrate == baudrate) {
            *bt = brm.btp;
            return true;
        }
    }

    return false;
}

QVector<QPair<QString, int>> XCmdFrame::getFdDataBaudrateList()
{
    QVector<QPair<QString, int>> vec;
    for (quint8 i = 0; i < ARRAY_SIZE(g_fdDataRateMapping); i++) {
        const FDBaudRateMapping_t &brm = g_fdDataRateMapping[i];
        QPair<QString, int> pair(brm.description, brm.baudrate);
        vec.append(pair);
    }

    return vec;
}

int XCmdFrame::parseCmdResponseSSBusProtocol(quint8 *protocols, int maxNumber)
{
    if (m_data.isEmpty())
        return 0;

    int dataLen = m_data.count() /*- (hasTimeStamp()?2:0)*/;

    for (int i = 0; i < maxNumber; ++i) {
        if (i < dataLen) {
            *protocols = (quint8)m_data[i];
        } else {
            *protocols = 0;
        }
        ++protocols;
    }

    return 0;
}

int XCmdFrame::parseCmdResponsePeriodicMessageDelay(int *index, quint16 *delay)
{
    // at least 3 bytes (1 byte function + 2 bytes time)
    if (m_data.count() < 3)
        return -1;

    quint8 action = m_data.at(0);
    if (action != 0xA0)
        return -1;
    
    *index = cmdId() - 0x70;
    *delay = ((m_data.at(1)&0xFF)<<8) + (m_data.at(2)&0xFF);

    return 0;
}

int XCmdFrame::parseCmdResponseFilterMode()
{
    if (m_data.size() < 1) {
        return -1;
    } else {
        return m_data.at(0);
    }

}

int XCmdFrame::parseCmdResponseFilterMessage(quint8 &index, QByteArray &data)
{
    if (m_data.count() < 5) {
        return -1;
    }

    int action = m_data.at(0);
    if ((action != 0x00) && (action != 0x01)) {
            return -1;
    }
    index = cmdId() - 0xD0;
    data = m_data;
    return 0;
}

int XCmdFrame::parseCmdResponsePeriodicMessage(int *index, quint8 *enable, quint16 *period, 
    quint16 *delay, quint8 *header, QByteArray *data)
{
    // at least 5 bytes (1 byte status + 2 bytes time + 1 bytes header + 1 bytes m_data
    if (m_data.count() < 5) 
        return -1;

    int action = m_data.at(0);
    if ((action != 0x00) && (action != 0x01))
        return -1;
    
    *index = cmdId() - 0x70;
    *enable = m_data.at(0)?0:1;
    *period = ((m_data.at(1)&0xFF)<<8) + (m_data.at(2)&0xFF);
    *delay = 0;
    *header = m_data.at(3);
    *data = m_data.mid(4);

    return 0;
}

int XCmdFrame::parseCmdResponseSScreenType()
{
    // at least 1 byte type
    if (m_data.count() < 1) 
        return -1;

    return m_data.at(0);
}

// 08 F0 00 ...
int XCmdFrame::parseCmdResponseSScreenMsg(int *index, quint16 *period,
    quint16 *delay, quint8 *header, QByteArray *data)
{
    // at least 8 bytes command(1) + index(1) + period(2) + delay(2) +
    // header(1) + data(1)
    if (m_data.count() < 8)
        return -1;

    int i = 0;
    i++; // skip command byte
    *index = m_data.at(i++);
    *period = Utils::Base::byteArray2Ux(m_data.mid(i, 2), 2);
    i += 2;
    *delay = Utils::Base::byteArray2Ux(m_data.mid(i, 2), 2);
    i += 2;
    *header = m_data.at(i++);
    *data = m_data.mid(i);

    return 0;
}

// 08 F0 10 ...
int XCmdFrame::parseCmdResponseSScreenSignal(
        int *index, quint8 *startBit, quint8 *bitSize, quint8 *byteOrder, quint8 *valueType,
        double *factor, double *offset, quint64 *minRawValue,
        quint64 *maxRawValue
        )
{
    // at least 8 bytes command(1) + index(1) + startbit(1) + bitsize(1)
    //  + byteorder(1) + valuetype(1) + factor(8) + offset(8) + min(8) + max(8)
    if (m_data.count() < 30)
        return -1;

    int i = 0;
    i++; // skip command byte
    *index = m_data.at(i++);
    *startBit = m_data.at(i++);
    *bitSize = m_data.at(i++);
    *byteOrder = m_data.at(i++);
    *valueType = m_data.at(i++);
    *factor = Utils::Base::byteArray2Double(m_data.mid(i, 8));
    i += 8;
    *offset = Utils::Base::byteArray2Double(m_data.mid(i, 8));
    i += 8;
    *minRawValue = Utils::Base::byteArray2Ux(m_data.mid(i, 8), 8);
    i += 8;
    *maxRawValue = Utils::Base::byteArray2Ux(m_data.mid(i, 8), 8);

    return 0;
}

// 08 F0 20 ...
// alias is ASCII string
// rawValue is signal value which store as network format
int XCmdFrame::parseCmdResponseSScreenHotkey(
        int *index, quint8 *setDefault, quint8 *msgIndex, quint8 *sigIndex,
        quint8 *aliasLen, QByteArray *alias, quint64 *rawValue
        )
{
    // at least 8 bytes command(1) + index(1) + setDefault(1) + msgIndex(1)
    //  + sigIndex(1) + aliasLen(1) + alias(aliasLen) + rawValue(8)
    if (m_data.count() < 14)
        return -1;

    int i = 0;
    i++; // skip command byte
    *index = m_data.at(i++);
    *setDefault = m_data.at(i++);
    *msgIndex = m_data.at(i++);
    *sigIndex = m_data.at(i++);
    *aliasLen = m_data.at(i++);
    *alias = m_data.mid(i, *aliasLen);
    i += *aliasLen;
    *rawValue = Utils::Base::byteArray2Ux(m_data.mid(i, 8), 8);
    //*phyValue = Utils::Base::byteArray2Double(m_data.mid(i, 8));

    return 0;
}

// 08 F0 30 ...
// alias is ASCII string
// rawValue is signal value which store as network format
int XCmdFrame::parseCmdResponseSScreenCheckbox(
        int *index, quint8 *setDefault, quint8 *msgIndex, quint8 *sigIndex,
        quint8 *aliasLen, QByteArray *alias,
        quint64 *rawValueOn, quint64 *rawValueOff
        )
{
    // at least 8 bytes command(1) + index(1) + setDefault(1) + msgIndex(1)
    //  + sigIndex(1) + aliasLen(1) + alias(aliasLen) + rawValueOn(8) + rawValueOff(8)
    if (m_data.count() < 22)
        return -1;

    int i = 0;
    i++; // skip command byte
    *index = m_data.at(i++);
    *setDefault = m_data.at(i++);
    *msgIndex = m_data.at(i++);
    *sigIndex = m_data.at(i++);
    *aliasLen = m_data.at(i++);
    *alias = m_data.mid(i, *aliasLen);
    i += *aliasLen;
    *rawValueOn = Utils::Base::byteArray2Ux(m_data.mid(i, 8), 8);
    i += 8;
    *rawValueOff = Utils::Base::byteArray2Ux(m_data.mid(i, 8), 8);

    return 0;
}

// 08 F0 40 ...
// 40 idx(1) set_default(1) msg_id(1) signal_id(1) aliase_len(1) aliase(?) scale(1) rawdata(8)
// alias is ASCII string
// rawValue is signal value which store as network format
int XCmdFrame::parseCmdResponseSScreenSlider(
        int *index, quint8 *setDefault, quint8 *msgIndex, quint8 *sigIndex,
        quint8 *aliasLen, QByteArray *alias, quint8 *scale,
        quint64 *rawValue
        )
{
    if (m_data.count() < 16)
        return -1;

    int i = 0;
    i++; // skip command byte
    *index = m_data.at(i++);
    *setDefault = m_data.at(i++);
    *msgIndex = m_data.at(i++);
    *sigIndex = m_data.at(i++);
    *aliasLen = m_data.at(i++);
    *alias = m_data.mid(i, *aliasLen);
    i += *aliasLen;
    *scale = m_data.at(i++);
    *rawValue = Utils::Base::byteArray2Ux(m_data.mid(i, 8), 8);
    i += 8;

    return 0;
}

//
// add/modify
// 08 F0 80 idx(1) enable(1) startbit(1) bitsize(1) byteorder(1)
// valuetype(1) factor(8) offset(8) messageid(4) aliase_len(1) aliase(?)
//
int XCmdFrame::parseCmdResponseSScreenMonitor(
        int *index, quint8 *enable, quint8 *startBit, quint8 *bitSize, quint8 *byteOrder, quint8 *valueType,
        double *factor, double *offset,
        quint32 *msgId, quint8 *bus, quint8 *aliasLen, QByteArray *alias
        )
{
    if (m_data.count() < 22)
        return -1;

    int i = 0;
    i++; // skip command byte
    *index = m_data.at(i++);
    *enable = m_data.at(i++);
    *startBit = m_data.at(i++);
    *bitSize = m_data.at(i++);
    *byteOrder = m_data.at(i++);
    *valueType = m_data.at(i++);
    *factor = Utils::Base::byteArray2Double(m_data.mid(i, 8));
    i += 8;
    *offset = Utils::Base::byteArray2Double(m_data.mid(i, 8));
    i += 8;
    *msgId = Utils::Base::byteArray2Ux(m_data.mid(i, 4), 4);
    i += 4;
    *bus = m_data.at(i++);
    *aliasLen = m_data.at(i++);
    *alias = m_data.mid(i, *aliasLen);

    return 0;
}

int XCmdFrame::parseCmdResponseGetFrequency(quint8 *busType, quint8 *busIndex, quint16 *data)
{
    if (m_data.count() < 2) 
        return -1;    

    *busType = m_protocolId;
    *busIndex = m_bus;
    *data = ((m_data.at(0)&0xFF)<<8) + (m_data.at(1)&0xFF);

    return 0;
}

int XCmdFrame::parseCmdResponseGetCanTransCtrl(quint8 *busIndex, quint8 *type, quint8 *mode)
{
    if (m_data.count() < 2) 
        return -1;    

    *busIndex = m_bus;
    *type = m_data.at(0);
    *mode = m_data.at(1);

    return 0;
}

int XCmdFrame::parseCmdResponseGetCanTrafficMode(quint8 &busIndex, quint8 &trafficMode)
{
    if (m_data.size() < 1) {
        return -1;
    }
    busIndex = m_bus;
    trafficMode = m_data.at(0);
    return 0;
}
int XCmdFrame::parseCmdResponseGetISOTPConfData(quint8 &busIndex, QByteArray &data)
{
    if (m_data.count() < 2)
        return -1;

    busIndex = m_bus;
    data = m_data;

    return 0;
}

int XCmdFrame::parseCmdResponseGetCanFdOptions(quint8 *busType, quint8 *busIndex,
                                               quint8 *enable, quint8 *brs, quint8 *arbiRate, quint8 *dataRate)
{
    if (m_data.count() < 4)
        return -1;

    *busType = m_protocolId;
    *busIndex = m_bus;
    *enable = m_data.at(0);
    *brs = m_data.at(1);
    *arbiRate = m_data.at(2);
    *dataRate = m_data.at(3);

    return 0;
}

int XCmdFrame::parseCmdResponseGetCanFdEnable(quint8 *busType, quint8 *busIndex, quint8 *enable, quint8 *brs)
{
    if (m_data.count() < 4)
        return -1;

    *busType = m_protocolId;
    *busIndex = m_bus;
    *enable = m_data.at(0);
    *brs = m_data.at(1);

    return 0;
}

int XCmdFrame::parseCmdResponseGetCanBitTiming(quint8 *busType, quint8 *busIndex, quint8 *isRateSetByManual,
                                               quint8 *propseg, quint8 *pseg1, quint8 *pseg2, quint16 *brp, quint8 *sjw,
                                               quint32 *bitrate, quint16 *sptInt,
                                               quint8 *reserve1, quint8 *reserve2)
{
    if (m_data.count() < 8)
        return -1;

    *busType = m_protocolId;
    *busIndex = m_bus;
    int i = 0;
    *isRateSetByManual = m_data.at(i++);
    *propseg = m_data.at(i++);
    *pseg1 = m_data.at(i++);
    *pseg2 = m_data.at(i++);
    *brp = Utils::Base::byteArray2Ux(m_data.mid(i, 2), 2);
    i += 2;
    *sjw = m_data.at(i++);
    *bitrate = Utils::Base::byteArray2Ux(m_data.mid(i, 4), 4);
    i += 4;
    *sptInt = Utils::Base::byteArray2Ux(m_data.mid(i, 2), 2);
    i += 2;
    *reserve1 = m_data.at(i++);
    *reserve2 = m_data.at(i++);

    return 0;
}

int XCmdFrame::parseCmdResponseGetLinVersion(quint8 *busIndex, quint8 *version)
{
    int minLen = /*hasTimeStamp()?3:*/1; // 1 data + 2 timestamp
    if (m_data.count() < minLen) 
        return -1;    
        
    *busIndex = m_bus - BUS_LIN_START;
    *version = m_data.at(0);
    return 0;
}

int XCmdFrame::parseCmdResponseGetBaudrate(quint8 *busIndex, quint32 *baudrate)
{
    quint32 v = 0;
    int minLen = /*hasTimeStamp()?3:*/1;
    *busIndex = m_bus - BUS_LIN_START;
    if (m_data.count() < minLen) {
       v = 19200;
    } else if (m_data.count() >= (minLen+1)) { // 2 bytes data
        QByteArray ba = m_data.mid(0, 2);
        v = Utils::Base::bcd2Dec(ba);
    } else { // 1 byte
        QByteArray ba = m_data.mid(0, 1);
        v = Utils::Base::bcd2Dec(ba);
    }

    *baudrate = v * 100;
    
    return 0;
}

int XCmdFrame::parseCmdResponseGetAutoChecksum(quint8 *busIndex, quint8 *enable)
{
    int minLen = /*hasTimeStamp()?3:*/1;
    if (m_data.count() < minLen)
        return -1;    
        
    *busIndex = m_bus - BUS_LIN_START;
    *enable = m_data.at(0);

    return 0;
}

int XCmdFrame::parseCmdResponseGetSSTConfig(quint8 *busIndex,
                                            quint8 *number, quint8 *enable, quint8 *id,
    QByteArray *data, quint8 *chksum)
{
    int minLen = /*hasTimeStamp()?3:*/1; // at least 1 bytes (1 byte number)
    if (m_data.count() < minLen) 
        return -1;

    *busIndex = m_bus - BUS_LIN_START;
    *number = m_data.at(0);
    if (*number == 0xFF)
        return 0;

    if (m_data.count() < (minLen+2))
        return -1;

    *enable = m_data.at(1);
    *id = m_data.at(2);

    if (*id == 0) // id invalid
        return 0;

    // at least (1 byte number, 1 byte enable, 1 byte id, 1 byte data, 1 byte checksum, 2 bytes timestamp)
    if (m_data.count() < (minLen+4))
        return -1;

    int dataLen;
    dataLen = m_data.count() - 3 - 1; // remove number,id,enable and checksum
//    if (hasTimeStamp()) {
//        dataLen -= 2;
//    }

    *data = m_data.mid(3, dataLen);
    *chksum = m_data.at(3 + dataLen);

    return 0;
}

int XCmdFrame::parseCmdResponseGetFrParam(quint8 *index, quint64 *value)
{

}

static QString parseDataSetPeriodicMessage(quint8 id, const QByteArray &data)
{
    QString response = QString();

    if (data.count() < 1)
        return response;

    int cmd = data.at(0);
    int number = id - 0x70;

    if (((cmd == 0x00)||(cmd == 0x01))
        && (data.count() > 4)) {
        // at least 5 bytes (1 byte status + 2 bytes time + 1 bytes header + 1 bytes data
        QByteArray payload = data.mid(3);
        return QStringLiteral("Set Up Periodic Message: #%1 - Status: %2, Rate: %3ms, Data: %4").\
            arg(number).\
            arg(data.at(0)?"Off":"On").\
            arg(((data.at(1)&0xFF)<<8) + (data.at(2)&0xFF)).\
            arg(Utils::Base::formatByteArray(&payload));
    } else if (data.count() != 1) {
        return response;
    }

    // only 1 byte data len
    switch (cmd) {
        case 0x00:
            return QStringLiteral("Turn periodic message #%1 ON").arg(number);
        case 0x01:
            return QStringLiteral("Turn periodic message #%1 OFF").arg(number);
        case 0x10:
            return QStringLiteral("Delete periodic message #%1").arg(number);
        case 0x20:
            return QStringLiteral("Delete all periodic messages that have been turned OFF");
        case 0x30:
            return QStringLiteral("Delete all periodic messages");
        case 0x80:
            return QStringLiteral("Turn ON all periodic messages that are OFF");
        case 0x90:
            return QStringLiteral("Turn OFF all periodic messages that are ON");
        default:
            break;
    }

    return response;
}
/*
enum NET_CONF_TYPE {
        IP,
        SUBMASK,
        GATEWAY,
        PORT
};*/

void XCmdFrame::parseCmdResponseGetIpSetting(quint32 &ip, quint32 &subMask, quint32 &gateWay, quint8 &dhcp)
{
    QDataStream stream(&m_data, QIODevice::ReadOnly);
    stream >> ip >> subMask >> gateWay >> dhcp;
}

void XCmdFrame::parseCmdResponseGetIpPortSetting(quint16 &port)
{
    QDataStream stream(&m_data, QIODevice::ReadOnly);
    stream >> port;
}

bool XCmdFrame::isCmdType(quint8 cmdId, XCmdFrame::CommandType cmdType)
{
    switch (cmdType) {
        case XCmdFrame::CMD_CFG_REQSWVER:
            return (cmdId == 0x92);
        case XCmdFrame::CMD_CFG_PMSG:
            return ((cmdId >= 0x70) && (cmdId <= 0x7F));
            break;
        case XCmdFrame::CMD_CFG_FILTER:
            return ((cmdId >= 0xD0) && (cmdId <= 0xDF));
        default:
            break;
    }
    
    return false;
}

bool XCmdFrame::isCmdType(XCmdFrame::CommandType cmdType)
{
    return isCmdType(m_u.cmdId, cmdType);
}

static inline XCmdFrame::CommandType getCmdCfgType(quint8 cmdId)
{
    XCmdFrame::CommandType type = XCmdFrame::CMD_UNKNOW;
    
    switch (cmdId) {
        case 0x06:
            type = XCmdFrame::CMD_ISOTP_SETTX;
            break;
        case 0x07:
            type = XCmdFrame::CMD_ISOTP_SETRX;
            break;
        case 0x08:
            type = XCmdFrame::CMD_ISOTP_SETFLWCTRL;
            break;
    	case 0x51: // Request an SD card file's CRC
    		type = XCmdFrame::CMD_CFG_REQSDFCRC;
    		break;
        case 0x80:
            type = XCmdFrame::CMD_CFG_RESET;
            break;
    	case 0x86: // turn timestamp information off
    		type = XCmdFrame::CMD_CFG_TMOFF;
    		break;
    	case 0x87: // turn timestamp information on
    		type = XCmdFrame::CMD_CFG_TMON;
    		break;
        case 0x92: // software version request
            type = XCmdFrame::CMD_CFG_REQSWVER;
            break;
        case 0xA1: // retrieve and report operation warning code
            type = XCmdFrame::CMD_CFG_REQOWCODE;
            break;
        case 0xA3:
            type = XCmdFrame::CMD_CFG_REQSSBUS;
            break;
        case 0xA5: // software version request
            type = XCmdFrame::CMD_CFG_REQSN;
            break;
        case 0xC5:
            //ip submask gateway
            type = XCmdFrame::CMD_ETHERNET_IP;
            break;
        case 0xC6:
            //port
            type = XCmdFrame::CMD_ETHERNET_PORT;
            break;
        case 0xF0: // serial screen
            type = XCmdFrame::CMD_CFG_SSCREEN;
            break;
        default:
            if ((cmdId >= 0x70) && (cmdId <= 0x7F)) {
                type = XCmdFrame::CMD_CFG_PMSG;
            }
            if ((cmdId >= 0xD0) && (cmdId <= 0xDF)) {
                type = XCmdFrame::CMD_CFG_FILTER;
            }
            break;
   	}

    return type;
}

static inline XCmdFrame::CommandType getCmdCanType(quint8 cmdId)
{
    XCmdFrame::CommandType type = XCmdFrame::CMD_UNKNOW;
    
    switch (cmdId) {
        case 0x01:
            type = XCmdFrame::CMD_CAN_SETFREQ;
            break;
        case 0x04:
            type = XCmdFrame::CMD_CAN_SETTRMODE;
            break;
        case 0x10:
            type = XCmdFrame::CMD_CAN_SETFDOPT;
            break;
        case 0x11:
            type = XCmdFrame::CMD_CAN_SETFDEN;
            break;
        case 0x12:
            type = XCmdFrame::CMD_CAN_SETSTDBT;
            break;
        case 0x13:
            type = XCmdFrame::CMD_CAN_SETFDBT;
            break;
        case 0x20:
            type = XCmdFrame::CMD_CAN_SETTRAFFICMODE;
            break;
        default:
            break;
    }

    return type;
}

static inline XCmdFrame::CommandType getCmdISOTPType(quint8 cmdId)
{
    XCmdFrame::CommandType type = XCmdFrame::CMD_UNKNOW;

    switch (cmdId) {
        case 0x06:
            type = XCmdFrame::CMD_ISOTP_SETTX;
            break;
        case 0x07:
            type = XCmdFrame::CMD_ISOTP_SETRX;
            break;
        case 0x08:
            type = XCmdFrame::CMD_ISOTP_SETFLWCTRL;
            break;
        default:
            break;
    }

    return type;
}

static inline XCmdFrame::CommandType getCmdLinType(quint8 cmdId)
{
    XCmdFrame::CommandType type = XCmdFrame::CMD_UNKNOW;
    
    switch (cmdId) {
        case 0x01:
            type = XCmdFrame::CMD_LIN_SETVERSION;
            break;
        case 0x02:
            type = XCmdFrame::CMD_LIN_SETBAUDRATE;
            break;
        case 0x03:
            type = XCmdFrame::CMD_LIN_SETAUTOCKSUM;
            break;
        case 0x13:
            type = XCmdFrame::CMD_LIN_SSTREPORTCFG;
            break;
        default:
            break;
    }

    return type;
}

static inline XCmdFrame::CommandType getCmdFlexRayType(quint8 cmdId)
{
    XCmdFrame::CommandType type = XCmdFrame::CMD_UNKNOW;

    switch (cmdId) {
        case 0x03:
            type = XCmdFrame::CMD_FLEXRAY_SETPARAM;
            break;
        default:
            break;
    }

    return type;
}

XCmdFrame::CommandType XCmdFrame::getCmdType()
{
    CommandType type = CMD_UNKNOW;
    quint8 cmd = cmdId();

    if (isConfigCommandFrame()) {
        type = getCmdCfgType(cmd);
        if ((type == XCmdFrame::CMD_CFG_PMSG) &&
            (payload().size() == 3)) {
			type = XCmdFrame::CMD_CFG_PMSG_DELAY;
       	}
        return type;
    }

    if (!isProtocolCommandFrame())
        return type;

    if (isCanFrame()) {
        type = getCmdCanType(cmd);
    } else if (isLinFrame()) {
        type = getCmdLinType(cmd);
    } else if (isFlexRayFrame()) {
        type = getCmdFlexRayType(cmd);
    }
	
    if (isISOTPFrame()) {
        type = getCmdISOTPType(cmd);
    }
    
    return type;
}

QString XCmdFrame::handleConfigCmdResponse()
{
    QString response = QString();
    const QByteArray &ba = payload();
    
    switch ((quint8)cmdId()) {
    	case 0x51: // Request an SD card file's CRC
    		if (ba.count() == 5) {
    			// 4 bytes crc included
    			response = QString("CRC data %1").arg(ba.mid(1).toHex().constData());
    		} else if (ba.count() == 2) {
    			response = QString("Error: ") + getCRCErrorStr(ba);
    		}
    		break;
        case 0x80:
            response = QStringLiteral("Device is going to be reset");
            break;
    	case 0x86: // turn timestamp information off
    		response = QStringLiteral("Turn timestamp information OFF");
    		break;
    	case 0x87: // turn timestamp information on
    		response = QStringLiteral("Turn timestamp information ON");
    		break;
        case 0x92: // software version request
            response = QString(ba); //QString::fromLatin1(ba.constData());
            break;
        case 0xA5: // serial number request
            response = QString(ba); //QString::fromLatin1(ba.constData());
            break;
        case 0xA1: // retrieve and report operation warning code
            if (ba.count() == 1) {
                response = QString("OperationWarningCode(0x%1) - %2").\
                    	arg(quint8(ba.at(0)), 2, 16, QChar('0')).\
						arg(getOperationWarningCodeStr((quint8)ba[0]));
            }
            break;
        default:
            if ((cmdId() >= 0x70) && (cmdId() <= 0x7F)) {
                if (ba.size() > 3) { // 3 bytes is delay time response(1 byte function + 2 byte data)
                	response = parseDataSetPeriodicMessage(cmdId(), ba);
				}
            }
            break;
   	}

    return response;
}

QString XCmdFrame::handleCanCmdResponse()
{
    QString response = QString();
    const QByteArray &ba = payload();
    
    switch ((quint8)cmdId()) {
    	case 0x01:
    		response = QStringLiteral("to be added");
            break;
        default:
            if ((cmdId() >= 0x70) && (cmdId() <= 0x7F)) {
                response = parseDataSetPeriodicMessage(cmdId(), ba);
            }
            break;
   	}

    return response;
}

QString XCmdFrame::handleLinCmdResponse()
{
    QString response = QString();
    const QByteArray &ba = payload();
    
    switch ((quint8)cmdId()) {
    	case 0x01:
    		response = QStringLiteral("to be added");
            break;
        default:
            if ((cmdId() >= 0x70) && (cmdId() <= 0x7F)) {
                response = parseDataSetPeriodicMessage(cmdId(), ba);
            }
            break;
   	}

    return response;
}


QString XCmdFrame::handleCmdResponse(CommandType cmdType)
{
    QString response = QString();

#ifndef F_NO_DEBUG
    //qDebug() << QObject::tr("m_isValidFrame = %1, isCommandFrame = %2").arg(m_isValidFrame).arg(isCommandFrame());
#endif

    if ((!m_isValidFrame)||(!isCommandFrame()))
        return response;

    if ((cmdType != CMD_IGNORE) && (cmdType != getCmdType()))
        return response;
    
#ifndef F_NO_DEBUG
    //qDebug() << QObject::tr("cmdId = %1, data = %2").arg((quint8)cmdId(), 2, 16).arg(QString::fromLatin1(m_data.toHex().constData()));
#endif

    if (isConfigCommandFrame()) {
        response = handleConfigCmdResponse();
    } else if (isCanFrame()) {
        response = handleCanCmdResponse();
    } else if (isLinFrame()) {
        response = handleLinCmdResponse();
    }
   
/*    
    switch ((quint8)cmdId()) {
    	case 0x51: // Request an SD card file's CRC
    		if (m_data.count() == 5) {
    			// 4 bytes crc included
    			response = QString("CRC data %1").arg(m_data.mid(1).toHex().constData());
    		} else if (m_data.count() == 2) {
    			response = QString("Error: ") + getCRCErrorStr(m_data);
    		}
    		break;
    	case 0x86: // turn timestamp information off
    		response = QStringLiteral("Turn timestamp information OFF");
    		break;
    	case 0x87: // turn timestamp information on
    		response = QStringLiteral("Turn timestamp information ON");
    		break;
        case 0x92: // software version request
            response = QString(m_data); //QString::fromLatin1(m_data.constData());
            break;
        case 0xA1: // retrieve and report operation warning code
            if (m_data.count() == 1) {
                response = QString("OperationWarningCode(0x%1) - %2").\
                    	arg(quint8(m_data.at(0)), 2, 16, QChar('0')).\
						arg(getOperationWarningCodeStr((quint8)m_data[0]));
            }
            break;
        default:
            if ((cmdId() >= 0x70) && (cmdId() <= 0x7F)) {
                response = parseDataSetPeriodicMessage(cmdId(), m_data);
            }
            break;
   	}
*/
    return response;
}

QByteArray XCmdFrame::buildCfgCmdSaveConfig()
{
    QByteArray raw;
    char protocol = 0x08;
    char id = 0xCb;
    char nu  =0x01;

    raw.append(protocol);
    raw.append(id);
    raw.append(nu);

    return raw;
}

QByteArray XCmdFrame::buildCfgCmdEnableInterfaces()
{
    QByteArray raw;
    char protocol = 0x08;
    char id = 0xA3;

    raw.append(protocol);
    raw.append(id);
    raw.append(getBusTypeValue(BUS_CAN1));
    raw.append(getBusTypeValue(BUS_CAN2));
    raw.append(getBusTypeValue(BUS_LIN1));
    
    return raw;
}

QByteArray XCmdFrame::buildCfgCmdGetSSBusProtocols()
{
    QByteArray raw;
    char protocol = 0x08;
    char id = 0xA3;

    raw.append(protocol);
    raw.append(id);
    
    return raw;
}

QByteArray XCmdFrame::buildCfgCmdEnableProtocol(QSet<quint8> &ss, const QSet<quint8> &protocol)
{
    QByteArray rawData;
    quint8 cmd = 0x08;
    quint8 id = 0xa3;
    rawData.append(cmd);
    rawData.append(id);
    for (quint8 byte : protocol) {
        ss.insert(byte);
    }
    for (quint8 byte : ss) {
        rawData.append(byte);
    }
    return rawData;
}
unsigned int gen_rand(unsigned int seed)
{
    unsigned int rnd = 0;
	
	srand(time(NULL) + seed);
	rnd = rand()%0x1FFFFFFF;
	
	return rnd;
	
}

QByteArray XCmdFrame::buildCfgCmdGetVerify(unsigned int *g_rnd)
{
	QByteArray raw;
	char protocol = 0x08;
    char id = 0xE0;
	unsigned int rnd;

    raw.append(protocol);
    raw.append(id);

	for (int i = 0; i < 4; i++) {

		rnd = gen_rand(i * 10000);
		g_rnd[i] = rnd;

		raw.append((rnd >> 24) & 0xFF);	
		raw.append((rnd >> 16) & 0xFF);	
		raw.append((rnd >> 8) & 0xFF);	
		raw.append(rnd & 0xFF);	
	}

	return raw;
}

QByteArray XCmdFrame::buildCfgCmdGetVersion()
{
    QByteArray raw;
    char protocol = 0x08;
    char id = 0x92;

    raw.append(protocol);
    raw.append(id);

    return raw;
}

QByteArray XCmdFrame::buildCfgCmdGetISOTPTransmitSetting(quint8 channel)
{
    QByteArray raw;
    char protocol = (channel == 0) ? 0xC4 : 0xCC;
    char id = 0x06;
	
    raw.append(protocol);
    raw.append(id);

    return raw;
}

QByteArray XCmdFrame::buildCfgCmdGetISOTPReceiveSetting(quint8 channel)
{
    QByteArray raw;
    char protocol = channel == 0 ? 0xC4 : 0xCC;
    char id = 0x07;

    raw.append(protocol);
    raw.append(id);

    return raw;
}

QByteArray XCmdFrame::buildCfgCmdGetISOTPReceiveFlwCtrlInfo(int channel)
{
    QByteArray raw;
    char protocol = channel == 0 ? 0xC4 : 0xCC;
    char id = 0x08;

    raw.append(protocol);
    raw.append(id);

    return raw;
}


QByteArray XCmdFrame::buildCfgCmdGetSerialNumber()
{
    QByteArray raw;
    char protocol = 0x08;
    char id = 0xA5;

    raw.append(protocol);
    raw.append(id);

    return raw;
}

QByteArray XCmdFrame::buildCanCmdSetFilterDeleteAll()
{
    QByteArray raw;
    char protocol = 0x08;
    char id = 0xD0;
    char function = 0x03;

    raw.append(protocol);
    raw.append(id);
    raw.append(function);

    return raw;
}

QByteArray XCmdFrame::buildCfgCmdFilterMessageGetIndex(int index)
{
    QByteArray raw;
    char protocol = 0x08;
    char id = 0xD0 + index;
    char function = 0x00;

    raw.append(protocol);
    raw.append(id);
    raw.append(function);

    return raw;
}

QByteArray XCmdFrame::buildCfgCmdPeriodicMessageGetAll()
{
    QByteArray raw;
    char protocol = 0x08;
    char id = 0x70; // request periodic message
    char function = 0x70;
    
    raw.append(protocol);
    raw.append(id);
    raw.append(function);
    
    return raw;
}

QByteArray XCmdFrame::buildCfgCmdGetCANTrafficMode(int chn)
{
    QByteArray raw;
    char header = (chn == 0) ? 0x54 : 0x5C;
    char id = 0x20;
    raw.append(header);
    raw.append(id);
    return raw;
}
QByteArray XCmdFrame::buildCfgCmdPeriodicMessageDelayGetAll()
{
    QByteArray raw;
    char protocol = 0x08;
    char id = 0x70;
    char function = 0xA1;	// request all delay values
    
    raw.append(protocol);
    raw.append(id);
    raw.append(function);
    
    return raw;
}

QByteArray XCmdFrame::buildCfgCmdSetPeriodicMessageDelay(int index, quint16 delay)
{
    QByteArray raw;
    char protocol = 0x08;
    char id = 0x70 + index;
    char function = 0xA0;	// set delay value
    
    raw.append(protocol);
    raw.append(id);
    raw.append(function);
    raw.append((delay>>8)&0xFF);
    raw.append(delay&0xFF);

	return raw;
}

QByteArray XCmdFrame::buildCfgCmdSetPeriodicMessage(int index, quint8 enable,
    quint16 period, quint16 delay, quint8 bus, const QByteArray &data, bool isFD)
{
    QByteArray raw;
    char protocol = 0x08;
    char id = 0x70 + index;
    char function = enable?0:1;
    
    raw.append(protocol);
    raw.append(id);
    raw.append(function);
    raw.append((period >> 8) & 0xFF);
    raw.append(period & 0xFF);
    char header = getBusTypeValue(bus);
    if (isFD) {
        header |= PROTOCOL_ID_BIT_FD;
    }
    raw.append(header);
    raw.append(data);

	return raw;
}

QByteArray XCmdFrame::buildCfgCmdSetFilterMessage(int index, bool enable, quint8 bus, QByteArray &data)
{
    QByteArray raw;
    char protocol = 0x08;
    char id = 0xD0 + index;
    char op = 0x01;
    char ee = enable ? 1 : 0;
    char ll = 3;
    char yy=0x00;;
    switch (bus) {
    case 0: //can1
        yy=PROTOCOL_ID_CAN1;
        break;
    case 1: //can2
        yy=PROTOCOL_ID_CAN2;
        break;
    case 2: //lin1
        yy=PROTOCOL_ID_LIN1;
        break;
    case 3://lin2
        yy=PROTOCOL_ID_LIN2;
        break;
    case 4:  //flexray
        yy=PROTOCOL_ID_FLEXRAY;
        break;
    default: //all
        yy=PROTOCOL_ID_ALL;
        break;
    }
    raw.append(protocol);
    raw.append(id);
    raw.append(op);
    raw.append(ee);
    raw.append(ll);
    raw.append(yy);
    raw.append(data);

    return raw;
}

QByteArray XCmdFrame::buildCanCmdSetFilterMode(int mode)
{
    if (mode > 2 || mode < 0) {
        return QByteArray();
    }

    QByteArray raw;
    char protocol = 0x08;
    char id = 0xDF;
    char op = mode;

    raw.append(protocol);
    raw.append(id);
    raw.append(op);

    return raw;
}

QByteArray XCmdFrame::buildCfgCmdFilterMessageDelete(int index)
{
    QByteArray raw;
    char protocol = 0x08;
    char id = 0xD0 + index;
    char op = 0x02;

    raw.append(protocol);
    raw.append(id);
    raw.append(op);

    return raw;
}

QByteArray XCmdFrame::buildCfgCmdFilterMessageDeleteAll()
{
    QByteArray raw;
    char protocol = 0x08;
    char id = 0xD0;
    char op = 0x03;

    raw.append(protocol);
    raw.append(id);
    raw.append(op);

    return raw;
}


QByteArray XCmdFrame::buildCfgCmdPeriodicMessageEnable(int index, quint8 enable)
{
    QByteArray raw;
    char protocol = 0x08;
    char id = 0x70 + index;
    char function = enable?0:1;
    
    raw.append(protocol);
    raw.append(id);
    raw.append(function);

	return raw;
}

QByteArray XCmdFrame::buildCfgCmdPeriodicMessageDelete(int index)
{
    QByteArray raw;
    char protocol = 0x08;
    char id = 0x70 + index;
    char function = 0x10;
    
    raw.append(protocol);
    raw.append(id);
    raw.append(function);
    
	return raw;
}

QByteArray XCmdFrame::buildCfgCmdReset()
{
    QByteArray raw;
    char protocol = 0x08;
    char id = 0x80;

    raw.append(protocol);
    raw.append(id);

    return raw;
}

QByteArray XCmdFrame::buildCfgCmdRestoreConfig()
{
    QByteArray raw;
    char protocol = 0x08;
    char id = 0xC1;

    raw.append(protocol);
    raw.append(id);

    return raw;
}

QByteArray XCmdFrame::buildCfgCmdSetSSBusProtocols(QByteArray &ba)
{
    QByteArray raw;
    char protocol = 0x08;
    char id = 0xA3;

    raw.append(protocol);
    raw.append(id);
    if (!ba.isEmpty()) raw.append(ba);

    return raw;
}

QByteArray XCmdFrame::buildCfgCmdUpdateScSignal(quint8 index, quint8 startBit,
                                            quint8 bitSize, quint8 byteOrder, quint8 valueType,
                                            double factor, double offset,
                                            quint64 minRawValue, quint64 maxRawValue)
{
    QByteArray raw;
    char protocol = 0x08;
    char id = 0xF0;
    char function = 0x10;

    raw.append(protocol);
    raw.append(id);
    raw.append(function);
    raw.append(index);
    raw.append(startBit);
    raw.append(bitSize);
    raw.append(byteOrder);
    raw.append(valueType);
    raw.append(Utils::Base::double2ByteArray(factor));
    raw.append(Utils::Base::double2ByteArray(offset));
    raw.append(Utils::Base::ux2ByteArray(minRawValue, sizeof(minRawValue)));
    raw.append(Utils::Base::ux2ByteArray(maxRawValue, sizeof(maxRawValue)));

    return raw;
}

QByteArray XCmdFrame::buildCfgCmdDeleteScSignal(quint8 index)
{
    QByteArray raw;
    char protocol = 0x08;
    char id = 0xF0;
    char function = 0x11;

    raw.append(protocol);
    raw.append(id);
    raw.append(function);
    raw.append(index);

    return raw;
}

QByteArray XCmdFrame::buildCfgCmdUpdateScMessage(quint8 index, quint16 cycleTime,
                                                 quint16 delayTime, QByteArray &data)
{
    QByteArray raw;
    char protocol = 0x08;
    char id = 0xF0;
    char function = 0x00;

    raw.append(protocol);
    raw.append(id);
    raw.append(function);
    raw.append(index);
    raw.append(Utils::Base::ux2ByteArray(cycleTime, sizeof(cycleTime)));
    raw.append(Utils::Base::ux2ByteArray(delayTime, sizeof(delayTime)));
    raw.append(data);

    return raw;
}

QByteArray XCmdFrame::buildCfgCmdDeleteScMessage(quint8 index)
{
    QByteArray raw;
    char protocol = 0x08;
    char id = 0xF0;
    char function = 0x01;

    raw.append(protocol);
    raw.append(id);
    raw.append(function);
    raw.append(index);

    return raw;
}

QByteArray XCmdFrame::buildCfgCmdUpdateScHotkey(
        quint8 index, quint8 setDefault, quint8 msgIndex, quint8 sigIndex,
        QString alias, quint64 rawValue
        )
{
    QByteArray raw;
    char protocol = 0x08;
    char id = 0xF0;
    char function = 0x20;

    raw.append(protocol);
    raw.append(id);
    raw.append(function);
    raw.append(index);
    raw.append(setDefault);
    raw.append(msgIndex);
    raw.append(sigIndex);
    raw.append(alias.size());
    raw.append(alias);
    raw.append(Utils::Base::ux2ByteArray(rawValue, sizeof(rawValue)));

    return raw;
}

QByteArray XCmdFrame::buildCfgCmdUpdateScChkbox(
        quint8 index, quint8 setDefault, quint8 msgIndex, quint8 sigIndex,
        QString alias, quint64 rawValueOn, quint64 rawValueOff
        )
{
    QByteArray raw;
    char protocol = 0x08;
    char id = 0xF0;
    char function = 0x30;

    raw.append(protocol);
    raw.append(id);
    raw.append(function);
    raw.append(index);
    raw.append(setDefault);
    raw.append(msgIndex);
    raw.append(sigIndex);
    raw.append(alias.size());
    raw.append(alias);
    raw.append(Utils::Base::ux2ByteArray(rawValueOn, sizeof(rawValueOn)));
    raw.append(Utils::Base::ux2ByteArray(rawValueOff, sizeof(rawValueOff)));

    return raw;
}

QByteArray XCmdFrame::buildCfgCmdUpdateScSlider(
        quint8 index, quint8 setDefault, quint8 msgIndex, quint8 sigIndex,
        QString alias, quint8 scale, quint64 rawValue
        )
{
    QByteArray raw;
    char protocol = 0x08;
    char id = 0xF0;
    char function = 0x40;

    raw.append(protocol);
    raw.append(id);
    raw.append(function);
    raw.append(index);
    raw.append(setDefault);
    raw.append(msgIndex);
    raw.append(sigIndex);
    raw.append(alias.size());
    raw.append(alias);
    raw.append(scale);
    raw.append(Utils::Base::ux2ByteArray(rawValue, sizeof(rawValue)));

    return raw;
}

QByteArray XCmdFrame::buildCfgCmdUpdateScMonitor(quint8 index, quint8 enable, quint8 startBit,
                                            quint8 bitSize, quint8 byteOrder, quint8 valueType,
                                            double factor, double offset,
                                            quint32 msgId, quint8 bus, QString alias
                                            )
{
    QByteArray raw;
    char protocol = 0x08;
    char id = 0xF0;
    char function = 0x80;

    raw.append(protocol);
    raw.append(id);
    raw.append(function);
    raw.append(index);
    raw.append(enable);
    raw.append(startBit);
    raw.append(bitSize);
    raw.append(byteOrder);
    raw.append(valueType);
    raw.append(Utils::Base::double2ByteArray(factor));
    raw.append(Utils::Base::double2ByteArray(offset));
    raw.append(Utils::Base::ux2ByteArray(msgId, sizeof(msgId)));
    raw.append(bus);
    raw.append(alias.size());
    raw.append(alias);

    return raw;
}

QByteArray XCmdFrame::buildCanCmdGetFrequency(int bus)
{
    QByteArray raw;
    char header = (bus == 0)?0x54:0x5C;
    char id = 0x01;
    
    raw.append(header);
    raw.append(id);

    return raw;
}

QByteArray XCmdFrame::buildCanCmdSetFrequency(int bus, int frequencey)
{
    QByteArray raw;
    char header = (bus == 0)?0x54:0x5C;
    char id = 0x01;
    QByteArray data = getBaudRateDataByValue(frequencey);
    
    raw.append(header);
    raw.append(id);
    raw.append(data);

    return raw;
}

QByteArray XCmdFrame::buildCanCmdSetFrequency(int bus, const QByteArray &data)
{
    QByteArray raw;
    char header = (bus == 0)?0x54:0x5C;
    char id = 0x01;
    
    raw.append(header);
    raw.append(id);
    raw.append(data);

    return raw;
}

/**
 * mode: 0 - sleep mode, 1 - high speed, 2 - wake up, 3 - normal
 */
QByteArray XCmdFrame::buildCanCmdSetSWMode(int bus, char mode)
{
    QByteArray raw;
    char header = (bus == 0)?0x54:0x5C;
    char id = 0x02;
    
    raw.append(header);
    raw.append(id);
    raw.append(mode);

    return raw;
}

QByteArray XCmdFrame::buildCanCmdGetCanTransceiverCtl(int bus)
{
    QByteArray raw;
    char header = (bus == 0)?0x54:0x5C;
    char id = 0x04;
    
    raw.append(header);
    raw.append(id);

    return raw;
}

/**
 * txvr: 0 - high speed, 1 - fault tolerant, 2 - sigle wired
 * mode: 
 * 	txvr == 0; 0 - normal, 1 - standby
 *	txvr == 1; 1 - sleep, 3 - normal
 *  txvr == 2; 0 - sleep, 1 - hight speed, 2 - hight voltage, 3 - normal
 */
QByteArray XCmdFrame::buildCanCmdSetCanTransceiverCtl(int bus, char txvr, char mode)
{
    QByteArray raw;
    char header = (bus == 0)?0x54:0x5C;
    char id = 0x04;

    raw.append(header);
    raw.append(id);
    switch (txvr) {
		case 0x00:
			raw.append(txvr);
			if ((mode >= 0)&&(mode <= 1))
				raw.append(mode);
			break;
		case 0x01:
			raw.append(txvr);
			if ((mode == 1)||(mode == 3))
				raw.append(mode);
			break;	
		case 0x02:
			raw.append(txvr);
			if ((mode >= 0)&&(mode <= 3))
				raw.append(mode);
			break;
		default:
			break;
    }

    return raw;
}

QByteArray XCmdFrame::buildCanCmdGetFdOptions(int bus)
{
    QByteArray raw;
    char header = (bus == 0)?0x54:0x5C;
    char id = 0x10;
    
    raw.append(header);
    raw.append(id);

    return raw;
}

QByteArray XCmdFrame::buildCanCmdSetFdOptions(int bus, quint8 enable, quint8 brs, quint8 arbiRate, quint8 dataRate)
{
    QByteArray raw;
    char header = (bus == 0)?0x54:0x5C;
    char id = 0x10;
    
    raw.append(header);
    raw.append(id);
    raw.append(enable);
    raw.append(brs);
    raw.append(arbiRate);
    raw.append(dataRate);

    return raw;
}

QByteArray XCmdFrame::buildCanCmdGetFdEnable(int bus)
{
    QByteArray raw;
    char header = (bus == 0)?0x54:0x5C;
    char id = 0x11;

    raw.append(header);
    raw.append(id);

    return raw;
}

QByteArray XCmdFrame::buildCanCmdSetFdEnable(int bus, quint8 enable, quint8 brs)
{
    QByteArray raw;
    char header = (bus == 0)?0x54:0x5C;
    char id = 0x11;

    raw.append(header);
    raw.append(id);
    raw.append(enable);
    raw.append(brs);

    return raw;
}

QByteArray XCmdFrame::buildCanCmdGetBitTimingStd(int bus)
{
    QByteArray raw;
    char header = (bus == 0)?0x54:0x5C;
    char id = 0x12;

    raw.append(header);
    raw.append(id);

    return raw;
}

QByteArray XCmdFrame::buildCanCmdSetBitTimingStd(int bus, quint8 isRateSetByManual,
                                                 quint8 propseg, quint8 pseg1, quint8 pseg2, quint16 brp, quint8 sjw,
                                                 quint32 bitrate, quint16 sptInt,
                                                 quint8 reserve1, quint8 reserve2)
{
    QByteArray raw;
    char header = (bus == 0)?0x54:0x5C;
    char id = 0x12;

    raw.append(header);
    raw.append(id);
    raw.append(isRateSetByManual);
    raw.append(propseg);
    raw.append(pseg1);
    raw.append(pseg2);
    raw.append(Utils::Base::ux2ByteArray(brp, sizeof(brp)));
    raw.append(sjw);
    raw.append(Utils::Base::ux2ByteArray(bitrate, sizeof(bitrate)));
    raw.append(Utils::Base::ux2ByteArray(sptInt, sizeof(sptInt)));
    raw.append(reserve1);
    raw.append(reserve2);

    return raw;
}

QByteArray XCmdFrame::buildCanCmdGetBitTimingFD(int bus)
{
    QByteArray raw;
    char header = (bus == 0)?0x54:0x5C;
    char id = 0x13;

    raw.append(header);
    raw.append(id);

    return raw;
}

QByteArray XCmdFrame::buildCanCmdEnableTrafficMode(int chn, TRAFFIC_MODE mode)
{
    QByteArray raw;
    char header = (chn == 0) ? 0x54 : 0x5C;
    char id = 0x20;
    char mb = static_cast<char>(mode);
    raw.append(header);
    raw.append(id);
    raw.append(mb);
    return raw;
}
QByteArray XCmdFrame::buildCanCmdSetBitTimingFD(int bus, quint8 isRateSetByManual,
                                                quint8 propseg, quint8 pseg1, quint8 pseg2, quint16 brp, quint8 sjw,
                                                quint32 bitrate, quint16 sptInt,
                                                quint8 reserve1, quint8 reserve2)
{
    QByteArray raw;
    char header = (bus == 0)?0x54:0x5C;
    char id = 0x13;

    raw.append(header);
    raw.append(id);
    raw.append(isRateSetByManual);
    raw.append(propseg);
    raw.append(pseg1);
    raw.append(pseg2);
    raw.append(Utils::Base::ux2ByteArray(brp, sizeof(brp)));
    raw.append(sjw);
    raw.append(Utils::Base::ux2ByteArray(bitrate, sizeof(bitrate)));
    raw.append(Utils::Base::ux2ByteArray(sptInt, sizeof(sptInt)));
    raw.append(reserve1);
    raw.append(reserve2);

    return raw;
}

#define GET_LIN_PROTOCOL(idx) \
    (((idx == 0)?PROTOCOL_ID_LIN1:PROTOCOL_ID_LIN2)|COMMAND_MASK)
QByteArray XCmdFrame::buildLinCmdGetVersion(int bus)
{
    QByteArray raw;
    char header = GET_LIN_PROTOCOL(bus);
    char id = 0x01;
    
    raw.append(header);
    raw.append(id);

    return raw;
}

QByteArray XCmdFrame::buildLinCmdSetVersion(int bus, quint8 version)
{
    QByteArray raw;
    char header = GET_LIN_PROTOCOL(bus);
    char id = 0x01;
    
    raw.append(header);
    raw.append(id);
    raw.append(version);

    return raw;
}


QByteArray XCmdFrame::buildLinCmdGetBaudrate(int bus)
{
    QByteArray raw;
    char header = GET_LIN_PROTOCOL(bus);
    char id = 0x02;
    
    raw.append(header);
    raw.append(id);

    return raw;
}

QByteArray XCmdFrame::buildLinCmdSetBaudrate(int bus, quint32 baudrate)
{
    QByteArray raw;
    char header = GET_LIN_PROTOCOL(bus);
    char id = 0x02;
    
    raw.append(header);
    raw.append(id);
    QByteArray ba = Utils::Base::dec2Bcd(baudrate/100);
    if (ba.size() == 1) ba.insert(0, (char)0);
    raw.append(ba);
    
    return raw;
}

QByteArray XCmdFrame::buildLinCmdGetAutoChecksum(int bus)
{
    QByteArray raw;
    char header = GET_LIN_PROTOCOL(bus);
    char id = 0x03;
    
    raw.append(header);
    raw.append(id);

    return raw;
}

QByteArray XCmdFrame::buildLinCmdSetAutoChecksum(int bus, quint8 enable)
{
    QByteArray raw;
    char header = GET_LIN_PROTOCOL(bus);
    char id = 0x03;
    
    raw.append(header);
    raw.append(id);
    raw.append(enable);

    return raw;
}

QByteArray XCmdFrame::buildLinCmdGetSSTAll(int bus)
{
    QByteArray raw;
    char header = GET_LIN_PROTOCOL(bus);
    char id = 0x13;
    QByteArray data = "\xFF"; 
    
    raw.append(header);
    raw.append(id);
    raw.append(data);
    
    return raw;
}

QByteArray XCmdFrame::buildLinCmdSSTAddModify(int bus, quint8 id, const QByteArray &data)
{
    QByteArray raw;
    char header = GET_LIN_PROTOCOL(bus);
    char action = 0x10;
    quint8 chksum = 0;
    
    raw.append(header);
    raw.append(action);
    raw.append(id);
    raw.append(data);

    quint8 len = data.count();
    int start = 3;
    QByteArray ckdata = raw.mid(start, len);
    chksum = XBusFrame::linCalculateChecksum(ckdata, id, false);
    raw.append(chksum);
    
    return raw;
}

QByteArray XCmdFrame::buildLinCmdSSTEnable(int bus, quint8 id, quint8 enable)
{
    QByteArray raw;
    char header = GET_LIN_PROTOCOL(bus);
    char action = 0x12;
    
    raw.append(header);
    raw.append(action);
    raw.append(id);
    raw.append(enable);
    
    return raw;
}

QByteArray XCmdFrame::buildLinCmdSSTEnableAll(int bus, bool enable)
{
    QByteArray raw;
    char header = GET_LIN_PROTOCOL(bus);
    char action = 0x12;
    char id = 0xFF;
    
    raw.append(header);
    raw.append(action);
    raw.append(id);
    if (enable) raw.append(0x01);
    
    return raw;
}

QByteArray XCmdFrame::buildLinCmdSSTDelete(int bus, quint8 id)
{
    QByteArray raw;
    char header = GET_LIN_PROTOCOL(bus);
    char action = 0x11;
    
    raw.append(header);
    raw.append(action);
    raw.append(id);
    
    return raw;
}

QByteArray XCmdFrame::buildLinCmdSSTDeleteAll(int bus)
{
    QByteArray raw;
    char header = GET_LIN_PROTOCOL(bus);
    char action = 0x11;
    char id = 0xFF;
    
    raw.append(header);
    raw.append(action);
    raw.append(id);
    
    return raw;
}

QByteArray XCmdFrame::buildFlexRayCmdGetParamAll(quint8 category)
{
    QByteArray raw;
    char header = 0xE4;
    char action = 0x03;

    raw.append(header);
    raw.append(action);
    raw.append(category);

    return raw;
}

QByteArray XCmdFrame::buildFlexRayCmdSetParam(quint8 category, quint8 id, quint64 value)
{
    QByteArray raw;
    char header = 0xE4;
    char action = 0x03;

    raw.append(header);
    raw.append(action);
    raw.append(category);
    raw.append(id);

    if (category == eFrPcCluster) {
        switch (id)
        {
            case eFrCp_gColdstartAttempts:
            case eFrCp_gdActionPointOffset:
            case eFrCp_gdCASRxLowMax:
            case eFrCp_gdDynamicSlotIdlePhase:
            case eFrCp_gdMinislot:
            case eFrCp_gdMinislotActionPointOffset:
            case eFrCp_gdSymbolWindow:
            case eFrCp_gdTSSTransmitter:
            case eFrCp_gdWakeupSymbolRxIdle:
            case eFrCp_gdWakeupSymbolRxLow:
            case eFrCp_gdWakeupSymbolTxIdle:
            case eFrCp_gdWakeupSymbolTxLow:
            case eFrCp_gListenNoise:
            case eFrCp_gMaxWithoutClockCorrectionFatal:
            case eFrCp_gMaxWithoutClockCorrectionPassive:
            case eFrCp_gPayloadLengthStatic:
            case eFrCp_gSyncNodeMax:
            case eFrCp_gNetworkManagementVectorLength:
                raw.append(static_cast<quint8>(value));
                break;
            case eFrCp_gdStaticSlot:
            case eFrCp_gdWakeupSymbolRxWindow:
            case eFrCp_gMacroPerCycle:
            case eFrCp_gNumberOfMinislots:
            case eFrCp_gNumberOfStaticSlots:
            case eFrCp_gOffsetCorrectionStart:
                raw.append(Utils::Base::ux2ByteArray(value, 2));
                break;
            default:
                qDebug() << "buildFlexRayCmdSetParam: unsupport clustere id";
                break;
        }
    } else { // eFrPcNode
        switch (id)
        {
            case eFrNp_pAllowHaltDueToClock:
            case eFrNp_pAllowPassiveToActive:
            case eFrNp_pClusterDriftDamping:
            case eFrNp_pDecodingCorrection:
            case eFrNp_pDelayCompensation_A:
            case eFrNp_pDelayCompensation_B:
            case eFrNp_pExternOffsetCorrection:
            case eFrNp_pExternRateCorrection:
            case eFrNp_pKeySlotUsedForStartup:
            case eFrNp_pKeySlotUsedForSync:
            case eFrNp_pMacroInitialOffset_A:
            case eFrNp_pMacroInitialOffset_B:
            case eFrNp_pMicroInitialOffset_A:
            case eFrNp_pMicroInitialOffset_B:
            case eFrNp_pSingleSlotEnabled:
            case eFrNp_pWakeupChannel:
            case eFrNp_pWakeupPattern:
            case eFrNp_pPayloadLengthDynMax:
                raw.append(static_cast<quint8>(value));
                break;
            case eFrNp_pdAcceptedStartupRange:
            case eFrNp_pKeySlotId:
            case eFrNp_pLatestTx:
            case eFrNp_pOffsetCorrectionOut:
            case eFrNp_pRateCorrectionOut:
                raw.append(Utils::Base::ux2ByteArray(value, 2));
                break;
            case eFrNp_pdListenTimeout:
            case eFrNp_pMicroPerCycle:
                raw.append(Utils::Base::ux2ByteArray(value, 4));
                break;
            default:
                qDebug() << "buildFlexRayCmdSetParam: unsupport node id";
                break;
        }
    }

    return raw;
}

QByteArray XCmdFrame::buildCfgCmdGetEthIpSettings()
{
    QByteArray raw;
    char header = 0x08;
    char id = 0xc5;

    raw.append(header);
    raw.append(id);

    return raw;
}

QByteArray XCmdFrame::buildCfgCmdGetEthPortSettings()
{
    QByteArray raw;
    char header = 0x08;
    char id = 0xc6;

    raw.append(header);
    raw.append(id);

    return raw;
}

QByteArray XCmdFrame::buildCfgCmdSetEthIpSettings(quint32 ip, quint32 subMask, quint32 gateWay)
{
    QByteArray raw;
    QDataStream stream(&raw, QIODevice::WriteOnly);
    quint8 header = 0x08;
    quint8 id = 0xc5;
    quint16 cmd = (header << 8) | id;

    stream << cmd << ip << subMask << gateWay;

    return raw;
}

QByteArray XCmdFrame::buildCfgCmdSetEthPortSettings(quint16 port)
{
    QByteArray raw;
    QDataStream stream(&raw, QIODevice::WriteOnly);
    quint8 header = 0x08;
    quint8 id = 0xc6;
    quint16 cmd = (header << 8) | id;

    stream << cmd << port;

    return raw;
}

QByteArray XCmdFrame::buildISOTPGetTransmitSetting(int chn)
{
    QByteArray raw;
    char header = (chn == 0) ? 0xC4 : 0xCC;
    char id = 0x06;

    raw.append(header);
    raw.append(id);

    return raw;
}

QByteArray XCmdFrame::buildISOTPGetReceiveSetting(int chn)
{
    QByteArray raw;
    char header = (chn == 0)?0xC4:0xCC;
    char id = 0x07;

    raw.append(header);
    raw.append(id);

    return raw;
}

QByteArray XCmdFrame::buildISOTPGetFlwCtrlSetting(int chn)
{
    QByteArray raw;
    char header = (chn == 0) ? 0xC4 : 0xCC;
    char id = 0x08;

    raw.append(header);
    raw.append(id);

    return raw;
}
