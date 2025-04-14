#include "samelevelselectionmodel.h"

SameLevelSelectionModel::SameLevelSelectionModel(QAbstractItemModel *model, QObject *parent)
    : QItemSelectionModel(model, parent)
{

}

int getNodeDepth(const QModelIndex& index) {
    int depth = 0;
    QModelIndex current = index;
    while (current.isValid())
    {
        current = current.parent();
        depth++;
    }
    return depth;
}

void SameLevelSelectionModel::select(const QItemSelection &selection, QItemSelectionModel::SelectionFlags command)
{
    QItemSelection currentSelection = this->selection();
    QModelIndexList currentIndexes = currentSelection.indexes();

    if (!currentIndexes.isEmpty() && !selection.isEmpty())
    {
        int currentDepth = getNodeDepth(currentIndexes.first());
        int newDepth = getNodeDepth(selection.indexes().first());

        if (newDepth != currentDepth)
        {
            clearSelection();
        }
    }

    QItemSelectionModel::select(selection, command);
}
