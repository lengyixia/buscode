#ifndef MYMODEL_H
#define MYMODEL_H

#include <QAbstractTableModel>
#include "instancewidget.h"
#include <QTimer>

class MyModel : public QAbstractTableModel
{
    Q_OBJECT

public:
    explicit MyModel(QObject *parent = nullptr);

    // Header:
    QVariant headerData(int section, Qt::Orientation orientation, int role = Qt::DisplayRole) const override;

    // Basic functionality:
    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    int columnCount(const QModelIndex &parent = QModelIndex()) const override;

    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;
    void clear();
public slots:
    void appendData(const DiagnoseInfo& data);
    void frushTable();
private:
    QList<DiagnoseInfo> modelData;
    QStringList headerList;
    QList<DiagnoseInfo> dataBuffer;
    QTimer* timer;
};

#endif // MYMODEL_H
