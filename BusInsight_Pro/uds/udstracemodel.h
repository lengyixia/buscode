#ifndef UdsTraceModel_H
#define UdsTraceModel_H
/// @date: 2023.08.30 change by name
/// @brief:
#include <QAbstractTableModel>
#include <QHash>
#include "udsserviceobject.h"
//#include "logwriter.h"
//#include "xframelogger.h"

class UdsTraceModel : public QAbstractTableModel
{
    Q_OBJECT
public:
    enum {
        eCOL_TIMESTAMP = 0,
        eCOL_DIRECTION,
        eCOL_STATE,
        eCOL_ID,
        //        eCOL_SERVICEID,
        eCOL_SERVICEDATA,
        eCOL_DESCRIPTION,
        eCOL_MAX
    };

    explicit UdsTraceModel(QObject *parent = nullptr);
    ~UdsTraceModel();

    void clearData();

    virtual int rowCount(const QModelIndex &parent) const override;
    virtual int columnCount(const QModelIndex &parent) const override;
    virtual QVariant data(const QModelIndex &index, int role) const override;
    virtual QVariant headerData(int section, Qt::Orientation orientation, int role) const override;
//    XFrameLogger *logger(){ return m_logger; }
    int size(){
        return m_pUdsLog.size();
    }

signals:
    void sigNewDataArrived();
public slots:
    void handleUdsLogInfo(const UdsLogFormat &logData);

private:
    void initUdsTable();
    QList<UdsLogFormat> m_pUdsLog;
    UdsLogFormat m_curLogData;
//    XUDSFrameLogger *m_logger;
    QHash<ServiceType, QString> m_udsNameTable;
    bool m_logEnabled;
};

#endif // UdsTraceModel_H
