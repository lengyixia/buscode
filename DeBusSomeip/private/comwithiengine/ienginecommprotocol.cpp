
#include "ienginecommprotocol.h"
#include <cstring>



const ByteArray IengineCommProtocol::endOfFrame={(char)0xFF,(char)0xBB};
const ByteArray IengineCommProtocol::startOfFrame={(char)0xFF,(char)0xAA};

constexpr int headleng=2;//startOfFrame.size();
constexpr int tailLeng=2;
constexpr int optionLen=1; //指示是否为超长字节
constexpr int dataLenLen=4;

constexpr int allHeadLen=headleng+optionLen+dataLenLen;
constexpr int dataLenPosition=headleng+optionLen;
constexpr int minFrameSize=allHeadLen+tailLeng;



IengineCommProtocol::IengineCommProtocol()
{

}

void IengineCommProtocol::packDataToEngine(const ByteArray &data, ByteArray &ret)
{
    ret.emplace_back(0xff);
    ret.emplace_back(0xaa);
    uint32_t size=data.size();
    ret.emplace_back(size>65535?1:0);
    char* ch=(char*)&size;
    ret.insert(ret.end(),ch,ch+sizeof(size));
    ret.insert(ret.end(),data.begin(),data.end());
    ret.emplace_back(0xff);
    ret.emplace_back(0xbb);
}

// void IengineCommProtocol::unpackDataFromEngine(wbByteArray &buffer, int begin, int dataLen, std::vector<SMessage> &dest, wbByteArray &left)
// {
//     using namespace std;
//     decltype(buffer.begin()) end=buffer.begin()+begin+dataLen;
//     decltype(buffer.begin()) lastUseIter=buffer.begin()+begin;
//     auto iter=std::search(buffer.begin()+begin,end,IengineCommProtocol::startOfFrame.begin(),IengineCommProtocol::startOfFrame.end());
//     while(iter!=end)
//     {
//         lastUseIter= iter;
//         if(iter+allHeadLen>end)//长度过短
//         {
//             break;
//         }
//         char option=*((iter+headleng).base());
//         uint32_t dataleng=*(uint32_t*)((iter+dataLenPosition).base());
//         if(dataleng>65535&&!option) //数据长度和标识位指示错误，为有问题的数据
//         {
//             lastUseIter=iter+headleng;
//             iter=std::search(lastUseIter,end,IengineCommProtocol::startOfFrame.begin(),IengineCommProtocol::startOfFrame.end());
//             continue;
//         }
//         //想要收取的数据的长度
//         size_t willDataLeng=minFrameSize+dataleng;
//         //判断缓冲区总长度是否符合
//         if(iter+willDataLeng>end)//长度过短,等待继续收
//             break;
//         wbByteArray midarr(iter,iter+willDataLeng);
//         if(endWith(midarr,IengineCommProtocol::endOfFrame))//数据正确
//         {
//             //移除头部和长度字节
//             midarr.erase(midarr.begin(),midarr.begin()+allHeadLen);
//             //移除尾部
//             midarr.erase(midarr.end()-tailLeng,midarr.end());
//             SPData data=std::make_shared<wbByteArray>(std::move(midarr));
//             dest.emplace_back(data);
//             lastUseIter=iter+willDataLeng;
//             iter=std::search(lastUseIter,end,IengineCommProtocol::startOfFrame.begin(),IengineCommProtocol::startOfFrame.end());
//         }
//         else //数据不正确，移除到起始帧标志字段后继续重新找头部
//         {
//             lastUseIter=iter+headleng;
//             iter=std::search(lastUseIter,end,IengineCommProtocol::startOfFrame.begin(),IengineCommProtocol::startOfFrame.end());
//             continue;
//         }
//     }

//     //把解析剩下的放入剩余的数组里
//     left=wbByteArray(lastUseIter,end);
// }



