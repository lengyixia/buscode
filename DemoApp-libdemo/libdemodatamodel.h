#ifndef LIBDEMODATAMODEL_H
#define LIBDEMODATAMODEL_H

#include <QAbstractTableModel>
#include <QSharedPointer>
#include <QTimer>
typedef struct{
    QString time;
    QString channel;
    QString id;
    QString data;
    QString errorcode;
    bool showRed;
}MessageStruct;
typedef QSharedPointer<MessageStruct> PData;

typedef QSharedPointer<std::vector<PData>> PDataPoter;

enum class Column {
    Time      = 0,
    Channel,
    ID,
    Data,
    ErrorCode
};
class LibDemoDataModel : public QAbstractTableModel
{
    Q_OBJECT

public:
    explicit LibDemoDataModel(QObject *parent = nullptr);
    ~LibDemoDataModel();
    // Header:
    QVariant headerData(int section, Qt::Orientation orientation, int role = Qt::DisplayRole) const override;

    // Basic functionality:
    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    int columnCount(const QModelIndex &parent = QModelIndex()) const override;

    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;

private:
    std::vector<PData>  modelData;
public slots:
    void appendData(const PDataPoter &srcdata);

    void rePage();

};

#endif // LIBDEMODATAMODEL_H
