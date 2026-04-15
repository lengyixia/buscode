
#ifndef IENGINECOMMPROTOCOL_H
#define IENGINECOMMPROTOCOL_H

#include <QList>
#include <QVariant>
#include <GlobalDefine.h>

#include "WbChnMessage.h"

//USB通信协议层打包
#define MAXFRAMSIZE 512
#define DATALENGSIZE 2
#define HEADSIZE 2
#define TAILSIZE 2
#define OPERATIONSIZE 2
#define MAX_DATA_LENG MAXFRAMSIZE-HEADSIZE-DATALENGSIZE-OPERATIONSIZE-TAILSIZE
#define USER_MAX_DATA_LENG MAXFRAMSIZE-HEADSIZE-DATALENGSIZE-TAILSIZE

#define MAX_TX_BUFFER_COUNT 2100
#define MAX_TX_OVER_COUNT 100

#define XINLIX_MAX_PACK_SIZE_WRITE_TO_DEV 4096
#define UDP_MAX_PACK_SIZE_WRITE_TO_DEV 8192
#define FTUSB_MAX_PACK_SIZE_WRITE_TO_DEV 1024

extern const QByteArray endOfFrame;
extern const QByteArray startOfFrame;
extern const int StartFrameSize;
extern const int EndFrameSize;
extern const int headLeng;
class Wizbus4CommProtocol  //WIZBUS4 USB层通信协议封装
{
public:
    Wizbus4CommProtocol();
    //解析和封装和下位机通信数据函数
    //解析下位机数据函数放在 canconnection类
    static void packDataToDev(QByteArray &data  /*原始数据*/
                                        , uchar version   /*协议版本*/
                                        , bool isSeprate  /*是否分片包*/
                                        , bool hasnext    /*是否有后续包*/
                                        , uchar sequce  /*分片包序号*/
                                        );
    static void packDataToDev(PByteArr &data  /*原始数据*/
                              , uchar version   /*协议版本*/
                              , bool isSeprate  /*是否分片包*/
                              , bool hasnext    /*是否有后续包*/
                              , uchar sequce  /*分片包序号*/
                              );
private:

};

class Wizbus3USBCommProtocol  //WIZBUS3 USB层通信协议封装
{
public:
    Wizbus3USBCommProtocol();
    //解析和封装和下位机通信数据函数
    //解析下位机数据函数放在 canconnection类
    static void packDataToDev(const
                              QByteArray &data  /*原始数据*/
                              ,QByteArray& ret
                              );

    static void packDataToDev(PByteArr &data  /*原始数据*/
                              ,PByteArr& ret
                              );
    static void packDataToDev(QByteArray &data  /*原始数据*/

                              );
private:

};

//和用户层通信协议格式：FF AA 2字节长度 data FF BB
class UserCommProtocol  //与上位机通信封装
{
public:
    //解析和封装和上位机通信数据
    // static void unpackDataFromUser(const QByteArray& data,size_t start,size_t leng, QList<PByteArr> &ret,QByteArray& left);
    static void analysisDataFromUser(QByteArray& sorcedata, UserSendDataArray &ret);
    static void packedFuncData(Function func,IEngFunction func2 ,const QByteArray &data,QByteArray& dest);
    static void packedDataToUser(const PDeviceMsg &msg, QByteArray& dest);
    static void packedSomeIpDataToUser(const QByteArray &SomeIpData, QByteArray& dest);
private:
    static void packedDataToUser(QByteArray& data);
};

#endif // IENGINECOMMPROTOCOL_H
