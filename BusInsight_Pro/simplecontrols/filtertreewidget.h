#ifndef FILTERTREEWIDGET_H
#define FILTERTREEWIDGET_H

#include <QTreeWidget>
class BusDataFrame;
class TraceFilterData;
class DgDoIpData;
class SomeIpRawData;

struct ChnItermFilterItem{
    quint64 number=0;
    QTreeWidgetItem* chnItem=nullptr;
    QMap<QString,QPair<quint64,QTreeWidgetItem*>> m_idMap;
};

//用于trace中过滤数据的控件
class FilterTreeWidget : public QTreeWidget
{
    Q_OBJECT

public:
    enum FilterColumns { CHN,FRAMETYPE,DIR,ID};
    FilterTreeWidget(TraceFilterData &filterData,QWidget *parent = nullptr);

    void appendData(const std::shared_ptr<BusDataFrame> &dataframe,bool isFiltered = false);
    void appendData(const std::shared_ptr<DgDoIpData> &dataFrame, bool isFiltered = false);
    void appendData(const std::shared_ptr<SomeIpRawData> &dataFrame, bool isFiltered = false);
    void removeAllData();
    void updateUi();
    void pythonSetFilter(const QString &data);
    void pythonRemoveFilter(const QString &data);
    void resetCount();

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
    /// @date: 2025.05.30 change by mahg
    /// @brief:把ID过滤选择放在 Chnnel 里面
    QMap<QString,ChnItermFilterItem> m_chnMap;
    QMap<QString,QPair<quint64,QTreeWidgetItem*>> m_typeMap;
    QMap<QString,QPair<quint64,QTreeWidgetItem*>> m_dirMap;

};

#endif // FILTERTREEWIDGET_H
