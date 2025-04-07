#ifndef ETHERNETPROPERTIESDELEGATE_H
#define ETHERNETPROPERTIESDELEGATE_H

#include <QStyledItemDelegate>
class EthernetPeriodicMessage;

class EthernetPropertiesDelegate : public QStyledItemDelegate
{
    Q_OBJECT
public:
    explicit EthernetPropertiesDelegate(QList<EthernetPeriodicMessage*> &periodicMessages, QObject *parent = nullptr);
    QWidget *createEditor(QWidget *parent, const QStyleOptionViewItem &option, const QModelIndex &index) const override;
    void setEditorData(QWidget *editor, const QModelIndex &index) const override;
    void setModelData(QWidget *editor, QAbstractItemModel *model, const QModelIndex &index) const override;
    void updateEditorGeometry(QWidget *editor, const QStyleOptionViewItem &option, const QModelIndex &index) const override;

private:
    QList<EthernetPeriodicMessage*> &m_periodicMessages;

};

#endif // ETHERNETPROPERTIESDELEGATE_H
