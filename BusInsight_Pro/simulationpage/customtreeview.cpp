#include "customtreeview.h"
#include "samelevelselectionmodel.h"
#include <QDebug>

CustomTreeView::CustomTreeView(QWidget *parent) : QTreeView(parent)
{
    qDebug() << "aaaaaaaaaaasdsadsadsadsadsadsa";
    setSelectionMode(QAbstractItemView::ExtendedSelection);
}

void CustomTreeView::setModel(QAbstractItemModel *model)
{
    QTreeView::setModel(model);
    qDebug() << "setModel";
    SameLevelSelectionModel *customSelectionModel = new SameLevelSelectionModel(model, this);
    setSelectionModel(customSelectionModel);
}
