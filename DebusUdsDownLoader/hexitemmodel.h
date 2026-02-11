#ifndef HEXITEMMODEL_H
#define HEXITEMMODEL_H

#include <QAbstractTableModel>

class HexItemModel : public QAbstractTableModel
{
public:
    static int INVALID_POSITION;
    HexItemModel(QByteArray *byteSource, QObject *parent);
    int columnCount ( const QModelIndex & parent = QModelIndex() ) const;
    int rowCount ( const QModelIndex & parent = QModelIndex() ) const;
    QVariant data ( const QModelIndex & index, int role = Qt::DisplayRole ) const;
    QVariant headerData ( int section, Qt::Orientation orientation, int role = Qt::DisplayRole ) const;
    Qt::ItemFlags flags(const QModelIndex &index) const;
    bool setData(const QModelIndex &index, const QVariant &value, int role = Qt::EditRole);
    int position(const QModelIndex &index) const;
    QByteArray* getByteArraySource() { return m_byteSource; }
public slots:
    void modelSourceArrayChanged();
private:
    int m_hexColumnCount;
    QByteArray *m_byteSource;
};

#endif // HEXITEMMODEL_H
