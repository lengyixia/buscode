#include "canframe.h"

#include <QDebug>

XNL_BEGIN_NAMESPACE

CanFrame::CanFrame()
    : NetFrame()
{
    qDebug() << "CanFrame construct";
}

CanFrame::~CanFrame()
{
    qDebug() << "CanFrame distruction";
}

XNL_END_NAMESPACE
