#ifndef SOMEIPTRACEMODEL_H
#define SOMEIPTRACEMODEL_H

#include <QAbstractTableModel>
#include <QList>
#include <QSharedPointer>

enum ACTION_ENUM
{
    Apply = 0,
    Get, Set, Return
};

struct SomeipTraceData{
    QString name;
    ACTION_ENUM action;
    QString counterPart;
    QString data;
};

typedef QSharedPointer<SomeipTraceData> pSTD;

class SomeipTraceModel : public QAbstractTableModel
{
    Q_OBJECT
public:
    enum ColunmName{
        Name,
        Action,
        Counterpart,
        Data
    };
    explicit SomeipTraceModel(QObject *parent = nullptr);
    QVariant headerData(int section,
                        Qt::Orientation orientation,
                        int role = Qt::DisplayRole) const override;

    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    int columnCount(const QModelIndex &parent = QModelIndex()) const override;

    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;

    void repaintPage();
    void appendData(const pSTD &&data);
    void clearData();
private:
    QStringList m_HeadName;
    QList<pSTD> m_ModelData;

};

#endif // SOMEIPTRACEMODEL_H
