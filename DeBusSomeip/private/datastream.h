#ifndef DATASTREAM_H
#define DATASTREAM_H
#include <cassert>
#include <string>
#include <string.h>
#include "Debus_SomeIpDefine.h"
class DataStream
{
public:
    DataStream(ByteArray& arr):srcData(arr){};
    void reserve(int size){srcData.reserve(size);}
    size_t leftSize()const{return srcData.size();}
    void setIsBigEndian(bool b){isBigEndian=b;}
    DataStream&  operator<<( bool data){ return push(data);}
    DataStream&  operator<<( char data){ return push(data);}
    DataStream&  operator<<(wchar_t data){ return push(data);}
    DataStream&  operator<<( short data){ return push(data);}
    DataStream&  operator<<( int data){ return push(data);}
    DataStream&  operator<<( long data){ return push(data);}
    DataStream&  operator<<( long long data){ return push(data);}
    DataStream&  operator<<( float data){ return push(data);}
    DataStream&  operator<<( double data){ return push(data);}
    DataStream&  operator<<(unsigned  char data){ return push(data);}
    DataStream&  operator<<(unsigned  short data){ return push(data);}
    DataStream&  operator<<(unsigned  int data){ return push(data);}
    DataStream&  operator<<(unsigned  long data){ return push(data);}

    DataStream&  operator>>( bool& data){ return pop(data);}
    DataStream&  operator>>( char& data){ return pop(data);}
    DataStream&  operator>>(wchar_t& data){ return pop(data);}
    DataStream&  operator>>( short& data){ return pop(data);}
    DataStream&  operator>>( int& data){ return pop(data);}
    DataStream&  operator>>( long& data){ return pop(data);}
    DataStream&  operator>>( float& data){ return pop(data);}
    DataStream&  operator>>( double& data){ return pop(data);}
    DataStream&  operator>>(unsigned  char& data){ return pop(data);}
    DataStream&  operator>>(unsigned  short& data){ return pop(data);}
    DataStream&  operator>>(unsigned  int& data){ return pop(data);}
    DataStream&  operator>>(unsigned  long& data){ return pop(data);}

    DataStream& test( bool& data){memcpy(&data, & srcData[0],  sizeof(data));
        if(isBigEndian)
            changeEndianSelf(data);
        return * this;
    }
    DataStream& test( char& data){memcpy(&data, & srcData[0],  sizeof(data));
        if(isBigEndian)
            changeEndianSelf(data);
        return * this;}
    DataStream& test( short& data){memcpy(&data, & srcData[0],  sizeof(data));
        if(isBigEndian)
            changeEndianSelf(data);
        return * this;}
    DataStream& test( int& data){memcpy(&data, & srcData[0],  sizeof(data));
        if(isBigEndian)
            changeEndianSelf(data);
        return * this;}
    DataStream& test( long& data){memcpy(&data, & srcData[0],  sizeof(data));
        if(isBigEndian)
            changeEndianSelf(data);
        return * this;}
    DataStream& test( float& data){memcpy(&data, & srcData[0],  sizeof(data));
        if(isBigEndian)
            changeEndianSelf(data);
        return * this;}
    DataStream& test( double& data){memcpy(&data, & srcData[0],  sizeof(data));
        if(isBigEndian)
            changeEndianSelf(data);
        return * this;}
    DataStream& test(unsigned  char& data){memcpy(&data, & srcData[0],  sizeof(data));
        if(isBigEndian)
            changeEndianSelf(data);
        return * this;}
    DataStream& test(unsigned  short& data){memcpy(&data, & srcData[0],  sizeof(data));
        if(isBigEndian)
            changeEndianSelf(data);
        return * this;}
    DataStream& test(unsigned  int& data){memcpy(&data, & srcData[0],  sizeof(data));        if(isBigEndian)
            changeEndianSelf(data);
        return * this;}
    DataStream& test(unsigned  long& data){memcpy(&data, & srcData[0],  sizeof(data));
        if(isBigEndian)
            changeEndianSelf(data);
        return * this;}

    DataStream& test(long long& data){memcpy(&data, & srcData[0],  sizeof(data));
        if(isBigEndian)
            changeEndianSelf(data);
        return * this;}

    DataStream& test(unsigned long long& data){memcpy(&data, & srcData[0],  sizeof(data));
        if(isBigEndian)
            changeEndianSelf(data);
        return * this;}

    // std::string处理
    DataStream&  operator<<( const  char* data){ return push(( char*)data);}
    DataStream&  operator<<( const wchar_t* data){ return push(wcslen(data)<<1, ( void*)data);}
    DataStream&  operator<<( const std:: string& data){ return push(data.size(), ( void*)data.c_str());}
    DataStream&  operator<<( const std::wstring& data){ return push(data.size()<<1, ( void*)data.c_str());}
    DataStream&  operator>>(std:: string& data)
    {
        uint8_t nSize;
        pop(nSize);
        std::vector< char>::iterator first=srcData.begin(), last=first+nSize;
        data.assign(first, last);
        srcData.erase(first, last);
        return * this;
    }
    DataStream&  operator>>(std::wstring& data)
    {
        size_t nSize;
        pop(nSize);
        wchar_t* a=(wchar_t*)& srcData[0], *b=a+(nSize>>1);
        data.assign(a, b);
        std::vector< char>::iterator first=srcData.begin();
        srcData.erase(first, first+nSize);
        return * this;
    }
    DataStream& test(std:: string& data)
    {
        uint8_t nSize;
        test(nSize);
        std::vector< char>::iterator first=srcData.begin()+ sizeof(nSize);
        data.assign(first, first+nSize);
        return * this;
    }
    DataStream& test(std::wstring& data)
    {
        size_t nSize;
        test(nSize);
        wchar_t* first=(wchar_t*)& srcData.at(sizeof(nSize));
        data.assign(first, first+(nSize>>1));
        return * this;
    }
    // std::vector处理
    template<typename C>
    DataStream&  operator<<( const std::vector<C>& data)
    {
        size_t nSize=data.size();
        for ( size_t i=0; i<nSize; ++i)
        {
            operator<<(data[i]);
        }
        return * this;
    }
    template<typename C>
    DataStream&  operator>>(std::vector<C>& data)
    {
        size_t nSize=data.size();
        C tmp;
        for ( size_t i=0; i<nSize; ++i)
        {
            operator>>(tmp);
            data[i]=tmp;
        }
        return * this;
    }
private:
    ByteArray& srcData;
    bool isBigEndian=true;
    char* inc_size(size_t delta_size)
    {
        size_t last_size=srcData.size();
        srcData.resize(last_size+delta_size);
        return & srcData.at(last_size);
    }
    template<typename C>
    DataStream& push(C data)
    {
        if(isBigEndian)
            changeEndianSelf(data);
        memcpy(inc_size( sizeof(data)), &data,  sizeof(data));
        return * this;
    }
    DataStream& push(uint8_t size,  void* data)
    {
        push(size);
        memcpy(inc_size(size), data, size);
        return * this;
    }
    DataStream& push(char* data)
    {
        auto len=strlen(data);
        memcpy(inc_size(len), data, len);
        return * this;
    }
    template<typename C>
    DataStream& pop(C& data)
    {
        memcpy(&data, & srcData.at(0),  sizeof(data));
        if(isBigEndian)
            changeEndianSelf(data);
        srcData.erase(srcData.begin(), srcData.begin()+ sizeof(data));
        return * this;
    }
};

#endif // DATASTREAM_H
