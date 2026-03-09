#ifndef CONFIGSIGNALMODEL_H
#define CONFIGSIGNALMODEL_H

#include <QAbstractTableModel>

class ConfigSignal;

class ConfigSignalModel : public QAbstractTableModel
{
    Q_OBJECT
public:
    explicit ConfigSignalModel(QList<ConfigSignal*> &configSignals, QObject *parent = nullptr);
    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    int columnCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;
    QVariant headerData(int section, Qt::Orientation orientation, int role = Qt::DisplayRole) const override;
    void appendNewRow(int row);

private:
    QList<ConfigSignal*> &m_configSignals;
    QList<QString> m_horizontalHeaders = {"Signal Name", "ByteOrder", "Value Type", "Length", "StartBit", "InitValue", "Factor", "Offset"};

};

#endif // CONFIGSIGNALMODEL_H
