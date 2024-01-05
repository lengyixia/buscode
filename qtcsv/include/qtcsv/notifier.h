#ifndef QTCSVNOTIFIER_H
#define QTCSVNOTIFIER_H

#include <QObject>
#include <QAtomicInteger>

#include "qtcsv_global.h"

namespace QtCSV
{

class QTCSVSHARED_EXPORT Notifier : public QObject
{
    Q_OBJECT
public:
    Notifier(QObject *parent = nullptr);
    void setMaxCount(int c) {m_maxCount = c;}
    int maxCount() const {return m_maxCount;}
    void setCanceled(bool isTrue) {m_isCanceled.storeRelaxed(isTrue?1:0);}
    bool isCanceled() {return m_isCanceled.loadRelaxed()?true:false;}

signals:
    /*!
     * \brief progressUpdate
     * \param percent interger value from 0~100
     */
    void progressUpdated(int percent);
    void interatorCanceled();

public slots:

private:
    int m_maxCount;
    QAtomicInteger<int> m_isCanceled;
};


}


#endif // NOTIFYER_H
