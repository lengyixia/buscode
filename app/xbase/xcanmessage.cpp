#include "xcanmessage.h"

#include <QDebug>

/// @date: 2023.08.30 change by name
/// @brief:

XCanMessage::XCanMessage()
    : XMessage()
{
    qDebug() << "XCanMessage construct";
}

XCanMessage::~XCanMessage()
{
    qDebug() << "XCanMessage distruction";
}


