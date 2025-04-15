#include "samelevelselectionmodel.h"

SameLevelSelectionModel::SameLevelSelectionModel(QAbstractItemModel *model, QObject *parent)
    : QItemSelectionModel(model, parent)
{

}

int getDepth(const QModelIndex& index) {
    int depth = 0;
    QModelIndex current = index;
    while (current.isValid()) {
        current = current.parent();
        depth++;
    }
    return depth;
}

void SameLevelSelectionModel::select(const QModelIndex &index, QItemSelectionModel::SelectionFlags command)
{
    int newDepth = getDepth(index);
    if (currentDepth == -1)
    {
        currentDepth = newDepth;
        QItemSelectionModel::select(index, command);
    }
    else if (newDepth == currentDepth)
    {
        QItemSelectionModel::select(index, command);
    }
    else
    {
        if (command & QItemSelectionModel::Select)
        {
            clearSelection();
            currentDepth = newDepth;
            QItemSelectionModel::select(index, QItemSelectionModel::Select);
        }
    }
}

void SameLevelSelectionModel::select(const QItemSelection &selection, QItemSelectionModel::SelectionFlags command)
{
    QList<int> depths;
    for (const auto& range : selection)
    {
        for (int row = range.top(); row <= range.bottom(); ++row)
        {
            for (int col = range.left(); col <= range.right(); ++col)
            {
                QModelIndex index = range.model()->index(row, col, range.parent());
                depths.append(getDepth(index));
            }
        }
    }
    if (depths.size() > 1)
    {
        int firstDepth = depths.first();
        for (int depth : depths)
        {
            if (depth != firstDepth)
            {
                clearSelection();
                currentDepth = -1;
                return;
            }
        }
    }
    QItemSelectionModel::select(selection, command);
}
