#include <QCoreApplication>

#include "spxlib.h"
#include <QDebug>
#include <QTime>
#include <QThread>
#include "spxl_can.h"
#include "spxl_lin.h"
#include "spxlnetwork.h"
/*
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

static c_uint8_t canDataBuf[10][64] = {0};
static c_uint8_t linDataBuf[10][64] = {0};

void sendCanMsg(xl_device_t *device)
{
    xl_msg_can_t canPeriodicMsgs[10];
    // 索引0：CAN类型
    canPeriodicMsgs[0].arbid = 0x1;
    canPeriodicMsgs[0].bus = 1;
    QByteArray data0 = QByteArray::fromHex("01020304");
    memcpy(canDataBuf[0], data0.data(), data0.length());
    canPeriodicMsgs[0].data = canDataBuf[0];
    canPeriodicMsgs[0].tx = 1;
    canPeriodicMsgs[0].flags.B.is_can_fd = false;
    canPeriodicMsgs[0].length = 4;
    canPeriodicMsgs[0].netInstance = 1;
    canPeriodicMsgs[0].netProtocol = SPXL_PROTOCOL_CAN;

    // 索引1：CAN FD类型
    canPeriodicMsgs[1].arbid = 0x2;
    canPeriodicMsgs[1].bus = 1;
    QByteArray data1 = QByteArray::fromHex("112233445566778899AABBCCDDEEFF");
    memcpy(canDataBuf[1], data1.data(), data1.length());
    canPeriodicMsgs[1].data = canDataBuf[1];
    canPeriodicMsgs[1].tx = 1;
    canPeriodicMsgs[1].flags.B.is_can_fd = true;
    canPeriodicMsgs[1].length = 16;
    canPeriodicMsgs[1].netInstance = 1;
    canPeriodicMsgs[1].netProtocol = SPXL_PROTOCOL_CANFD;

    // 索引2：CAN类型
    canPeriodicMsgs[2].arbid = 0x3;
    canPeriodicMsgs[2].bus = 1;
    QByteArray data2 = QByteArray::fromHex("0A0B0C0D0E0F");
    memcpy(canDataBuf[2], data2.data(), data2.length());
    canPeriodicMsgs[2].data = canDataBuf[2];
    canPeriodicMsgs[2].tx = 1;
    canPeriodicMsgs[2].flags.B.is_can_fd = false;
    canPeriodicMsgs[2].length = 6;
    canPeriodicMsgs[2].netInstance = 1;
    canPeriodicMsgs[2].netProtocol = SPXL_PROTOCOL_CAN;

    // 索引3：CAN FD类型
    canPeriodicMsgs[3].arbid = 0x4;
    canPeriodicMsgs[3].bus = 1;
    QByteArray data3 = QByteArray::fromHex("FEDCBA98765432100123456789ABCDEF");
    memcpy(canDataBuf[3], data3.data(), data3.length());
    canPeriodicMsgs[3].data = canDataBuf[3];
    canPeriodicMsgs[3].tx = 1;
    canPeriodicMsgs[3].flags.B.is_can_fd = true;
    canPeriodicMsgs[3].length = 16;
    canPeriodicMsgs[3].netInstance = 1;
    canPeriodicMsgs[3].netProtocol = SPXL_PROTOCOL_CANFD;

    // 索引4：CAN类型
    canPeriodicMsgs[4].arbid = 0x5;
    canPeriodicMsgs[4].bus = 1;
    QByteArray data4 = QByteArray::fromHex("889900AA");
    memcpy(canDataBuf[4], data4.data(), data4.length());
    canPeriodicMsgs[4].data = canDataBuf[4];
    canPeriodicMsgs[4].tx = 1;
    canPeriodicMsgs[4].flags.B.is_can_fd = false;
    canPeriodicMsgs[4].length = 4;
    canPeriodicMsgs[4].netInstance = 1;
    canPeriodicMsgs[4].netProtocol = SPXL_PROTOCOL_CAN;

    // 索引5：CAN FD类型
    canPeriodicMsgs[5].arbid = 0x6;
    canPeriodicMsgs[5].bus = 1;
    QByteArray data5 = QByteArray::fromHex("1234567890ABCDEF1122334455667788");
    memcpy(canDataBuf[5], data5.data(), data5.length());
    canPeriodicMsgs[5].data = canDataBuf[5];
    canPeriodicMsgs[5].tx = 1;
    canPeriodicMsgs[5].flags.B.is_can_fd = true;
    canPeriodicMsgs[5].length = 20;
    canPeriodicMsgs[5].netInstance = 1;
    canPeriodicMsgs[5].netProtocol = SPXL_PROTOCOL_CANFD;

    // 索引6：CAN类型
    canPeriodicMsgs[6].arbid = 0x7;
    canPeriodicMsgs[6].bus = 1;
    QByteArray data6 = QByteArray::fromHex("0011223344556677");
    memcpy(canDataBuf[6], data6.data(), data6.length());
    canPeriodicMsgs[6].data = canDataBuf[6];
    canPeriodicMsgs[6].tx = 1;
    canPeriodicMsgs[6].flags.B.is_can_fd = false;
    canPeriodicMsgs[6].length = 8;
    canPeriodicMsgs[6].netInstance = 1;
    canPeriodicMsgs[6].netProtocol = SPXL_PROTOCOL_CAN;

    // 索引7：CAN FD类型
    canPeriodicMsgs[7].arbid = 0x8;
    canPeriodicMsgs[7].bus = 1;
    QByteArray data7 = QByteArray::fromHex("ABCDEF0123456789876543210FEDCBA");
    memcpy(canDataBuf[7], data7.data(), data7.length());
    canPeriodicMsgs[7].data = canDataBuf[7];
    canPeriodicMsgs[7].tx = 1;
    canPeriodicMsgs[7].flags.B.is_can_fd = true;
    canPeriodicMsgs[7].length = 24;
    canPeriodicMsgs[7].netInstance = 1;
    canPeriodicMsgs[7].netProtocol = SPXL_PROTOCOL_CANFD;

    // 索引8：CAN类型
    canPeriodicMsgs[8].arbid = 0x9;
    canPeriodicMsgs[8].bus = 1;
    QByteArray data8 = QByteArray::fromHex("55667788");
    memcpy(canDataBuf[8], data8.data(), data8.length());
    canPeriodicMsgs[8].data = canDataBuf[8];
    canPeriodicMsgs[8].tx = 1;
    canPeriodicMsgs[8].flags.B.is_can_fd = false;
    canPeriodicMsgs[8].length = 4;
    canPeriodicMsgs[8].netInstance = 1;
    canPeriodicMsgs[8].netProtocol = SPXL_PROTOCOL_CAN;

    // 索引9：CAN FD类型
    canPeriodicMsgs[9].arbid = 0xA;
    canPeriodicMsgs[9].bus = 1;
    QByteArray data9 = QByteArray::fromHex("000102030405060708090A0B0C0D0E0F");
    memcpy(canDataBuf[9], data9.data(), data9.length());
    canPeriodicMsgs[9].data = canDataBuf[9];
    canPeriodicMsgs[9].tx = 1;
    canPeriodicMsgs[9].flags.B.is_can_fd = true;
    canPeriodicMsgs[9].length = 16;
    canPeriodicMsgs[9].netInstance = 1;
    canPeriodicMsgs[9].netProtocol = SPXL_PROTOCOL_CANFD;

    xl_msg_lin_t linMsg[10];
    // 索引0：基础示例（你提供的初始值）
    linMsg[0].id = 0x1;
    linMsg[0].tx = 1;
    linMsg[0].bus = 1;
    QByteArray dt0 = QByteArray::fromHex("112233");
    memcpy(linDataBuf[0], dt0.data(), dt0.length());
    linMsg[0].data = linDataBuf[0];
    linMsg[0].length = 3;
    linMsg[0].netInstance = 1;
    linMsg[0].netProtocol = SPXL_PROTOCOL_LIN;

    // 索引1：LIN ID=0x2，数据长度4
    linMsg[1].id = 0x2;
    linMsg[1].tx = 1;
    linMsg[1].bus = 1;
    QByteArray dt1 = QByteArray::fromHex("44556677");
    memcpy(linDataBuf[1], dt1.data(), dt1.length());
    linMsg[1].data = linDataBuf[1];
    linMsg[1].length = 4;
    linMsg[1].netInstance = 1;
    linMsg[1].netProtocol = SPXL_PROTOCOL_LIN;

    // 索引2：LIN ID=0x3，数据长度2
    linMsg[2].id = 0x3;
    linMsg[2].tx = 1;
    linMsg[2].bus = 1;
    QByteArray dt2 = QByteArray::fromHex("8899");
    memcpy(linDataBuf[2], dt2.data(), dt2.length());
    linMsg[2].data = linDataBuf[2];
    linMsg[2].length = 2;
    linMsg[2].netInstance = 1;
    linMsg[2].netProtocol = SPXL_PROTOCOL_LIN;

    // 索引3：LIN ID=0x4，数据长度8（LIN最大长度）
    linMsg[3].id = 0x4;
    linMsg[3].tx = 1;
    linMsg[3].bus = 1;
    QByteArray dt3 = QByteArray::fromHex("0011223344556677");
    memcpy(linDataBuf[3], dt3.data(), dt3.length());
    linMsg[3].data = linDataBuf[3];
    linMsg[3].length = 8;
    linMsg[3].netInstance = 1;
    linMsg[3].netProtocol = SPXL_PROTOCOL_LIN;

    // 索引4：LIN ID=0x5，数据长度1
    linMsg[4].id = 0x5;
    linMsg[4].tx = 1;
    linMsg[4].bus = 1;
    QByteArray dt4 = QByteArray::fromHex("AA");
    memcpy(linDataBuf[4], dt4.data(), dt4.length());
    linMsg[4].data = linDataBuf[4];
    linMsg[4].length = 1;
    linMsg[4].netInstance = 1;
    linMsg[4].netProtocol = SPXL_PROTOCOL_LIN;

    // 索引5：LIN ID=0x6，数据长度5
    linMsg[5].id = 0x6;
    linMsg[5].tx = 1;
    linMsg[5].bus = 1;
    QByteArray dt5 = QByteArray::fromHex("BBCCDDEEFF");
    memcpy(linDataBuf[5], dt5.data(), dt5.length());
    linMsg[5].data = linDataBuf[5];
    linMsg[5].length = 5;
    linMsg[5].netInstance = 1;
    linMsg[5].netProtocol = SPXL_PROTOCOL_LIN;

    // 索引6：LIN ID=0x7，数据长度6
    linMsg[6].id = 0x7;
    linMsg[6].tx = 1;
    linMsg[6].bus = 1;
    QByteArray dt6 = QByteArray::fromHex("1234567890AB");
    memcpy(linDataBuf[6], dt6.data(), dt6.length());
    linMsg[6].data = linDataBuf[6];
    linMsg[6].length = 6;
    linMsg[6].netInstance = 1;
    linMsg[6].netProtocol = SPXL_PROTOCOL_LIN;

    // 索引7：LIN ID=0x8，数据长度7
    linMsg[7].id = 0x8;
    linMsg[7].tx = 1;
    linMsg[7].bus = 1;
    QByteArray dt7 = QByteArray::fromHex("FEDCBA98765432");
    memcpy(linDataBuf[7], dt7.data(), dt7.length());
    linMsg[7].data = linDataBuf[7];
    linMsg[7].length = 7;
    linMsg[7].netInstance = 1;
    linMsg[7].netProtocol = SPXL_PROTOCOL_LIN;

    // 索引8：LIN ID=0x9，数据长度3
    linMsg[8].id = 0x9;
    linMsg[8].tx = 1;
    linMsg[8].bus = 1;
    QByteArray dt8 = QByteArray::fromHex("010203");
    memcpy(linDataBuf[8], dt8.data(), dt8.length());
    linMsg[8].data = linDataBuf[8];
    linMsg[8].length = 3;
    linMsg[8].netInstance = 1;
    linMsg[8].netProtocol = SPXL_PROTOCOL_LIN;

    // 索引9：LIN ID=0xA，数据长度4
    linMsg[9].id = 0xA;
    linMsg[9].tx = 1;
    linMsg[9].bus = 1;
    QByteArray dt9 = QByteArray::fromHex("99887766");
    memcpy(linDataBuf[9], dt9.data(), dt9.length());
    linMsg[9].data = linDataBuf[9];
    linMsg[9].length = 4;
    linMsg[9].netInstance = 1;
    linMsg[9].netProtocol = SPXL_PROTOCOL_LIN;

    int index = 0;
    int ret = 0;
    while(1)
    {
        QThread::msleep(20);
        ret = spxl_transmit(device, (xl_msg_t*)&canPeriodicMsgs[index]);
        qDebug() << "spxl_transmit" << ret;
        ret = spxl_transmit(device, (xl_msg_t*)&linMsg[index++]);
        qDebug() << "spxl_transmit" << ret;
        if (index > 9)
            index = 0;
    }
}

void recvCanMsg(xl_device_t *device)
{
    while(1)
    {
        xl_msg_t recvMsgs[1024];
        c_uint32_t recvCount = 1024;
        int ret = spxl_receive(device, recvMsgs, &recvCount, 3000);
        qDebug() << "spxl_receive" << ret;
        if (!ret)
        {
            for (int i = 0; i < recvCount; i++)
            {
                switch (recvMsgs[i].netProtocol) {
                case SPXL_PROTOCOL_CAN:
                case SPXL_PROTOCOL_CANFD:
                {
                    const auto &&recvMsg = (xl_msg_can_t*)&recvMsgs[i];
                    qDebug() << recvMsg->tx << recvMsg->bus << recvMsg->dlc << QByteArray::fromHex(QByteArray((const char *)recvMsg->data, recvMsg->length)).toHex().toUpper()
                             << recvMsg->timestamp << recvMsg->netInstance << recvMsg->netProtocol;
                }break;

                case SPXL_PROTOCOL_LIN:
                {
                    const auto &&recvMsg = (xl_msg_lin_t*)&recvMsgs[i];
                    qDebug() << recvMsg->id << recvMsg->tx << recvMsg->bus << QByteArray::fromHex(QByteArray((const char *)recvMsg->data, recvMsg->length)).toHex().toUpper()
                             << recvMsg->timestamp << recvMsg->netInstance << recvMsg->netProtocol;
                }break;
                }
            }
        }
    }

}

void sendDoCanRequest(xl_device_t *device)
{

    int ret = spxl_isotp_configure(device, 0, 0x11, 0x22, 0, 0);
    qDebug() << "spxl_isotp_configure" << ret;

    ret = spxl_isotp_enable(device, 0);
    qDebug() << "spxl_isotp_enable" << ret;

    c_uint8_t request[8][64];
    QByteArray data1 = QByteArray::fromHex("1001");
    memcpy(request[0], data1.data(), data1.size());
    QByteArray data2 = QByteArray::fromHex("2701");
    memcpy(request[1], data2.data(), data2.size());
    QByteArray data3 = QByteArray::fromHex("1003");
    memcpy(request[2], data3.data(), data3.size());

    int index = 0;
    while(1)
    {
        c_uint8_t responseData[255] = {0};
        c_uint32_t responseLen = 255;
        ret = spxl_isotp_request(device, 0, request[index++], 2, responseData, &responseLen, 3000);
        qDebug() << "spxl_isotp_request" << ret;
        qDebug() << "respose data" << QByteArray::fromHex(QByteArray((char*)responseData, responseLen)).toHex().toUpper();
        if (index > 2)
            index = 0;
    }


}

int main4(int argc, char *argv[])
{
    QCoreApplication a(argc, argv);
    int ret = spxl_init();
    if (ret)
    {
        qDebug() << "spxl_init" << ret;
        return -1;
    }

    xl_device_t xldevices[255];
    size_t deviceCount = 255;
    ret = spxl_find_alldevs(xldevices, &deviceCount);
    if (ret)
    {
        qDebug() << "spxl_find_alldevs" << ret;
        return -1;
    }

    ret = spxl_open(&xldevices[0]);
    if (ret)
    {
        qDebug() << "spxl_open" << ret;
        return -1;
    }

    QByteArray data1 = QByteArray::fromHex("0102030405060708");
    xl_msg_fr_t xlMsgs[3];
    xlMsgs[0].netInstance = 0;
    xlMsgs[0].netProtocol = SPXL_PROTOCOL_FR;
    memcpy(canDataBuf[0], data1.data(), data1.size());
    xlMsgs[0].data = canDataBuf[0];
    xlMsgs[0].length = 8;
    xlMsgs[0].offset = 4;
    xlMsgs[0].slotId = 0x10;
    xlMsgs[0].repetition = 16;
    xlMsgs[0].channel |= 0x1;
    xlMsgs[0].txMode = 1;
//    xlMsgs[0].channel |= (0x1);

    ret = spxl_transmit(&xldevices[0], (xl_msg_t*)(&xlMsgs[0]));
    if (ret)
    {
        qDebug() << "spxl_transmit" << ret;
        return -1;
    }


    xl_msg_t recvxlMsgs[255];
    c_uint32_t recvCount = 255;
    ret = spxl_receive(&xldevices[0], recvxlMsgs, &recvCount, 3000);
    if (ret)
    {
        qDebug() << "spxl_receive" << ret;
        return -1;
    }
    qDebug() << "spxl_receive" << recvCount;

    for (int i = 0; i < recvCount; i++)
    {
        auto *frMsg = (xl_msg_fr_t*)(recvxlMsgs + i);
        qDebug() << frMsg->tx << frMsg->bus << QByteArray::fromRawData((char*)frMsg->data, frMsg->length).toHex().toUpper()
                 << frMsg->flags.B.is_frflag_nf << frMsg->flags.B.is_frflag_pp << frMsg->flags.B.is_frflag_sync << frMsg->flags.B.is_frflag_startup
                 << frMsg->offset << frMsg->slotId << frMsg->txMode << frMsg->channel << frMsg->timestamp << frMsg->cycleCount;
    }

//    recvCount = 255;
//    NetId netId;
//    netId.m_instance = 0;
//    netId.m_protocol = SPXL_PROTOCOL_CAN;
//    ret = spxl_recv_by_chn(&xldevices[0], &netId, recvxlMsgs, &recvCount, 3000);
//    if (ret)
//    {
//        qDebug() << "spxl_recv_by_chn" << ret;
//        return -1;
//    }
//    for (int i = 0; i < recvCount; i++)
//    {
//        auto *canMsg = (xl_msg_can_t*)(recvxlMsgs + i);
//        qDebug() << canMsg->tx << canMsg->bus << canMsg->dlc <<  QByteArray((char*)canMsg->data, canMsg->length).toHex().toUpper()
//                 << canMsg->arbid << canMsg->length << canMsg->timestamp << canMsg->netInstance << canMsg->netProtocol;
//    }

//    ret = spxl_send_can_msg(&xldevices[0], 0, 3 , canDataBuf[0], 8, 3000);
//    if (ret)
//    {
//        qDebug() << "spxl_send_can_msg" << ret;
//        return -1;
//    }
    return a.exec();
}
*/
#include <QDateTime>
static c_uint8_t canDataBuf[10][64] = {0};
int main(int argc, char *argv[])
{
    qDebug() << "dsajlkdsa";
    QCoreApplication a(argc, argv);
    int ret = spxl_init();
    if (ret)
    {
        qDebug() << "spxl_init" << ret;
        return -1;
    }

//    xl_device_t xldevices[255];
//    size_t deviceCount = 255;
//    ret = spxl_find_alldevs(xldevices, &deviceCount);
//    if (ret)
//    {
//        qDebug() << "spxl_find_alldevs" << ret;
//        return -1;
//    }

//    ret = spxl_open(&xldevices[0]);
//    if (ret)
//    {
//        qDebug() << "spxl_open" << ret;
//        return -1;
//    }
//        NetId netId;
//    netId.m_protocol = SPXL_PROTOCOL_CAN;

    HANDLE handle;
    ret = spxl_open_blf_log_file("C:\\Users\\guang-ma\\Desktop\\testabcd.blf", handle);
    if (ret)
        return -1;
    int num = 10;
    while(num--)
    {
        for (int i = 0; i < 255; i ++)
        {
            xl_msg_can_t msgCan;
            msgCan.arbid = 0x1;
            msgCan.length = 4;
            QByteArray tmpArray1 = QByteArray::fromHex("55667788");
            memcpy(canDataBuf[0], tmpArray1.data(), tmpArray1.size());
            msgCan.data = canDataBuf[0];
            msgCan.netInstance = 0;
            msgCan.netProtocol = SPXL_PROTOCOL_CAN;
            int ret = spxl_save_one_can_frame(handle, (xl_msg_t*)&msgCan);
            qDebug() << "spxl_save_one_can_frame" << ret;
        }
         int ret = spxl_flush_blf_log_file(handle);
         qDebug() << "spxl_flush_blf_log_file" << ret;

    }



//    xl_filter_t filter;
//    filter.filterMode = 1;
//    filter.filterType = 0;
//    filter.filterPara1 = 0x1;
//    filter.filterPara2 = 0x3;
////    ret = spxl_set_recv_filter(&xldevices[0], &netId, &filter);
//    if (ret)
//    {
//        qDebug() << "spxl_set_recv_filter" << ret;
//    }

//    netId.m_protocol = SPXL_PROTOCOL_LIN;
//    netId.m_instance = 1;
////    ret = spxl_set_recv_filter(&xldevices[0], &netId, &filter);

//    QThread::sleep(2);

//    xl_msg_can_t msgCan[255];
//    msgCan[0].arbid = 0x1;
//    msgCan[0].length = 4;
//    QByteArray tmpArray1 = QByteArray::fromHex("11223344");
//    memcpy(canDataBuf[0], tmpArray1.data(), tmpArray1.size());
//    msgCan[0].data = canDataBuf[0];
//    msgCan[0].netInstance = 0;
//    msgCan[0].netProtocol = SPXL_PROTOCOL_CAN;
//    ret = spxl_transmit(&xldevices[0], (xl_msg_t*)msgCan);
//    qDebug() << "spxl_transmit" << ret;

//    msgCan[1].arbid = 0x2;
//    msgCan[1].length = 4;
//    QByteArray tmpArray2 = QByteArray::fromHex("11223344");
//    memcpy(canDataBuf[1], tmpArray2.data(), tmpArray2.size());
//    msgCan[1].data = canDataBuf[1];
//    msgCan[1].netInstance = 0;
//    msgCan[1].netProtocol = SPXL_PROTOCOL_CAN;
//    ret = spxl_transmit(&xldevices[0], (xl_msg_t*)msgCan + 1);

//    msgCan[2].arbid = 0x3;
//    msgCan[2].length = 4;
//    QByteArray tmpArray3 = QByteArray::fromHex("11223344");
//    memcpy(canDataBuf[2], tmpArray3.data(), tmpArray3.size());
//    msgCan[2].data = canDataBuf[2];
//    msgCan[2].netInstance = 0;
//    msgCan[2].netProtocol = SPXL_PROTOCOL_CAN;
//    ret = spxl_transmit(&xldevices[0], (xl_msg_t*)msgCan + 2);

//    msgCan[3].arbid = 0x4;
//    msgCan[3].length = 4;
//    QByteArray tmpArray4 = QByteArray::fromHex("11223344");
//    memcpy(canDataBuf[3], tmpArray4.data(), tmpArray4.size());
//    msgCan[3].data = canDataBuf[3];
//    msgCan[3].netInstance = 0;
//    msgCan[3].netProtocol = SPXL_PROTOCOL_CAN;
//    ret = spxl_transmit(&xldevices[0], (xl_msg_t*)msgCan + 3);

//    xl_msg_lin_t linMsgs[255];
//    linMsgs[0].id = 0x1;
//    QByteArray linArray0 = QByteArray::fromHex("11223344");
//    memcpy(linDataBuf[0], linArray0.data(), linArray0.size());
//    linMsgs[0].data = linDataBuf[0];
//    linMsgs[0].length = 4;
//    linMsgs[0].netInstance = 0;
//    linMsgs[0].netProtocol = SPXL_PROTOCOL_LIN;
//    ret = spxl_transmit(&xldevices[0], (xl_msg_t*)linMsgs);

//    linMsgs[1].id = 0x2;
//    QByteArray linArray1 = QByteArray::fromHex("11223344");
//    memcpy(linDataBuf[1], linArray1.data(), linArray1.size());
//    linMsgs[1].data = linDataBuf[1];
//    linMsgs[1].length = 4;
//    linMsgs[1].netInstance = 0;
//    linMsgs[1].netProtocol = SPXL_PROTOCOL_LIN;
//    ret = spxl_transmit(&xldevices[0], (xl_msg_t*)linMsgs + 1);

//    linMsgs[2].id = 0x3;
//    QByteArray linArray2 = QByteArray::fromHex("11223344");
//    memcpy(linDataBuf[2], linArray2.data(), linArray2.size());
//    linMsgs[2].data = linDataBuf[2];
//    linMsgs[2].length = 4;
//    linMsgs[2].netInstance = 0;
//    linMsgs[2].netProtocol = SPXL_PROTOCOL_LIN;
//    ret = spxl_transmit(&xldevices[0], (xl_msg_t*)linMsgs + 2);

//    linMsgs[3].id = 0x4;
//    QByteArray linArray3 = QByteArray::fromHex("11223344");
//    memcpy(linDataBuf[3], linArray3.data(), linArray3.size());
//    linMsgs[3].data = linDataBuf[3];
//    linMsgs[3].length = 4;
//    linMsgs[3].netInstance = 0;
//    linMsgs[3].netProtocol = SPXL_PROTOCOL_LIN;
//    ret = spxl_transmit(&xldevices[0], (xl_msg_t*)linMsgs + 3);

//    QThread::sleep(3);
//    netId.m_protocol = SPXL_PROTOCOL_CAN;
//    c_uint32_t chnMsgCount = 0;
//    ret = spxl_get_channel_message_count(&xldevices[0], &netId, &chnMsgCount);
//    qDebug() << "chnMsgCount" << chnMsgCount;


//    ret = spxl_clear_channel_message(&xldevices[0], &netId);

//    xl_msg_t xlMsgs[255];
//    c_uint32_t msgCount = 255;

//    ret = spxl_recv_by_chn(&xldevices[0], &netId, xlMsgs, &msgCount, 5000);
//    qDebug() << "msgCount" << msgCount;

//    char version[255];
//    spxl_get_version(&xldevices[0], version, 255);
//    qDebug() << "version" << QString(version);

//    xl_pmsg_t periodicMessgae[6];
//    periodicMessgae[0].id = 0x1;
//    periodicMessgae[0].isFD= true;
//    periodicMessgae[0].delay = 100;
//    periodicMessgae[0].index = 0;
//    periodicMessgae[0].enable = true;
//    memcpy(periodicMessgae[0].data, canDataBuf[0], 64);
//    periodicMessgae[0].period = 100;
//    periodicMessgae[0].netInstance = 0;
//    periodicMessgae[0].netProtocol = SPXL_PROTOCOL_CANFD;
//    periodicMessgae[0].length = 4;
//    ret = spxl_set_periodic_message(&xldevices[0], periodicMessgae);

//    periodicMessgae[1].id = 0x2;
//    periodicMessgae[1].delay = 100;
//    periodicMessgae[1].index = 1;
//    periodicMessgae[1].enable = true;
//    memcpy(periodicMessgae[1].data, canDataBuf[1], 64);
//    periodicMessgae[1].period = 100;
//    periodicMessgae[1].netInstance = 0;
//    periodicMessgae[1].netProtocol = SPXL_PROTOCOL_CAN;
//    periodicMessgae[1].length = 4;
//    ret = spxl_set_periodic_message(&xldevices[0], periodicMessgae + 1);

//    periodicMessgae[2].id = 0x3;
//    periodicMessgae[2].delay = 100;
//    periodicMessgae[2].index = 2;
//    periodicMessgae[2].enable = true;
//    memcpy(periodicMessgae[2].data, canDataBuf[2], 64);
//    periodicMessgae[2].period = 100;
//    periodicMessgae[2].netInstance = 0;
//    periodicMessgae[2].netProtocol = SPXL_PROTOCOL_CAN;
//    periodicMessgae[2].length = 4;
//    ret = spxl_set_periodic_message(&xldevices[0], periodicMessgae + 2);

//    periodicMessgae[3].id = 0x1;
//    periodicMessgae[3].delay = 100;
//    periodicMessgae[3].index = 0;
//    periodicMessgae[3].enable = true;
//    memcpy(periodicMessgae[3].data, linDataBuf[0], 64);
//    periodicMessgae[3].period = 100;
//    periodicMessgae[3].netInstance = 0;
//    periodicMessgae[3].netProtocol = SPXL_PROTOCOL_LIN;
//    periodicMessgae[3].length = 4;
//    ret = spxl_set_periodic_message(&xldevices[0], periodicMessgae + 3);

//    periodicMessgae[4].id = 0x2;
//    periodicMessgae[4].delay = 100;
//    periodicMessgae[4].index = 1;
//    periodicMessgae[4].enable = true;
//    memcpy(periodicMessgae[4].data, linDataBuf[1], 64);
//    periodicMessgae[4].period = 100;
//    periodicMessgae[4].netInstance = 0;
//    periodicMessgae[4].netProtocol = SPXL_PROTOCOL_LIN;
//    periodicMessgae[4].length = 4;
//    ret = spxl_set_periodic_message(&xldevices[0], periodicMessgae + 4);

//    periodicMessgae[5].id = 0x3;
//    periodicMessgae[5].delay = 100;
//    periodicMessgae[5].index = 2;
//    periodicMessgae[5].enable = true;
//    memcpy(periodicMessgae[5].data, linDataBuf[2], 64);
//    periodicMessgae[5].period = 100;
//    periodicMessgae[5].netInstance = 0;
//    periodicMessgae[5].netProtocol = SPXL_PROTOCOL_LIN;
//    periodicMessgae[5].length = 4;
//    ret = spxl_set_periodic_message(&xldevices[0], periodicMessgae + 5);

//    ret = spxl_enable_periodic_message(&xldevices[0], 0, false, SPXL_PROTOCOL_CAN, 0);
//    ret = spxl_enable_periodic_message(&xldevices[0], 1, false, SPXL_PROTOCOL_CAN, 0);
//    ret = spxl_enable_periodic_message(&xldevices[0], 2, false, SPXL_PROTOCOL_CAN, 0);

//    ret = spxl_enable_periodic_message(&xldevices[0], 0, false, SPXL_PROTOCOL_LIN, 0);
//    ret = spxl_enable_periodic_message(&xldevices[0], 1, false, SPXL_PROTOCOL_LIN, 0);
//    ret = spxl_enable_periodic_message(&xldevices[0], 2, false, SPXL_PROTOCOL_LIN, 0);

//    xl_pmsg_t psmgs[255];
//    int periodicCount = 255;
//    ret = spxl_get_periodic_messages(&xldevices[0], psmgs, &periodicCount, SPXL_PROTOCOL_LIN, 0);
//    for (int i = 0; i < periodicCount; i++)
//    {
//        qDebug() << psmgs[i].id << QByteArray::fromRawData(psmgs[i].data, psmgs[i].length).toHex()
//                 << psmgs[i].index << psmgs[i].enable << psmgs[i].period << psmgs[i].netInstance << psmgs[i].netProtocol;
//    }
//    qDebug() << "periodicCount" << periodicCount;
//    periodicCount = 255;
//    ret = spxl_get_periodic_messages(&xldevices[0], psmgs, &periodicCount, SPXL_PROTOCOL_CAN, 0);
//    for (int i = 0; i < periodicCount; i++)
//    {
//        qDebug() << psmgs[i].id << QByteArray::fromRawData(psmgs[i].data, psmgs[i].length).toHex()
//                 << psmgs[i].index << psmgs[i].enable << psmgs[i].period << psmgs[i].netInstance << psmgs[i].netProtocol;
//    }


    return 0;
}

