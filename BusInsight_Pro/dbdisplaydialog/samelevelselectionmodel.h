#ifndef SAMELEVELSELECTIONMODEL_H
#define SAMELEVELSELECTIONMODEL_H

#include <QItemSelectionModel>

class SameLevelSelectionModel : public QItemSelectionModel
{
    Q_OBJECT
public:
    explicit SameLevelSelectionModel(QAbstractItemModel *model, QObject *parent = nullptr);
    void select(const QModelIndex &index, SelectionFlags command) override;
    void select(const QItemSelection& selection, SelectionFlags command) override;
private:
    int currentDepth = -1;

signals:

};

#endif // SAMELEVELSELECTIONMODEL_H
