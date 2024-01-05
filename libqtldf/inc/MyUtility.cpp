#include "MyUtility.h"

int string2IntByStream(QString s)
{
    QTextStream valueTs(&s);
    int value = 0;
    valueTs >> value;
    return value;
}
