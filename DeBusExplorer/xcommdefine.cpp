#include "xcommdefine.h"
/// @date: 2023.08.30 change by name
/// @brief:

const char* const XCD_CONSTANTS::infNames[] = {
    "CAN 1",
    "CAN 2",
    "LIN 1",
    "LIN 2",
    "FlexRay 1",
    "ALL",
    "CANFD 1",
    "CANFD 2",
    "ISOTP 1",
    "ISOTP 2"
};

int XCD_CONSTANTS::getBusIndex(QString BusName) {
    for(int i = 0; i < infNamesSize; i++) {
        if(QString::compare(infNames[i], BusName, Qt::CaseInsensitive) == 0) {
           return i;
        }
    }
    return -1;
}

bool XCD_CONSTANTS::isRootNode(QString BusName) {
    for (int i = 0; i < infNamesSize; i++) {
        if(QString::compare(infNames[i], BusName, Qt::CaseInsensitive) == 0) {
           return true;
        }
    }
    return false;
}

