#include <QCoreApplication>

#include "spxlib.h"
#include <QDebug>
#include <QTime>
#include <QThread>
#include "spxl_can.h"
#include "spxl_lin.h"
#include "spxlnetwork.h"

int main1(int argc, char *argv[])
{
    QCoreApplication a(argc, argv);
    int ret = 0;

    ret = spxl_init();
    qDebug() << "spxl_init" << ret;

    char libVersion[4096];
    ret = spxl_get_libversion(libVersion, 4096);
    qDebug() << "spxl_get_libversion" << ret;
    qDebug() << "libVersion" << libVersion;

    xl_device_t deviceList[255];
    size_t count = 255;
    ret = spxl_find_alldevs(deviceList, &count);
    qDebug() << "spxl_find_alldevs" << ret << "count" << count;
    qDebug() << deviceList[0].serial;

    ret = spxl_open(&deviceList[0]);
    qDebug() << "spxl_open" << ret;

//    ret = spxl_set_canfd_options(&deviceList[0], 0, false, false, 500000, 160000);
//    qDebug() << "spxl_set_canfd_options" << ret;

//    ret = spxl_set_canfd_options(&deviceList[0], 1, false, false, 500000, 160000);
//    qDebug() << "spxl_set_canfd_options" << ret;

//    ret = spxl_set_canfd_options(&deviceList[0], 2, true, true, 500000, 2000000);
//    qDebug() << "spxl_set_canfd_options" << ret;

//    ret = spxl_set_canfd_options(&deviceList[0], 3, true, true, 500000, 2000000);
//    qDebug() << "spxl_set_canfd_options" << ret;

//    ret = spxl_set_canfd_options(&deviceList[0], 4, true, true, 800000, 1250000);
//    qDebug() << "spxl_set_canfd_options" << ret;

//    ret = spxl_set_canfd_options(&deviceList[0], 5, true, true, 800000, 1250000);
//    qDebug() << "spxl_set_canfd_options" << ret;


//    c_uint8_t enable, brsEnable;
//    c_int64_t arsBaudrate, dataBaudrate;
//    ret = spxl_get_canfd_options(&deviceList[0], 0, &enable, &brsEnable, &arsBaudrate, &dataBaudrate);
//    qDebug() << "spxl_get_canfd_options" << ret;
//    qDebug() << "enable: " << enable << "brsEnable" << brsEnable << "arsBaudrate" << arsBaudrate << "dataBaudrate" << dataBaudrate;

//    ret = spxl_get_canfd_options(&deviceList[0], 1, &enable, &brsEnable, &arsBaudrate, &dataBaudrate);
//    qDebug() << "spxl_get_canfd_options" << ret;
//    qDebug() << "enable: " << enable << "brsEnable" << brsEnable << "arsBaudrate" << arsBaudrate << "dataBaudrate" << dataBaudrate;

//    ret = spxl_get_canfd_options(&deviceList[0], 2, &enable, &brsEnable, &arsBaudrate, &dataBaudrate);
//    qDebug() << "spxl_get_canfd_options" << ret;
//    qDebug() << "enable: " << enable << "brsEnable" << brsEnable << "arsBaudrate" << arsBaudrate << "dataBaudrate" << dataBaudrate;

//    ret = spxl_get_canfd_options(&deviceList[0], 3, &enable, &brsEnable, &arsBaudrate, &dataBaudrate);
//    qDebug() << "spxl_get_canfd_options" << ret;
//    qDebug() << "enable: " << enable << "brsEnable" << brsEnable << "arsBaudrate" << arsBaudrate << "dataBaudrate" << dataBaudrate;

//    ret = spxl_get_canfd_options(&deviceList[0], 4, &enable, &brsEnable, &arsBaudrate, &dataBaudrate);
//    qDebug() << "spxl_get_canfd_options" << ret;
//    qDebug() << "enable: " << enable << "brsEnable" << brsEnable << "arsBaudrate" << arsBaudrate << "dataBaudrate" << dataBaudrate;

//    ret = spxl_get_canfd_options(&deviceList[0], 5, &enable, &brsEnable, &arsBaudrate, &dataBaudrate);
//    qDebug() << "spxl_get_canfd_options" << ret;
//    qDebug() << "enable: " << enable << "brsEnable" << brsEnable << "arsBaudrate" << arsBaudrate << "dataBaudrate" << dataBaudrate;

//    char deviceVersion[4096];
//    ret = spxl_get_version(&deviceList[0], deviceVersion, 4096);
//    qDebug() << "spxl_get_version" << ret;
//    qDebug() << "deviceVersion" << deviceVersion;

//    ret = spxl_get_can_baudrate(&deviceList[0], 0, &dataBaudrate);
//    qDebug() << "spxl_get_can_baudrate" << ret;
//    qDebug() << "dataBaudrate" << dataBaudrate;

//    ret = spxl_get_can_baudrate(&deviceList[0], 1, &dataBaudrate);
//    qDebug() << "spxl_get_can_baudrate" << ret;
//    qDebug() << "dataBaudrate" << dataBaudrate;

//    ret = spxl_get_can_baudrate(&deviceList[0], 2, &dataBaudrate);
//    qDebug() << "spxl_get_can_baudrate" << ret;
//    qDebug() << "dataBaudrate" << dataBaudrate;

//    ret = spxl_get_can_baudrate(&deviceList[0], 3, &dataBaudrate);
//    qDebug() << "spxl_get_can_baudrate" << ret;
//    qDebug() << "dataBaudrate" << dataBaudrate;

//    ret = spxl_get_can_baudrate(&deviceList[0], 4, &dataBaudrate);
//    qDebug() << "spxl_get_can_baudrate" << ret;
//    qDebug() << "dataBaudrate" << dataBaudrate;

//    ret = spxl_get_can_baudrate(&deviceList[0], 5, &dataBaudrate);
//    qDebug() << "spxl_get_can_baudrate" << ret;
//    qDebug() << "dataBaudrate" << dataBaudrate;

////    ret = spxl_set_can_baudrate(&deviceList[0], 0, 50000);
////    qDebug() << "spxl_set_can_baudrate" << ret;

////    ret = spxl_set_can_baudrate(&deviceList[0], 1, 50000);
////    qDebug() << "spxl_set_can_baudrate" << ret;

////    ret = spxl_set_can_baudrate(&deviceList[0], 2, 100000);
////    qDebug() << "spxl_set_can_baudrate" << ret;

////    ret = spxl_set_can_baudrate(&deviceList[0], 3, 100000);
////    qDebug() << "spxl_set_can_baudrate" << ret;

////    ret = spxl_set_can_baudrate(&deviceList[0], 4, 125000);
////    qDebug() << "spxl_set_can_baudrate" << ret;

////    ret = spxl_set_can_baudrate(&deviceList[0], 5, 125000);
////    qDebug() << "spxl_set_can_baudrate" << ret;

//    xl_msg_can_t customCanMsg[10];
//    c_uint8_t custData1[4] = {0x1, 0x2, 0x3, 0x4};
//    customCanMsg[0].netInstance = 1;
//    customCanMsg[0].netProtocol = PROTOCOL_T::BusCAN;
//    customCanMsg[0].flags.B.is_can_fd = false;
//    customCanMsg[0].arbid = 0x1;
//    customCanMsg[0].data = custData1;
//    customCanMsg[0].length = 4;

//    customCanMsg[1].netInstance = 1;
//    customCanMsg[1].netProtocol = PROTOCOL_T::BusCAN;
//    customCanMsg[1].flags.B.is_can_fd = false;
//    customCanMsg[1].arbid = 0x2;
//    customCanMsg[1].data = custData1;
//    customCanMsg[1].length = 4;

//    ret = spxl_transmit(&deviceList[0], (xl_msg_t*)&customCanMsg[0]);
//    qDebug() << "spxl_transmit" << ret;

//    ret = spxl_transmit(&deviceList[0], (xl_msg_t*)&customCanMsg[1]);
//    qDebug() << "spxl_transmit" << ret;

//    xl_pmsg_t periodicMessage[3];
//    periodicMessage[0].id = 0x11;
//    periodicMessage[0].netInstance = 1;
//    periodicMessage[0].netProtocol = PROTOCOL_T::BusCAN;
//    periodicMessage[0].index = 0;
//    periodicMessage[0].enable = true;
//    periodicMessage[0].delay = 300;
//    periodicMessage[0].period = 30;
//    periodicMessage[0].isFD = true;
//    periodicMessage[0].data[0] = 0x11;
//    periodicMessage[0].data[1] = 0x22;
//    periodicMessage[0].data[2] = 0x33;
//    periodicMessage[0].data[3] = 0x44;
//    periodicMessage[0].length = 4;

//    periodicMessage[1].id = 0x22;
//    periodicMessage[1].netInstance = 2;
//    periodicMessage[1].netProtocol = PROTOCOL_T::BusCAN;
//    periodicMessage[1].index = 0;
//    periodicMessage[1].enable = true;
//    periodicMessage[1].delay = 300;
//    periodicMessage[1].period = 30;
//    periodicMessage[1].isFD = true;
//    periodicMessage[1].data[0] = 0x55;
//    periodicMessage[1].data[1] = 0x66;
//    periodicMessage[1].data[2] = 0x77;
//    periodicMessage[1].data[3] = 0x88;
//    periodicMessage[1].length = 4;

//    periodicMessage[2].id = 0x33;
//    periodicMessage[2].netInstance = 3;
//    periodicMessage[2].netProtocol = PROTOCOL_T::BusCAN;
//    periodicMessage[2].index = 0;
//    periodicMessage[2].enable = true;
//    periodicMessage[2].delay = 300;
//    periodicMessage[2].period = 30;
//    periodicMessage[2].isFD = true;
//    periodicMessage[2].data[0] = 0x21;
//    periodicMessage[2].data[1] = 0x22;
//    periodicMessage[2].data[2] = 0x23;
//    periodicMessage[2].data[3] = 0x24;
//    periodicMessage[2].length = 4;

//    ret = spxl_set_periodic_message(&deviceList[0], &periodicMessage[0]);
//    qDebug() << "spxl_set_periodic_message" << ret;

//    ret = spxl_set_periodic_message(&deviceList[0], &periodicMessage[1]);
//    qDebug() << "spxl_set_periodic_message" << ret;

//    ret = spxl_set_periodic_message(&deviceList[0], &periodicMessage[2]);
//    qDebug() << "spxl_set_periodic_message" << ret;

//    ret = spxl_enable_periodic_message(&deviceList[0], 0, true, PROTOCOL_T::BusCAN, 1);
//    qDebug() << "spxl_enable_periodic_message" << ret;

//    ret = spxl_enable_periodic_message(&deviceList[0], 0, true, PROTOCOL_T::BusCAN, 2);
//    qDebug() << "spxl_enable_periodic_message" << ret;

//    ret = spxl_enable_periodic_message(&deviceList[0], 0, true, PROTOCOL_T::BusCAN, 3);
//    qDebug() << "spxl_enable_periodic_message" << ret;


//    ret = spxl_delete_periodic_message(&deviceList[0], 0, PROTOCOL_T::BusCAN, 1);
//    qDebug() << "spxl_delete_periodic_message" << ret;

//    QThread::msleep(10000);

//    ret = spxl_delete_periodic_message_all(&deviceList[0], PROTOCOL_T::BusCAN, 1);
//    ret = spxl_delete_periodic_message_all(&deviceList[0], PROTOCOL_T::BusCAN, 2);
//    ret = spxl_delete_periodic_message_all(&deviceList[0], PROTOCOL_T::BusCAN, 3);
//    qDebug() << "spxl_delete_periodic_message" << ret;

//    ret = spxl_isotp_enable(&deviceList[0], 0);
//    qDebug() << "spxl_isotp_enable" << ret;
//    ret = spxl_isotp_enable(&deviceList[0], 1);
//    qDebug() << "spxl_isotp_enable" << ret;
//    ret = spxl_isotp_enable(&deviceList[0], 2);
//    qDebug() << "spxl_isotp_enable" << ret;
//    ret = spxl_isotp_enable(&deviceList[0], 3);
//    qDebug() << "spxl_isotp_enable" << ret;
//    ret = spxl_isotp_enable(&deviceList[0], 4);
//    qDebug() << "spxl_isotp_enable" << ret;
//    ret = spxl_isotp_enable(&deviceList[0], 5);
//    qDebug() << "spxl_isotp_enable" << ret;

//    ret = spxl_isotp_configure(&deviceList[0], 0, 1, 2, 0, 0);
//    qDebug() << "spxl_isotp_configure" << ret;

//    ret = spxl_isotp_set_padding(&deviceList[0], 0, 4, 0x33, 0x44);
//    qDebug() << "spxl_isotp_set_padding" << ret;

//    c_uint8_t requestData[2] = {0x10, 0x01};
//    c_uint8_t responseData[255] = {0};
//    c_uint32_t responseLen = 255;
//    ret = spxl_isotp_request(&deviceList[0], 0, requestData, 2, responseData, &responseLen, 3000);
//    qDebug() << "spxl_isotp_request" << ret;
//    qDebug() << responseLen;
//    qDebug() << "respose data" << QByteArray::fromRawData((char*)responseData, responseLen).toHex().toUpper();




//    xl_msg_fr_t frMsg;
//    frMsg.netInstance = 0;
//    frMsg.netProtocol = PROTOCOL_T::BusFLEXRAY;
//    static QString msgName = "SdsBackBoneFr03";
//    QByteArray byteArray = QByteArray::fromHex("0001000150000000000000000000000000000000000000000000000000000000");
//    frMsg.name = msgName.toUtf8().data();
//    frMsg.length = 32;
//    frMsg.data = (c_uint8_t*)byteArray.data();
//    frMsg.offset = 6;
//    frMsg.slotId = 0x0b;
//    frMsg.txMode = 1;
//    frMsg.repetition = 16;
//    ret = spxl_transmit(&deviceList[0], (xl_msg_t*)(&frMsg));
//    qDebug() << "spxl_transmit" << ret;

    QByteArray linMsg1 = QByteArray::fromHex("0001020304");
    QByteArray canMsg1 = QByteArray::fromHex("01020304");
    xl_msg_t linMsg[4];
    ((xl_msg_lin_t*)&linMsg[0])->id = 0x12;
    ((xl_msg_lin_t*)&linMsg[0])->netInstance = 0;
    ((xl_msg_lin_t*)&linMsg[0])->netProtocol = PROTOCOL_T::BusLIN;
    ((xl_msg_lin_t*)&linMsg[0])->data = (c_uint8_t*)linMsg1.constData();
    ((xl_msg_lin_t*)&linMsg[0])->length = 5;

    ((xl_msg_can_t*)&linMsg[1])->arbid = 0x02;
    ((xl_msg_can_t*)&linMsg[1])->data = (c_uint8_t*)canMsg1.constData();
    ((xl_msg_can_t*)&linMsg[1])->length = 4;
    ((xl_msg_can_t*)&linMsg[1])->netInstance = 0;
    ((xl_msg_can_t*)&linMsg[1])->netProtocol = PROTOCOL_T::BusCAN;
    ((xl_msg_can_t*)&linMsg[1])->flags.B.is_can_fd = true;
    ret = spxl_transmit(&deviceList[0], &linMsg[0]);
    qDebug() << "spxl_transmit" << ret;
    ret = spxl_transmit(&deviceList[0], &linMsg[1]);
    qDebug() << "spxl_transmit" << ret;


    xl_msg_t xlMsgs[255];
    c_uint32_t recvCounts = 255;

    ret = spxl_receive(&deviceList[0], xlMsgs, &recvCounts, 3000);
    qDebug() << "spxl_receive" << ret;

    qDebug() << "recvCounts" << recvCounts;
    for (int i = 0; i < recvCounts; i++)
    {
        switch (xlMsgs[i].netProtocol) {
        case PROTOCOL_T::BusCAN:
        {
            xl_msg_can_t *tmpCanMsg = (xl_msg_can_t*)(&xlMsgs[i]);
            qDebug() << tmpCanMsg->tx << tmpCanMsg->bus << QByteArray((char*)tmpCanMsg->data, tmpCanMsg->length).toHex().toUpper()
                     << tmpCanMsg->flags.B.is_can_fd << tmpCanMsg->timestamp << tmpCanMsg->netInstance << tmpCanMsg->netProtocol;
            break;
        }
        case PROTOCOL_T::BusLIN:
        {
            xl_msg_lin_t *tmpLinMsg = (xl_msg_lin_t *)(&xlMsgs[i]);
            qDebug() << "Protocol" << tmpLinMsg->id
                     << tmpLinMsg->tx << tmpLinMsg->bus
                     << tmpLinMsg->timestamp << QByteArray((char*)tmpLinMsg->data, tmpLinMsg->length).toHex().toUpper();

        }
        }
    }

    xl_pmsg_t xlPmsgs[255];
    xlPmsgs[0].id = 0x11;
    memcpy(xlPmsgs[0].data, linMsg1.constData(), linMsg1.size());
    xlPmsgs[0].delay = 100;
    xlPmsgs[0].index = 0;
    xlPmsgs[0].enable = true;
    xlPmsgs[0].length = 5;
    xlPmsgs[0].period = 100;
    xlPmsgs[0].netInstance = 0;
    xlPmsgs[0].netProtocol = PROTOCOL_T::BusLIN;
    ret = spxl_set_periodic_message(&deviceList[0], &xlPmsgs[0]);
    ret = spxl_enable_periodic_message(&deviceList[0], 0, 1, xlPmsgs[0].netProtocol, xlPmsgs[0].netInstance);
    ret = spxl_delete_periodic_message_all(&deviceList[0],  xlPmsgs[0].netProtocol,  xlPmsgs[0].netInstance);

    NetId netId;
    netId.m_instance = 1;
    netId.m_protocol = PROTOCOL_T::BusLIN;
    xl_filter_t filter;
    filter.filterMode = 0;
    filter.filterType = 0;
    filter.filterPara1 = 0x1;
    filter.filterPara2 = 0x3;
    ret = spxl_set_recv_filter(&deviceList[0], &netId, &filter);
    qDebug() << "spxl_set_recv_filter" << ret;

    ((xl_msg_lin_t*)&linMsg[0])->id = 0x1;
    ret = spxl_transmit(&deviceList[0], &linMsg[0]);
    qDebug() << "spxl_transmit" << ret;

    ((xl_msg_lin_t*)&linMsg[0])->id = 0x2;
    ret = spxl_transmit(&deviceList[0], &linMsg[0]);
    qDebug() << "spxl_transmit" << ret;

    ((xl_msg_lin_t*)&linMsg[0])->id = 0x3;
    ret = spxl_transmit(&deviceList[0], &linMsg[0]);
    qDebug() << "spxl_transmit" << ret;

    ((xl_msg_lin_t*)&linMsg[0])->id = 0x4;
    ret = spxl_transmit(&deviceList[0], &linMsg[0]);
    qDebug() << "spxl_transmit" << ret;

    ((xl_msg_lin_t*)&linMsg[0])->id = 0x5;
    ret = spxl_transmit(&deviceList[0], &linMsg[0]);
    qDebug() << "spxl_transmit" << ret;

    recvCounts = 255;
    ret = spxl_receive(&deviceList[0], xlMsgs, &recvCounts, 10000);
    qDebug() << "spxl_receive" << ret;

    qDebug() << "recvCounts" << recvCounts;
    for (int i = 0; i < recvCounts; i++)
    {
        switch (xlMsgs[i].netProtocol) {
        case PROTOCOL_T::BusCAN:
        {
            xl_msg_can_t *tmpCanMsg = (xl_msg_can_t*)(&xlMsgs[i]);
            qDebug() << tmpCanMsg->tx << tmpCanMsg->bus << QByteArray((char*)tmpCanMsg->data, tmpCanMsg->length).toHex().toUpper()
                     << tmpCanMsg->flags.B.is_can_fd << tmpCanMsg->timestamp << tmpCanMsg->netInstance << tmpCanMsg->netProtocol;
            break;
        }
        case PROTOCOL_T::BusLIN:
        {
            xl_msg_lin_t *tmpLinMsg = (xl_msg_lin_t *)(&xlMsgs[i]);
            qDebug() << tmpLinMsg->id << tmpLinMsg->tx << tmpLinMsg->bus << QByteArray((char*)tmpLinMsg->data, tmpLinMsg->length).toHex().toUpper()
                     << tmpLinMsg->timestamp << tmpLinMsg->netInstance << tmpLinMsg->netProtocol;
            qDebug() << "Protocol" << tmpLinMsg->id
                     << tmpLinMsg->tx << tmpLinMsg->bus
                     << tmpLinMsg->timestamp << QByteArray((char*)tmpLinMsg->data, tmpLinMsg->length).toHex().toUpper();

        }
        }
    }
    recvCounts = 255;
    ret = spxl_receive(&deviceList[0], xlMsgs, &recvCounts, 10000);
    qDebug() << "spxl_receive" << ret;

    qDebug() << "recvCounts" << recvCounts;
    for (int i = 0; i < recvCounts; i++)
    {
        switch (xlMsgs[i].netProtocol) {
        case PROTOCOL_T::BusCAN:
        {
            xl_msg_can_t *tmpCanMsg = (xl_msg_can_t*)(&xlMsgs[i]);
            qDebug() << tmpCanMsg->tx << tmpCanMsg->bus << QByteArray((char*)tmpCanMsg->data, tmpCanMsg->length).toHex().toUpper()
                     << tmpCanMsg->flags.B.is_can_fd << tmpCanMsg->timestamp << tmpCanMsg->netInstance << tmpCanMsg->netProtocol;
            break;
        }
        case PROTOCOL_T::BusLIN:
        {
            xl_msg_lin_t *tmpLinMsg = (xl_msg_lin_t *)(&xlMsgs[i]);
            qDebug() << tmpLinMsg->id << tmpLinMsg->tx << tmpLinMsg->bus << QByteArray((char*)tmpLinMsg->data, tmpLinMsg->length).toHex().toUpper()
                     << tmpLinMsg->timestamp << tmpLinMsg->netInstance << tmpLinMsg->netProtocol;

        }
        }
    }

    c_uint8_t type = 0;
    c_uint8_t mode = 0;
    c_uint32_t para1 = 0x1, para2 = 0x2;
    ret = spxl_change_chn_filter(&deviceList[0], &netId, &type, &mode, &para1, &para2);
    qDebug() << "spxl_change_chn_filter" << ret;

    ((xl_msg_lin_t*)&linMsg[0])->id = 0x1;
    ret = spxl_transmit(&deviceList[0], &linMsg[0]);
    qDebug() << "spxl_transmit" << ret;

    ((xl_msg_lin_t*)&linMsg[0])->id = 0x2;
    ret = spxl_transmit(&deviceList[0], &linMsg[0]);
    qDebug() << "spxl_transmit" << ret;

    ((xl_msg_lin_t*)&linMsg[0])->id = 0x3;
    ret = spxl_transmit(&deviceList[0], &linMsg[0]);
    qDebug() << "spxl_transmit" << ret;

    ((xl_msg_lin_t*)&linMsg[0])->id = 0x4;
    ret = spxl_transmit(&deviceList[0], &linMsg[0]);
    qDebug() << "spxl_transmit" << ret;

    ((xl_msg_lin_t*)&linMsg[0])->id = 0x5;
    ret = spxl_transmit(&deviceList[0], &linMsg[0]);
    qDebug() << "spxl_transmit" << ret;


    c_uint32_t messageCount = 0;
    ret = spxl_get_channel_message_count(&deviceList[0], &netId, &messageCount);
    qDebug() << "spxl_get_channel_message_count" << ret;
    qDebug() << "messageCount" << messageCount;

    QThread::sleep(10);

    HANDLE handle;
    ret = spxl_open_blf_log_file("C:\\SelfDemo\\demo.blf", handle);
    qDebug() << "spxl_open_blf_log_file" << ret;



    xl_msg_t recvByChannels[255];
    c_uint32_t recvNums = 255;
    ret = spxl_recv_by_chn(&deviceList[0], &netId, recvByChannels, &recvNums, 10000);
    qDebug() << "spxl_recv_by_chn" << ret;
    qDebug() << "recvNums" << recvNums;
    for (int i = 0; i < recvNums; i++)
    {
        switch (recvByChannels[i].netProtocol) {
        case PROTOCOL_T::BusCAN:
        {
            xl_msg_can_t *tmpCanMsg = (xl_msg_can_t*)(&recvByChannels[i]);
            qDebug() << tmpCanMsg->tx << tmpCanMsg->bus << QByteArray((char*)tmpCanMsg->data, tmpCanMsg->length).toHex().toUpper()
                     << tmpCanMsg->flags.B.is_can_fd << tmpCanMsg->timestamp << tmpCanMsg->netInstance << tmpCanMsg->netProtocol;
            break;
        }
        case PROTOCOL_T::BusLIN:
        {
            xl_msg_lin_t *tmpLinMsg = (xl_msg_lin_t *)(&recvByChannels[i]);
            ret = spxl_save_one_lin_frame(handle, &recvByChannels[i]);
            qDebug() << "spxl_save_one_lin_frame" << ret;
            qDebug() << tmpLinMsg->id << tmpLinMsg->tx << tmpLinMsg->bus << QByteArray((char*)tmpLinMsg->data, tmpLinMsg->length).toHex().toUpper()
                     << tmpLinMsg->timestamp << tmpLinMsg->netInstance << tmpLinMsg->netProtocol;

        }
        }
    }
    recvCounts = 255;
    ret = spxl_receive(&deviceList[0], xlMsgs, &recvCounts, 10000);
    qDebug() << "spxl_receive" << ret;
    qDebug() << "recvCounts" << recvCounts;
    for (int i = 0; i < recvCounts; i++)
    {
        switch (xlMsgs[i].netProtocol) {
        case PROTOCOL_T::BusCAN:
        {
            xl_msg_can_t *tmpCanMsg = (xl_msg_can_t*)(&xlMsgs[i]);
            qDebug() << tmpCanMsg->tx << tmpCanMsg->bus << QByteArray((char*)tmpCanMsg->data, tmpCanMsg->length).toHex().toUpper()
                     << tmpCanMsg->flags.B.is_can_fd << tmpCanMsg->timestamp << tmpCanMsg->netInstance << tmpCanMsg->netProtocol;
            break;
        }
        case PROTOCOL_T::BusLIN:
        {
            xl_msg_lin_t *tmpLinMsg = (xl_msg_lin_t *)(&xlMsgs[i]);
            qDebug() << tmpLinMsg->id << tmpLinMsg->tx << tmpLinMsg->bus << QByteArray((char*)tmpLinMsg->data, tmpLinMsg->length).toHex().toUpper()
                     << tmpLinMsg->timestamp << tmpLinMsg->netInstance << tmpLinMsg->netProtocol;

        }
        }
    }
    ret = spxl_close_blf_log_file(handle);
    qDebug() << "spxl_close_blf_log_file" << ret;

    return a.exec();
}

