#include "CalcChecksum.h"

uint8_t calcSumValue(uint8_t start, uint8_t *data, int len, uint8_t endXor)
{
    for(int i=0;i<len;i++)
        start += data[i];
    start^= endXor;
    return start;
}

class CalCrc8
{
public:
    CalCrc8(uint8_t pl,uint8_t ex):
        poly(pl),
        endXor(ex){}
    uint8_t calculateCrc8(uint8_t* data,int len,uint8_t start)
    {
        for(int i=0;i<len;i++)
        {
            start ^= data[i];
                for(int j=0;j<8;j++)
            {
                if((start & 0x80) != 0)
                    {
                    start <<= 1;
                    start ^= poly;
                }
                else
                    start <<= 1;
            }
        }

        start ^= endXor;
        return start;
    }
private:
    uint8_t poly;
    uint8_t endXor;
};

class CalCrc16
{
public:
    CalCrc16(uint16_t pl,uint16_t ex):
        poly(pl),endXor(ex){}

    uint16_t calculateCrc16(uint8_t* data,int len,uint16_t start)
    {
        uint16_t crc = start;
        for(int i=0;i<len;i++ )
        {
            uint16_t ch=data[i];
            crc ^= (ch << 8);
            for(int i =0;i<8;++i)
            {
                if(crc & 0x8000)
                {
                    crc = (crc << 1) ^ poly;
                }
                else
                {
                    crc <<= 1;
                }
            }
        }
        return crc ^ endXor;
    }
private:
    uint16_t poly;
    uint16_t endXor;

};


uint8_t calcCRC8Value(uint8_t start,uint8_t poly, uint8_t *data, int len, uint8_t endXor)
{
    CalCrc8 crc1d(poly,endXor);
    return crc1d.calculateCrc8(data,len,start);
}

uint16_t calcCRC16Value(uint16_t start, uint16_t poly, uint8_t *data, int len, uint16_t endXor)
{
    CalCrc16 crc1021(poly,endXor);
    return crc1021.calculateCrc16(data,len,start);
}

uint8_t calcXorValue(uint8_t start, uint8_t *data, int len, uint8_t endXor)
{
    for(int i=0;i<len;i++)
        start ^= data[i];
    start^= endXor;
    return start;
}
