#ifndef WIZBUS_ETH_DATA_H
#define WIZBUS_ETH_DATA_H
#include <cstring>
#include <stdint.h>
#include <functional>
#include <memory>
//以太网原始数据
class EthRawData{
public:
    static EthRawData* create(uint64_t datalen){
        return new(datalen)EthRawData;
    }

    EthRawData* makeCopy()const{
        EthRawData* copy=static_cast<EthRawData*>(std::malloc(sizeof(EthRawData)+dataLeng));
        memcpy(copy,this,sizeof(EthRawData)+dataLeng);
        return copy;
    }

    static void* operator new(size_t size,uint64_t datalen) {
        EthRawData* p=static_cast<EthRawData*>(std::malloc(size+datalen));
        if(!p)
            throw(std::bad_alloc());
        p->dataLeng=datalen;
        // 内存屏障
        std::atomic_thread_fence(std::memory_order_seq_cst);
        // 或者可以添加一个空的asm语句防止优化
        // asm volatile("" : : : "memory");
        return p;
    }

    // 类特定的 delete 运算符
    static void operator delete(void* p) noexcept {
        std::free(p);
    }

private:

    void operator =(const EthRawData& other)=delete;

    //禁用数组形式
    static void* operator new[](size_t size) = delete;
    static void operator delete[](void* p) = delete;
    //禁用placement new
    static void* operator new(size_t size, void* ptr) =delete;
    EthRawData(){};
    //柔性数组无法字节拷贝,拷贝构造函数禁用
    EthRawData(const EthRawData& other)=delete;

public:
    uint8_t isTcp;
    uint8_t isTx;
    uint8_t isSomeIpSd;
    uint8_t ipLen;
    uint8_t remoteIp[16];//远端的地址，对于发送来说是目标地址，对于接收来说，是发送方的地址
    uint16_t remotePort;
    uint16_t reseved1;//填充字节，保留
    uint32_t reseved2[2];//保留
    uint64_t timeStamp;//us
    //数据长度，指示data中有效字节长度
    uint32_t dataLeng;
    uint8_t reserved3[3];
    //柔性数组，实际长度可能超过1
    uint8_t data[1];
};


typedef std::shared_ptr<EthRawData> PEthRawData;
typedef std::function<void(const PEthRawData&&)> EthRawDataCallbackObj;
typedef void (*EthRawDataCallback)(const EthRawData*);

#endif // WIZBUS_ETH_DATA_H
