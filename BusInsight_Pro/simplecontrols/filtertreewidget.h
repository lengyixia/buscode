#ifndef FILTERTREEWIDGET_H
#define FILTERTREEWIDGET_H

#include <QTreeWidget>
class BusDataFrame;
class TraceFilterData;

//用于trace中过滤数据的控件
class FilterTreeWidget : public QTreeWidget
{
    Q_OBJECT
    enum FilterColumns { CHN,FRAMETYPE,DIR,ID };
public:
    FilterTreeWidget(TraceFilterData &filterData,QWidget *parent = nullptr);

    void appendData(const std::shared_ptr<BusDataFrame> &dataframe,bool isFiltered = false);
    void removeAllData();
    void updateUi();
    void pythonSetFilter(const QString &data);
    void pythonRemoveFilter(const QString &data);

signals:
    void filterDataChange();

private:
    void initParentItem();
    void addDataToFilter(const QString &data,FilterColumns col);
    void delDataToFilter(const QString &data,FilterColumns col);


private slots:
    void onItemClicked(QTreeWidgetItem *item, int column);

private:
    TraceFilterData &m_filterData;
    QList<QTreeWidgetItem*> m_parentItemList;
    QMap<QString,QPair<quint64,QTreeWidgetItem*>> m_chnMap;
    QMap<QString,QPair<quint64,QTreeWidgetItem*>> m_typeMap;
    QMap<QString,QPair<quint64,QTreeWidgetItem*>> m_dirMap;
    QMap<QString,QPair<quint64,QTreeWidgetItem*>> m_idMap;
};

#endif // FILTERTREEWIDGET_H
