#include "DiagnosticParser.h"

DiagnosticParser::DiagnosticParser(QObject *parent) : QObject(parent)
{

}

bool DiagnosticParser::parse(DiagnosticData &data)
{
    switch (data.m_protocol)
    {
    case PROTOCOL::BusCAN:
    {
        parseCanProtocol(data);
        parseUds(data);
        break;
    }
    case PROTOCOL::BusLIN:
    {
        break;
    }
    case PROTOCOL::BusETHERNET:
    {
        break;
    }
    default:
    {
        //error
    }
    }
}

bool DiagnosticParser::parseCanProtocol(DiagnosticData &data)
{
    quint8 firstByte{(quint8)data.m_rawData[0]};
    quint8 frameType=firstByte&0xF0;
    switch (frameType)
    {
    case 0x00:
    {
        break;
    }

    }


}

bool DiagnosticParser::parseUds(DiagnosticData &data)
{

}
