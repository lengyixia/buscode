#pragma once

#include "asam_fibex_export.h"

#include "Fibex.h"
#include <QMutex>

class QDomElement;

namespace ASAM {
namespace FIBEX {

//class Fibex;

/**
 * File
 */
class ASAM_FIBEX_EXPORT File
{
public:
    File();
    ~File();
    QString filename();
    Fibex *fibex();

    void lockFibex(){fibexMutex.lock();}
    void unlockFibex(){fibexMutex.unlock();}

    //bool load(const char *fileName);
    bool load(const QString &fileName,const QString& externalPath);

private:
    Fibex *m_fibex;
    QString m_fileName;
    QMutex fibexMutex;

};

} // FIBEX
} // ASAM
