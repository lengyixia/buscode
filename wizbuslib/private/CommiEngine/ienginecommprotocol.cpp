
#include "ienginecommprotocol.h"
#include <cstring>
#include "factoryglobal.h"
#include "usermanager.h"


const wbByteArray IengineCommProtocol::endOfFrame={0xFF,0xBB};
const wbByteArray IengineCommProtocol::startOfFrame={0xFF,0xAA};

IengineCommProtocol::IengineCommProtocol()
{

}

void IengineCommProtocol::packDataToEngine(const wbByteArray &data, wbByteArray &ret)
{
    ret.emplace_back(0xff);
    ret.emplace_back(0xaa);
    uint16_t size=data.size();
    char* ch=(char*)&size;
    ret.insert(ret.end(),ch,ch+sizeof(size));
    ret.insert(ret.end(),data.begin(),data.end());
    ret.emplace_back(0xff);
    ret.emplace_back(0xbb);
}

void IengineCommProtocol::unpackDataFromEngine(wbByteArray &buffer, int begin, int dataLen, std::vector<SMessage> &dest, wbByteArray &left)
{
    using namespace std;
    decltype(buffer.begin()) end=buffer.begin()+begin+dataLen;
    decltype(buffer.begin()) lastUseIter=buffer.begin()+begin;
    int ssize=startOfFrame.size();
    int tsize=IengineCommProtocol::endOfFrame.size();
    auto iter=std::search(buffer.begin()+begin,end,IengineCommProtocol::startOfFrame.begin(),IengineCommProtocol::startOfFrame.end());
    int headleng=IengineCommProtocol::startOfFrame.size()+2;
    while(iter!=end)
    {
        lastUseIter= iter;
        if(iter+headleng>end)//长度过短
        {
            break;
        }

        uint16_t dataleng=*(uint16_t*)((iter+ssize).base());
        //想要收取的数据的长度
        size_t willDataLeng=headleng+dataleng+tsize;
        //判断缓冲区总长度是否符合
        if(iter+willDataLeng>end)//长度过短,等待继续收
            break;
        SMessage arr(new wbByteArray(iter,iter+willDataLeng));
        if(endWith(*arr,IengineCommProtocol::endOfFrame))//数据正确
        {
            //移除头部和长度字节
            arr->erase(arr->begin(),arr->begin()+IengineCommProtocol::startOfFrame.size()+2);
            //移除尾部
            arr->erase(arr->end()-IengineCommProtocol::endOfFrame.size(),arr->end());

            dest.emplace_back(arr);
            lastUseIter=iter+willDataLeng;
            iter=std::search(lastUseIter,end,IengineCommProtocol::startOfFrame.begin(),IengineCommProtocol::startOfFrame.end());

        }
        else //数据不正确，移除到起始帧标志字段后继续重新找头部
        {
            lastUseIter=iter+ssize;
            iter=std::search(lastUseIter,end,IengineCommProtocol::startOfFrame.begin(),IengineCommProtocol::startOfFrame.end());
            continue;
        }
    }

    //把解析剩下的放入剩余的数组里
    left=wbByteArray(lastUseIter,end);
}



