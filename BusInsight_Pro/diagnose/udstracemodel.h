#ifndef UDSTRACEMODEL_H
#define UDSTRACEMODEL_H

#include <QAbstractTableModel>
#include <QSharedPointer>
#include <QMap>

struct UdsTraceData{
    QString time;
    bool type{false};
    int ret{0};
    QByteArray data;
    QString m_serviceName;
    QString m_channelName;
};
typedef QSharedPointer<UdsTraceData> pUTD;
Q_DECLARE_METATYPE(UdsTraceData);
Q_DECLARE_METATYPE(UdsTraceData*);
Q_DECLARE_METATYPE(pUTD);

class UdsTraceModel : public QAbstractTableModel
{
    Q_OBJECT

public:
    enum ColunmName{
        Time,
        Type,
        Result,
        Data
    };
    explicit UdsTraceModel(QObject *parent = nullptr);

    // Header:
    QVariant headerData(int section,
                        Qt::Orientation orientation,
                        int role = Qt::DisplayRole) const override;

    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    int columnCount(const QModelIndex &parent = QModelIndex()) const override;

    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;


    void repaintPage();

    void appendData(const pUTD&& data);
    void clearData();

private:

    QList<pUTD> modelData;
    QStringList headName;

    static QString parseWizbusLibResult(int result);

private:
};

#endif // UDSTRACEMODEL_H
