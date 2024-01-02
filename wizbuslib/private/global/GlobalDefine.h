#ifndef GLOBALDEFINE_H
#define GLOBALDEFINE_H
#include <string>
#include <vector>
#include <list>

typedef std::vector<uint8_t> wbByteArray;

#define DEBUG(x)  std::cout<<x<<std::endl

#define MAX_RESPONSE_TIME 1000

typedef enum WizbusProtocol:unsigned char{
    WizbusCAN=0xA0,
    WizbusISO15765 =0xA2, //CAN诊断
    WizbusLIN=0xA3,
    WizbusETHERNET=0xA4,
    WizbusFLEXRAY=0xa5,
    WizbusDOLIN=0xa6,   //LIN诊断
    WizbusGLOBAL=0xAF,
    WizbusUNKNOWN=0xFF
}WizbusProtocol_T;


//数据源或者目的地，从上位机下发的只有ToDevice和OnlyToIengine，从下位机上传的有ToDevice、ToPort、OnlyToIengine
enum Function{
    ToDevice = 0,
    ToPort =1,
    OnlyToIengine
};

#endif // GLOBALDEFINE_H
