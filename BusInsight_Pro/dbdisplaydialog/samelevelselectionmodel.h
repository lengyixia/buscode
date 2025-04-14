#ifndef SAMELEVELSELECTIONMODEL_H
#define SAMELEVELSELECTIONMODEL_H

#include <QItemSelectionModel>

class SameLevelSelectionModel : public QItemSelectionModel
{
    Q_OBJECT
public:
    explicit SameLevelSelectionModel(QAbstractItemModel *model, QObject *parent = nullptr);
    void select(const QItemSelection &selection, SelectionFlags command) override;

signals:

};

#endif // SAMELEVELSELECTIONMODEL_H
