#ifndef FXRSIGDELEGATE_H
#define FXRSIGDELEGATE_H

#include <QStyledItemDelegate>
#include <sstream>
#include <iomanip>
class FxrPeriodicMessage;

class FxrSigDelegate : public QStyledItemDelegate
{
public:
    FxrSigDelegate(QList<FxrPeriodicMessage*> &fxrPeriodicMsgs,QObject *parent = nullptr);

    QWidget *createEditor(QWidget *parent, const QStyleOptionViewItem &option, const QModelIndex &index) const override;
    void setEditorData(QWidget *editor, const QModelIndex &index) const override;
    void setModelData(QWidget *editor, QAbstractItemModel *model, const QModelIndex &index) const override;
    void updateEditorGeometry(QWidget *editor, const QStyleOptionViewItem &option, const QModelIndex &index) const override;

    int getDecimalPlaces(double factor) const;
private:
    QList<FxrPeriodicMessage*> &m_fxrPeriodicMsgs;
};

#endif // FXRSIGDELEGATE_H
