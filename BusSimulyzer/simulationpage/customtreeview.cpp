#include "customtreeview.h"
#include "samelevelselectionmodel.h"
#include <QDebug>

CustomTreeView::CustomTreeView(QWidget *parent) : QTreeView(parent)
{
    setSelectionMode(QAbstractItemView::ExtendedSelection);
}

void CustomTreeView::setModel(QAbstractItemModel *model)
{
    QTreeView::setModel(model);
    SameLevelSelectionModel *customSelectionModel = new SameLevelSelectionModel(model, this);
    setSelectionModel(customSelectionModel);
}
