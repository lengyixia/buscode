#ifndef CALCCHECKSUM_H
#define CALCCHECKSUM_H
#include <stdint.h>

uint8_t calcSumValue(uint8_t start,uint8_t* data,int len,uint8_t endXor);
uint8_t calcCRC8Value(uint8_t start,uint8_t poly,uint8_t* data,int len,uint8_t endXor);
uint16_t calcCRC16Value(uint16_t start, uint16_t poly, uint8_t* data, int len, uint16_t endXor);
uint8_t calcXorValue(uint8_t start,uint8_t* data,int len,uint8_t endXor);
#endif // CALCCHECKSUM_H
