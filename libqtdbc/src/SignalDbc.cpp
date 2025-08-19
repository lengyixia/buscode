#include "SignalDbc.h"
#include "Message.h"
#include "Utility.h"
#include "ByteOrder.h"

#include <QtMath>
#include <iostream>

namespace Vector {
namespace DBC {

Signal::Signal() :
    name(),

    /* multiplexer indicator */
    multiplexedSignal(false),
    multiplexerSwitchValue(0),
    multiplexorSwitch(false),

    /* position */
    startBit(0),
    bitSize(0),
    byteOrder(ByteOrder::BigEndian),
    valueType(ValueType::Unsigned),

    /* raw/physical conversion */
    factor(0.0),
    offset(0.0),
    minimumPhysicalValue(0.0),
    maximumPhysicalValue(0.0),

    /* unit */
    unit(),

    /* receivers */
    receivers(),

    /* value type and description */
    extendedValueType(Signal::ExtendedValueType::Undefined),
    valueDescriptions(),
    type(),

    /* comments and attributes */
    comment(),
    attributeValues(),

    /* extended multiplexors */
    extendedMultiplexors()
{
    /* nothing to do here */
}

/*
 The way that the DBC file format works is kind of weird... For intel format signals you count up
from the start bit to the end bit which is (startbit + signallength - 1). At each point
bits are numbered in a sawtooth manner. What that means is that the very first bit is 0 and you count up
from there all of the way to 63 with each byte being 8 bits so bit 0 is the lowest bit in the first byte
and 8 is the lowest bit in the next byte up. The whole thing looks like this:
                 Bits
      7  6  5  4  3  2  1  0

  0   7  6  5  4  3  2  1  0
b 1   15 14 13 12 11 10 9  8
y 2   23 22 21 20 19 18 17 16
t 3   31 30 29 28 27 26 25 24
e 4   39 38 37 36 35 34 33 32
s 5   47 46 45 44 43 42 41 40
  6   55 54 53 52 51 50 49 48
  7   63 62 61 60 59 58 57 56

  For intel format you start at the start bit and keep counting up. If you have a signal size of 8
  and start at bit 12 then the bits are 12, 13, 14, 15, 16, 17, 18, 19 which spans across two bytes.
  In this format each bit is worth twice as much as the last and you just keep counting up.
  Bit 12 is worth 1, 13 is worth 2, 14 is worth 4, etc all of the way to bit 19 is worth 128.

  Motorola format turns most everything on its head. You count backward from the start bit but
  only within the current byte. If you are about to exit the current byte you go one higher and then keep
  going backward as before. Using the same example as for intel, start bit of 12 and a signal length of 8.
  So, the bits are 12, 11, 10, 9, 8, 23, 22, 21. Yes, that's confusing. They now go in reverse value order too.
  Bit 12 is worth 128, 11 is worth 64, etc until bit 21 is worth 1.
*/
bool Signal::processAsText(const uint8_t *msgData, QString &outString) const
{
    int64_t result = 0;
    double endResult;

    if (valueType == ValueType::String)
    {
        QString buildString;
        int startByte = startBit / 8;
        int bytes = bitSize / 8;
        for (int x = 0; x < bytes; x++) buildString.append(QChar(msgData[startByte + x]));
        outString = buildString;
        return true;
    }

    //if this is a multiplexed signal then we have to see if it is even found in the current message
    if (multiplexedSignal)
    {
        if (parentMessage->multiplexorSignal != NULL)
        {
           int64_t val;
           if (!parentMessage->multiplexorSignal->processAsSignedInt(msgData, val)) return false;
           if (val != (int32_t)multiplexerSwitchValue) return false; //signal not found in this message
        }
        else return false;
    }

    if (valueType == ValueType::Signed )
    {
        auto result = Utility::processSignedIntegerSignal(msgData, startBit, bitSize, byteOrder);
        endResult = ((double)result * factor) + offset;
    }
    else if(valueType == ValueType::Unsigned)
    {
        auto result = Utility::processUnsighedIntegerSignal(msgData, startBit, bitSize, byteOrder);
        endResult = ((double)result * factor) + offset;
    }
    else if (valueType == ValueType::SPFloat)
    {
        //The theory here is that we force the integer signal code to treat this as
        //a 32 bit unsigned integer. This integer is then cast into a float in such a way
        //that the bytes that make up the integer are instead treated as having made up
        //a 32 bit single precision float. That's evil incarnate but it is very fast and small
        //in terms of new code.
        result = Utility::processUnsighedIntegerSignal(msgData, startBit, 32, byteOrder);
        endResult = (*((float *)(&result)) * factor) + offset;
    }
    else //double precision float
    {
        //like the above, this is rotten and evil and wrong in so many ways. Force
        //calculation of a 64 bit integer and then cast it into a double.
        result = Utility::processUnsighedIntegerSignal(msgData, startBit, 32, byteOrder);
        endResult = (*((double *)(&result)) * factor) + offset;
    }

    QString outputString;

    outputString = name + ": ";

    if (valueDescriptions.count() > 0) //if this is a value list type then look it up and display the proper string
    {
        auto it = valueDescriptions.find(result);
        if ((it != valueDescriptions.end()) && (it.key() == result))
        {
            outputString += it.value();
        }
    }
    else //otherwise display the actual number and unit (if it exists)
    {
       outputString += QString::number(endResult) + unit;
    }

    outString = outputString;
    return true;
}

//Works quite a bit like the above version but this one is cut down and only will return int32_t which is perfect for
//uses like calculating a multiplexor value or if you know you are going to get an integer returned
//from a signal and you want to use it as-is and not have to convert back from a string. Use with caution though
//as this basically assumes the signal is an integer.
//The call syntax is different from the more generic processSignal. Instead of returning the value we return
//true or false to show whether the function succeeded. The variable to fill out is passed by reference.
bool Signal::processAsSignedInt(const uint8_t *msgData, int64_t &outValue) const
{
    int64_t result = 0;
    bool isSigned = false;

    if (valueType == ValueType::String ||
        valueType == ValueType::SPFloat  ||
        valueType == ValueType::DPFloat)
    {
        return false;
    }

    //if this is a multiplexed signal then we have to see if it is even found in the current message
    if (multiplexedSignal)
    {
        if (parentMessage->multiplexorSignal != NULL)
        {
           int64_t val;
           if (!parentMessage->multiplexorSignal->processAsSignedInt(msgData, val)) return false;
           if (val != (int32_t)multiplexerSwitchValue) return false; //signal not found in this message
        }
        else return false;
    }

    if (valueType == ValueType::Signed) isSigned = true;
    result = Utility::processSignedIntegerSignal(msgData, startBit, bitSize, byteOrder);

    double endResult = ((double)result * factor) + offset;
    result = (int64_t)endResult;

    outValue = result;
    return true;
}

//Another cut down version that will only return double precision data. This can be used on any of the types
//except STRING. Useful for when you know you'll need floating point data and don't want to incur a conversion
//back and forth to double or float. Such a use is the graphing window.
//Similar syntax to processSignalInt but with double instead.
bool Signal::processAsDouble(const uint8_t *msgData, double &outValue) const
{
    bool isSigned = false;
    double endResult;

    if (valueType == ValueType::String)
    {
        return false;
    }

    //if this is a multiplexed signal then we have to see if it is even found in the current message
    if (multiplexedSignal)
    {
        if (parentMessage->multiplexorSignal != NULL)
        {
           int64_t val;
           if (!parentMessage->multiplexorSignal->processAsSignedInt(msgData, val)) return false;
           if (val != (int32_t)multiplexerSwitchValue) return false; //signal not found in this message
        }
        else return false;
    }

    if (valueType == ValueType::Signed )
    {
        int64_t result = Utility::processSignedIntegerSignal(msgData, startBit, bitSize, byteOrder);
        endResult = ((double)result * factor) + offset;
    }
    else if(valueType == ValueType::Unsigned)
    {
        uint64_t result = Utility::processUnsighedIntegerSignal(msgData, startBit, bitSize, byteOrder);
        endResult = ((double)result * factor) + offset;
    }
    /*TODO: It should be noted that the below floating point has not even been tested. For shame! Test it!*/
    else if (valueType == ValueType::SPFloat)
    {
        //The theory here is that we force the integer signal code to treat this as
        //a 32 bit unsigned integer. This integer is then cast into a float in such a way
        //that the bytes that make up the integer are instead treated as having made up
        //a 32 bit single precision float. That's evil incarnate but it is very fast and small
        //in terms of new code.
        auto result = Utility::processUnsighedIntegerSignal(msgData, startBit, 32, byteOrder);
        endResult = (*((float *)(&result)) * factor) + offset;
    }
    else //double precision float
    {
        //like the above, this is rotten and evil and wrong in so many ways. Force
        //calculation of a 64 bit integer and then cast it into a double.
       auto  result = Utility::processUnsighedIntegerSignal(msgData, 0, 64, byteOrder);
        endResult = (*((double *)(&result)) * factor) + offset;
    }

    outValue = endResult;
    return true;
}

bool Signal::getTextValues(const uint8_t *msgData,
                           QString &valueString,
                           QString &descriptionString) const
{
    double endResult;

    valueString.clear();
    descriptionString.clear();

    if (valueType == ValueType::String) {
        QString buildString;
        int startByte = startBit / 8;
        int bytes = bitSize / 8;
        for (int x = 0; x < bytes; x++) buildString.append(QChar(msgData[startByte + x]));
        valueString = buildString;
        return true;
    }

    //if this is a multiplexed signal then we have to see if it is even found in the current message
    if (multiplexedSignal) {
        if (parentMessage->multiplexorSignal != NULL) {
           int64_t val;
           if (!parentMessage->multiplexorSignal->processAsSignedInt(msgData, val)) return false;
           if (val != (int32_t)multiplexerSwitchValue) {
               return false; //signal not found in this message
           }
        } else {
            return false;
        }
    }

    if (valueType == ValueType::Signed ) {
        auto result = Utility::processSignedIntegerSignal(msgData, startBit, bitSize, byteOrder);
        endResult = ((double)result * factor) + offset;
        valueString = QString::number(endResult);
        if (valueDescriptions.count() > 0) {
            //if this is a value list type then look it up and display the proper string
            auto it = valueDescriptions.find(result);
            if ((it != valueDescriptions.end()) && (it.key() == result)) {
                descriptionString = it.value();
            }
        }
    }
    else if(valueType == ValueType::Unsigned)
    {
        auto result = Utility::processUnsighedIntegerSignal(msgData, startBit, bitSize, byteOrder);
        endResult = ((double)result * factor) + offset;
        valueString = QString::number(endResult);
        if (valueDescriptions.count() > 0) {
            //if this is a value list type then look it up and display the proper string
            auto it = valueDescriptions.find(result);
            if ((it != valueDescriptions.end()) && (it.key() == result)) {
                descriptionString = it.value();
            }
        }
    }
    else if (valueType == ValueType::SPFloat) {
        //The theory here is that we force the integer signal code to treat this as
        //a 32 bit unsigned integer. This integer is then cast into a float in such a way
        //that the bytes that make up the integer are instead treated as having made up
        //a 32 bit single precision float. That's evil incarnate but it is very fast and small
        //in terms of new code.
        auto result = Utility::processUnsighedIntegerSignal(msgData, startBit, 32, byteOrder);
        endResult = (*((float *)(&result)) * factor) + offset;
        valueString = QString::number(endResult, 'f', 2);
        if (valueDescriptions.count() > 0) {
            //if this is a value list type then look it up and display the proper string
            auto it = valueDescriptions.find(result);
            if ((it != valueDescriptions.end()) && (it.key() == result)) {
                descriptionString = it.value();
            }
        }
    } else { //double precision float
        //like the above, this is rotten and evil and wrong in so many ways. Force
        //calculation of a 64 bit integer and then cast it into a double.
        auto result = Utility::processUnsighedIntegerSignal(msgData, 0, 64, byteOrder);
        endResult = (*((double *)(&result)) * factor) + offset;
        valueString = QString::number(endResult, 'f', 2);
        if (valueDescriptions.count() > 0) {
            //if this is a value list type then look it up and display the proper string
            auto it = valueDescriptions.find(result);
            if ((it != valueDescriptions.end()) && (it.key() == result)) {
                descriptionString = it.value();
            }
        }
    }



    return true;
}

double Signal::rawToPhysicalValue(unsigned long long rawValue) const
{
    /* physicalValue = rawValue * factor + offset */
    return rawValue * factor + offset;
}

unsigned long long Signal::physicalToRawValue(double physicalValue) const
{
    /* safety check */
    if (factor == 0)
        return 0;

    /* rawValue = (physicalValue - offset) / factor */
    unsigned long long tmpval=(physicalValue - offset) / factor;
    return (physicalValue - offset) / factor;
}

int Signal::getSignalRealStartBit() const
{
    return getStartBitCanoe(startBit,bitSize);
}

int Signal::getStartBitCanoe(int dbcStartBit,int bitLeng) const
{
    /// @date: 2025.07.10 change by MAHG
    /// @brief:Inter 字节序在DBC EDIT中显示的起始bit和数据库中一样
    if(byteOrder==ByteOrder::Intel)
        return dbcStartBit;
    int startPositionByte=dbcStartBit/8;
    int startPostionByteRightBitNum=startPositionByte*8;
    if(dbcStartBit-bitLeng+1>=startPostionByteRightBitNum)//没有跨字节
    {
        return dbcStartBit-bitLeng+1;
    }
    else//跨字节了
    {
      int bitInStartLine=  dbcStartBit-startPositionByte*8+1;//本行用去了多少字节
      int bitLeft=bitLeng-bitInStartLine;//还剩多少字节
      bool notIntergerByte=(bitLeft%8!=0); //剩下的是否是整数字节
      int bitLeftNeedBytes=bitLeft/8+notIntergerByte;//剩下的需要占用几个字节

      //计算出来要用的最后一行的最左边的bit 序号
      int bitLftLastLineLeftBitNumber=startPositionByte*8+bitLeftNeedBytes*8+8-1;
      //计算出来最后一行需要占用多少bit
      int bitLeftInLastLine=bitLeft-(bitLeftNeedBytes-1)*8;

      return bitLftLastLineLeftBitNumber-bitLeftInLastLine+1;

    }
}

double Signal::minimumPhyValue(bool isOutputDirectly) const
{
    if ((minimumPhysicalValue) || (isOutputDirectly))
		return minimumPhysicalValue;
	else
		return rawToPhysicalValue(minimumRawValue());
}

double Signal::maximumPhyValue(bool isOutputDirectly) const
{
    if ((maximumPhysicalValue) || (isOutputDirectly))
		return maximumPhysicalValue;
	else
        return rawToPhysicalValue(maximumRawValue());
}

double Signal::minimumRawValue() const
{
    /* calculate minimum raw value */
    double minimumRawValue = 0.0;
	
    switch (valueType) {
    	case ValueType::Unsigned:
    	case ValueType::Signed:
        if (valueType == ValueType::Signed) {
               minimumRawValue = -(2LL<<(bitSize-2))+1;
        } else {
            minimumRawValue = 0.0;
        }
        	break;

    	case ValueType::SPFloat:
        	minimumRawValue = 3.4e-38;
        	break;

    	case ValueType::DPFloat:
        	minimumRawValue = 1.7e-308;
        	break;

		default:
			break;
    }
	
    return minimumRawValue;
}

double Signal::maximumRawValue() const
{
    /* calculate maximum raw value */
    double maximumRawValue = 0.0;
	
    switch (valueType) {
    	case ValueType::Unsigned:
    	case ValueType::Signed:
        	if (valueType == ValueType::Signed) {
                maximumRawValue = (bitSize<2)?0:(2LL<<(bitSize-2))-1;
        	} else {
                /// @date: 2025.08.19 change by mahg
                /// @brief:由2改为2ULL，防止64bit数计算出来为-1
                maximumRawValue = (bitSize<1)?0:(2ULL<<(bitSize-1))-1;
        	}
        	break;

    	case ValueType::SPFloat:
        	maximumRawValue = 3.4e38;
        	break;

    	case ValueType::DPFloat:
        	maximumRawValue = 1.7e308;
        	break;

		default:
			break;
    }
    return maximumRawValue;
}

uint64_t Signal::decode(const uint8_t *msgData) const
{
    std::uint64_t retVal = 0;
    unsigned int size = bitSize;
    unsigned int size2 = bitSize;

    /* copy bits */
    if (byteOrder == ByteOrder::BigEndian) {
        /* start with MSB */
        unsigned int srcBit = startBit;
        unsigned int dstBit = size - 1;
        while(size > 0) {
            /* copy bit */
            if (msgData[srcBit/8] & (1<<(srcBit%8))) {
                retVal |= (1ULL<<dstBit);
            }

            /* calculate next position */
            if ((srcBit % 8) == 0) {
                srcBit += 15;
            } else {
                --srcBit;
            }
            --dstBit;
            --size;
        }
    } else {
        /* start with LSB */
        unsigned int srcBit = startBit;
        unsigned int dstBit = 0;
        while(size > 0) {
            /* copy bit */
            if (msgData[srcBit/8] & (1<<(srcBit%8))) {
                retVal |= (1ULL<<dstBit);
            }

            /* calculate next position */
            ++srcBit;
            ++dstBit;
            --size;
        }
    }

    /* if signed, then fill all bits above MSB with 1 */
    if(size2>0)
    {
        if (valueType == ValueType::Signed) {
            uint64_t msb = (retVal >> (size2 - 1)) & 1;
            if (msb) {
                for (unsigned int i = size; i < 8*sizeof(retVal); ++i) {
                    retVal |= (1ULL<<i);
                }
            }
        }
    }

    return retVal;
}

void Signal::encode(uint8_t *msgData,uint64_t rawValue) const
{
    unsigned int size = bitSize;
    /* copy bits */
    if (byteOrder == ByteOrder::BigEndian) {
        /* start with MSB */
        unsigned int srcBit = startBit;
        unsigned int dstBit = size - 1;
        while(size > 0) {
            /* copy bit */
            if (rawValue & (1ULL<<dstBit)) {
                msgData[srcBit/8] |= (1<<(srcBit%8));
            } else {
                msgData[srcBit/8] &= ~(1<<(srcBit%8));
            }

            /* calculate next position */
            if ((srcBit % 8) == 0) {
                srcBit += 15;
            } else {
                --srcBit;
            }
            --dstBit;
            --size;
        }
    } else {
        /* start with LSB */
        unsigned int srcBit = startBit;
        unsigned int dstBit = 0;
        while(size > 0) {
            /* copy bit */
            if (rawValue & (1ULL<<dstBit)) {
                msgData[srcBit/8] |= (1<<(srcBit%8));
            } else {
                msgData[srcBit/8] &= ~(1<<(srcBit%8));
            }

            /* calculate next position */
            ++srcBit;
            ++dstBit;
            --size;
        }
    }
}

void Signal::encode(uint8_t *msgData) const
{
    encode(msgData,m_rawValue);
}

void Signal::encodePhy(uint8_t *msgData, double phyValue) const
{
    double rowDoubleValue = physicalToRawValue(phyValue);
    quint64 rawValue = static_cast<quint64>(llround(rowDoubleValue));
    encode(msgData, rawValue);
}

double Signal::decodePhy(const uint8_t *msgData) const
{
    uint64_t rawValue = decode(msgData);
    double phyValue = rawToPhysicalValue(rawValue);

    return phyValue;
}

void Signal::setPhyValue(double v)
{
    m_rawValue=physicalToRawValue(v);
}

/// @date: 2023.03.17 change by laiyh
/// @brief:获取can信号描述
QStringList Signal::getValueDescriptionTextAll() const
{
//    QStringList sl;

//    if (!valueDescriptions.isEmpty()) {
//        for (auto ci = valueDescriptions.constBegin();
//             ci != valueDescriptions.constEnd();
//                ci++) {
//            sl.append(ci.value());
//        }
//    }
//    return sl;

    /// @date: 2024.01.22 change by jyq
    /// @brief:直接获取时，带上value值
    QStringList sl;

    if (!valueDescriptions.isEmpty()) {
        for (auto ci = valueDescriptions.constBegin();
                ci != valueDescriptions.constEnd();
                ci++) {
            QString combinedString = QString("[%1]%2").arg(ci.key()).arg(ci.value());
            sl.append(combinedString);
        }
    }
    return sl;
}

QString Signal::getValueDescriptionText(double rawValue) const
{
    //quint64 v = static_cast<quint64>(rawValue);
    QString outputString;
    if (valueDescriptions.count() > 0) { //if this is a value list type then look it up and display the proper string
        auto it = valueDescriptions.find(rawValue);
        if ((it != valueDescriptions.end())
                /*&& (static_cast<uint64_t>(it.key()) == v)*/) {
            outputString = it.value();
        }
    }

    return outputString;

}

bool Signal::getValueDescriptionValue(const QString &value, double &v) const
{
    if (!valueDescriptions.isEmpty()) {
        for (auto ci = valueDescriptions.constBegin();
             ci != valueDescriptions.constEnd();
                ci++) {
            if (ci.value() == value) {
                v = ci.key();
                return true;;
            }
        }
    }

    return false;
}

}
}
