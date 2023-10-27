#ifndef FILTERTREEWIDGET_H
#define FILTERTREEWIDGET_H

#include <QTreeWidget>
class MonitorRow;
class MonitorFilterData;

class FilterTreeWidget : public QTreeWidget
{
    Q_OBJECT
    enum FilterColumns { CHN,FRAMETYPE,DIR,ID };
public:
    FilterTreeWidget(MonitorFilterData &filterData,QWidget *parent = nullptr);

    void appendData(const QList<QVariant> &row);
    void removeAllData();
    void updateUi();

signals:
    void filterDataChange();

private:
    void initParentItem();
    void addDataToFilter(const QString &data,FilterColumns col);
    void delDataToFilter(const QString &data,FilterColumns col);


private slots:
    void onItemClicked(QTreeWidgetItem *item, int column);

private:
    MonitorFilterData &m_filterData;
    QList<QTreeWidgetItem*> m_parentItemList;
    QMap<QString,QPair<int,QTreeWidgetItem*>> m_chnMap;
    QMap<QString,QPair<int,QTreeWidgetItem*>> m_typeMap;
    QMap<QString,QPair<int,QTreeWidgetItem*>> m_dirMap;
    QMap<QString,QPair<int,QTreeWidgetItem*>> m_idMap;
};

#endif // FILTERTREEWIDGET_H
