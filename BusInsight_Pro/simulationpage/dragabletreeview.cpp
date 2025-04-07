#include "dragabletreeview.h"

DragableTreeView::DragableTreeView(QWidget *parent)
    : QTreeView(parent)
{
     setDragEnabled(true);
     setAcceptDrops(true);
     setDropIndicatorShown(true);
}
