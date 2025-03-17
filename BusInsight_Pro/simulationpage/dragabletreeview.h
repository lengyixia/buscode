#ifndef DRAGABLETREEVIEW_H
#define DRAGABLETREEVIEW_H

#include <QTreeView>

class DragableTreeView : public QTreeView
{
    Q_OBJECT
public:
    explicit DragableTreeView(QWidget *parent = nullptr);

signals:

};

#endif // DRAGABLETREEVIEW_H
