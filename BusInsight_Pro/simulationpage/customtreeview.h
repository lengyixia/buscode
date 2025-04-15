#ifndef CUSTOMTREEVIEW_H
#define CUSTOMTREEVIEW_H

#include <QTreeView>

class CustomTreeView : public QTreeView
{
    Q_OBJECT
public:
    explicit CustomTreeView(QWidget *parent = nullptr);
    void setModel(QAbstractItemModel *model) override;

signals:

};

#endif // CUSTOMTREEVIEW_H
