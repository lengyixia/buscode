#include "qtcsv/notifier.h"


QtCSV::Notifier::Notifier(QObject *parent)
    : QObject(parent)
    , m_isCanceled(0)
{

}
