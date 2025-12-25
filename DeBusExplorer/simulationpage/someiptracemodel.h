#ifndef SOMEIPTRACEMODEL_H
#define SOMEIPTRACEMODEL_H

#include <QAbstractTableModel>
#include <QList>
#include <QSharedPointer>
#include <QTableView>

enum Direction_ENUM
{
    Tx, Rx, Method_Call, Method_Response
};

struct SomeipTraceData{
    QString name;
    Direction_ENUM direction;
    QString status;
    QString data;
};

typedef QSharedPointer<SomeipTraceData> pSTD;

class SomeipTraceModel : public QAbstractTableModel
{
    Q_OBJECT
public:
    enum ColunmName{
        Name,
        Direction,
        Status,
        Data
    };
    explicit SomeipTraceModel(QTableView *view, QObject *parent = nullptr);
    QVariant headerData(int section,
                        Qt::Orientation orientation,
                        int role = Qt::DisplayRole) const override;

    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    int columnCount(const QModelIndex &parent = QModelIndex()) const override;

    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;
    virtual void updateUi();

    void repaintPage();
    void appendData(const pSTD &&data);
    void clearData();
private:
    QStringList m_HeadName;
    QList<pSTD> m_ModelData;
    QTableView *m_tableView{nullptr};
    bool isSliderInBottom{true};

};

#endif // SOMEIPTRACEMODEL_H