int main2(int argc, char *argv[])
{
    int ret = spxl_init();
    qDebug() << "spxl_init" << ret;

    xl_device_t deviceList[255];
    size_t deviceCount = 255;
    ret = spxl_find_alldevs(deviceList, &deviceCount);
    qDebug() << "spxl_find_alldevs" << ret;

    ret = spxl_open(&deviceList[0]);
    qDebug() << "spxl_open" << ret;

    QByteArray dataArray = QByteArray::fromHex("11223344");
    ret = spxl_send_can_msg(&deviceList[0], 0, 0x11, (c_uint8_t*)dataArray.data(), dataArray.size(), true);
    qDebug() << "spxl_send_can_msg" << ret;


}

int main3(int argc, char *argv[])
{
    int ret = spxl_init();
    qDebug() << "spxl_init" << ret;

    xl_device_t deviceList[255];
    size_t deviceCount = 255;
    ret = spxl_find_alldevs(deviceList, &deviceCount);
    qDebug() << "spxl_find_alldevs" << ret;

    ret = spxl_open(&deviceList[0]);
    qDebug() << "spxl_open" << ret;

    QByteArray slaveData1 = QByteArray::fromHex("112233");
    ret = spxl_set_lin_slave_data(&deviceList[0], 0, 0x11, (c_uint8_t*)slaveData1.data(), slaveData1.size());
    qDebug() << "spxl_set_lin_slave_data" << ret;

    ret = spxl_set_lin_slave_data(&deviceList[0], 0, 0x22, (c_uint8_t*)slaveData1.data(), slaveData1.size());
    qDebug() << "spxl_set_lin_slave_data" << ret;

    ret = spxl_lin_master_send_head(&deviceList[0], 0, 0x11);
    qDebug() << "spxl_lin_master_send_head" << ret;

    ret = spxl_lin_master_send_head(&deviceList[0], 0, 0x11);
    qDebug() << "spxl_lin_master_send_head" << ret;

    ret = spxl_lin_master_send_head(&deviceList[0], 0, 0x22);
    qDebug() << "spxl_lin_master_send_head" << ret;

    QThread::sleep(10);

    ret =spxl_removeAll_lin_slave_data(&deviceList[0], 0);
    qDebug() << "spxl_removeAll_lin_slave_data" << ret;

    ret = spxl_lin_master_send_head(&deviceList[0], 0, 0x11);
    qDebug() << "spxl_lin_master_send_head" << ret;

    ret = spxl_lin_master_send_head(&deviceList[0], 0, 0x22);
    qDebug() << "spxl_lin_master_send_head" << ret;

    QThread::sleep(10);
}

int main(int argc, char *argv[])
{
    int ret = spxl_init();
    qDebug() << "spxl_init" << ret;

    xl_device_t activingDevices[255];
    size_t activingDeviceNum = 255;
    ret = spxl_find_alldevs(activingDevices, &activingDeviceNum);
    qDebug() << "Activing Devices: ";
    for (int i = 0; i < activingDeviceNum; i++)
    {
        qDebug() << activingDevices[i].serial;
    }
    xl_device_t *canDevice = nullptr;
    xl_device_t *linDevice = nullptr;
    for (int i = 0; i < activingDeviceNum; i++)
    {
        if (activingDevices[i].serial == "WB5A6666")
        {
            canDevice = &activingDevices[i];
        }
        else if (activingDevices[i].serial == "WBMHG1235")
        {
            linDevice = &activingDevices[i];
        }
    }
    if (!canDevice || linDevice)
    {
        qDebug() << "Activing Device Error";
        return -1;
    }

    // 给CAN3设置10条周期性消息
    xl_pmsg_t canPeriodicMsgs[5];
    canPeriodicMsgs[0].id = 0x1;
    memcpy(canPeriodicMsgs[0].data, QByteArray::fromHex("01020304").data(), 4);
    canPeriodicMsgs[0].isFD = false;
    canPeriodicMsgs[0].delay = 1000;
    canPeriodicMsgs[0].index = 0;
    canPeriodicMsgs[0].enable = true;
    canPeriodicMsgs[0].length = 4;
    canPeriodicMsgs[0].period = 1000;
    canPeriodicMsgs[0].netInstance = 0;
    canPeriodicMsgs[0].netProtocol = SPXL_PROTOCOL_CAN;

    ret = spxl_set_periodic_message(canDevice, canPeriodicMsgs);
    if (ret)
    {
        qDebug() << "spxl_set_periodic_message" << ret;
    }

    canPeriodicMsgs[1].id = 0x2;
    memcpy(canPeriodicMsgs[1].data, QByteArray::fromHex("01020304").data(), 4);
    canPeriodicMsgs[1].isFD = false;
    canPeriodicMsgs[1].delay = 1000;
    canPeriodicMsgs[1].index = 1;
    canPeriodicMsgs[1].enable = true;
    canPeriodicMsgs[1].length = 4;
    canPeriodicMsgs[1].period = 1000;
    canPeriodicMsgs[1].netInstance = 0;
    canPeriodicMsgs[1].netProtocol = SPXL_PROTOCOL_CAN;

    ret = spxl_set_periodic_message(canDevice, canPeriodicMsgs + 1);
    if (ret)
    {
        qDebug() << "spxl_set_periodic_message" << ret;
    }

    canPeriodicMsgs[2].id = 0x3;
    memcpy(canPeriodicMsgs[2].data, QByteArray::fromHex("01020304").data(), 4);
    canPeriodicMsgs[2].isFD = false;
    canPeriodicMsgs[2].delay = 1000;
    canPeriodicMsgs[2].index = 2;
    canPeriodicMsgs[2].enable = true;
    canPeriodicMsgs[2].length = 4;
    canPeriodicMsgs[2].period = 1000;
    canPeriodicMsgs[2].netInstance = 0;
    canPeriodicMsgs[2].netProtocol = SPXL_PROTOCOL_CAN;

    ret = spxl_set_periodic_message(canDevice, canPeriodicMsgs + 2);
    if (ret)
    {
        qDebug() << "spxl_set_periodic_message" << ret;
    }

    canPeriodicMsgs[3].id = 0x4;
    memcpy(canPeriodicMsgs[3].data, QByteArray::fromHex("01020304010203040102030401020304010203040102030401020304010203040102030401020304010203040102030401020304010203040102030401020304").data(), 64);
    canPeriodicMsgs[3].isFD = true;
    canPeriodicMsgs[3].delay = 1000;
    canPeriodicMsgs[3].index = 3;
    canPeriodicMsgs[3].enable = true;
    canPeriodicMsgs[3].length = 64;
    canPeriodicMsgs[3].period = 1000;
    canPeriodicMsgs[3].netInstance = 0;
    canPeriodicMsgs[3].netProtocol = SPXL_PROTOCOL_CANFD;

    ret = spxl_set_periodic_message(canDevice, canPeriodicMsgs + 3);
    if (ret)
    {
        qDebug() << "spxl_set_periodic_message" << ret;
    }

    canPeriodicMsgs[4].id = 0x5;
    memcpy(canPeriodicMsgs[4].data, QByteArray::fromHex("01020304010203040102030401020304010203040102030401020304010203040102030401020304010203040102030401020304010203040102030401020304").data(), 64);
    canPeriodicMsgs[4].isFD = true;
    canPeriodicMsgs[4].delay = 1000;
    canPeriodicMsgs[4].index = 4;
    canPeriodicMsgs[4].enable = true;
    canPeriodicMsgs[4].length = 64;
    canPeriodicMsgs[4].period = 1000;
    canPeriodicMsgs[4].netInstance = 0;
    canPeriodicMsgs[4].netProtocol = SPXL_PROTOCOL_CANFD;

    ret = spxl_set_periodic_message(canDevice, canPeriodicMsgs + 4);
    if (ret)
    {
        qDebug() << "spxl_set_periodic_message" << ret;
    }

    // lin1通道设置4条周期性消息
    xl_pmsg_t linPeriodicMsgs[5];
    linPeriodicMsgs[0].id = 0x1;
    memcpy(linPeriodicMsgs[0].data, QByteArray::fromHex("01020304").data(), 4);
    linPeriodicMsgs[0].delay = 1000;
    linPeriodicMsgs[0].index = 0;
    linPeriodicMsgs[0].enable = true;
    linPeriodicMsgs[0].length = 4;
    linPeriodicMsgs[0].period = 1000;
    linPeriodicMsgs[0].netInstance = 0;
    linPeriodicMsgs[0].netProtocol = SPXL_PROTOCOL_LIN;

    ret = spxl_set_periodic_message(linDevice, linPeriodicMsgs);
    if (ret)
        qDebug() << "spxl_set_periodic_message" << ret;

    linPeriodicMsgs[1].id = 0x2;
    memcpy(linPeriodicMsgs[1].data, QByteArray::fromHex("01020304").data(), 4);
    linPeriodicMsgs[1].delay = 1000;
    linPeriodicMsgs[1].index = 0;
    linPeriodicMsgs[1].enable = true;
    linPeriodicMsgs[1].length = 4;
    linPeriodicMsgs[1].period = 1000;
    linPeriodicMsgs[1].netInstance = 0;
    linPeriodicMsgs[1].netProtocol = SPXL_PROTOCOL_LIN;

    ret = spxl_set_periodic_message(linDevice, linPeriodicMsgs + 1);
    if (ret)
        qDebug() << "spxl_set_periodic_message" << ret;

    linPeriodicMsgs[2].id = 0x3;
    memcpy(linPeriodicMsgs[2].data, QByteArray::fromHex("01020304").data(), 4);
    linPeriodicMsgs[2].delay = 1000;
    linPeriodicMsgs[2].index = 0;
    linPeriodicMsgs[2].enable = true;
    linPeriodicMsgs[2].length = 4;
    linPeriodicMsgs[2].period = 1000;
    linPeriodicMsgs[2].netInstance = 0;
    linPeriodicMsgs[2].netProtocol = SPXL_PROTOCOL_LIN;

    ret = spxl_set_periodic_message(linDevice, linPeriodicMsgs + 2);
    if (ret)
        qDebug() << "spxl_set_periodic_message" << ret;

    linPeriodicMsgs[3].id = 0x4;
    memcpy(linPeriodicMsgs[3].data, QByteArray::fromHex("01020304").data(), 4);
    linPeriodicMsgs[3].delay = 1000;
    linPeriodicMsgs[3].index = 0;
    linPeriodicMsgs[3].enable = true;
    linPeriodicMsgs[3].length = 4;
    linPeriodicMsgs[3].period = 1000;
    linPeriodicMsgs[3].netInstance = 0;
    linPeriodicMsgs[3].netProtocol = SPXL_PROTOCOL_LIN;

    ret = spxl_set_periodic_message(linDevice, linPeriodicMsgs + 3);
    if (ret)
        qDebug() << "spxl_set_periodic_message" << ret;

    linPeriodicMsgs[4].id = 0x5;
    memcpy(linPeriodicMsgs[4].data, QByteArray::fromHex("01020304").data(), 4);
    linPeriodicMsgs[4].delay = 1000;
    linPeriodicMsgs[4].index = 0;
    linPeriodicMsgs[4].enable = true;
    linPeriodicMsgs[4].length = 4;
    linPeriodicMsgs[4].period = 1000;
    linPeriodicMsgs[4].netInstance = 0;
    linPeriodicMsgs[4].netProtocol = SPXL_PROTOCOL_LIN;

    ret = spxl_set_periodic_message(linDevice, linPeriodicMsgs + 4);
    if (ret)
        qDebug() << "spxl_set_periodic_message" << ret;


}
