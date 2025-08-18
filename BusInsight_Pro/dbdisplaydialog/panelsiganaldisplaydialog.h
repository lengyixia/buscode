#ifndef PANELSIGANALDISPLAYDIALOG_H
#define PANELSIGANALDISPLAYDIALOG_H


#include "dbdisplaydialog.h"
#include "channel.h"
#include "GlobalDefine.h"
#include <sstream>
#include <iomanip>
#include <QStandardItem>


typedef std::pair<bool,signalInfo> SelectedResult;
typedef QMap<QString,QList<signalInfo>> SignalGroupInfoMap;
typedef std::pair<bool,SignalGroupInfoMap> SelectSignalGroupResult;
struct Cpp;
enum ParentItemType
{
    PARENT_IS_NULL,
    PARENT_IS_VECTOR,
    PARENT_IS_ARRAY,
    PARENT_IS_STRUCTURE,
};
enum UserRoleType
{
    FILE_ROLE=Qt::UserRole + 6,

};

//panel信号选择窗口
class PanelSiganalDisplayDialog : public DbDisplayDialog
{
    Q_OBJECT
public:
    explicit PanelSiganalDisplayDialog(QWidget *parent = nullptr);

    //返回SignalInfo
    SelectedResult getAllSignalInfo(DbDisplayDialog::ChannelFlag flag = DbDisplayDialog::kAllFlag);
    SelectSignalGroupResult  getSignalGroupInfo(DbDisplayDialog::ChannelFlag flag = DbDisplayDialog::kAllFlag);
    SelectedResult getAllSignalInfo(const Channel &chn);

    QStandardItem *getSomeipItem(const QString &itemInfo);

    /// @date: 2024.08.23 change by jyq
    /// @brief:根据选择的信号进行数据库查询信息，返回相应结构体
    void fillSignalInfo(signalInfo &sigInfo,QString vname, QString signame, quint32 id);
    void fillSomeIpFieldInfo(signalInfo &sigInfo, QStandardItem *item);

    /// @date: 2024.08.23 change by jyq
    /// @brief:根据选择的信号组进行数据库查询信息，返回相应信号组list
    void fillsigGroupInfo(QMap<QString,QList<signalInfo>> &sigGroup,QString groupName,QString vname, quint32 id);

    /// @date: 2024.08.23 change by jyq
    /// @brief:根据不同的组件的可见范围设置数据库的帧可见性
    void showEsPanelSiganelDisDialog(signalType type);
    void setItemsVisibility(int column, bool visible, signalType type);
    void setItemAndChildrenVisibility(QStandardItem *item, bool visible, signalType type);
    void setAllChildrenVisibility(QStandardItem *item, bool visible,signalType type);
    void setItemVisibilityFlags(QStandardItem *item, bool visible);
    void setSysVarShowType(const SysVarType& showType);
    // SOME/IP节点可见性相关函数
    void updateSomeIpNodeDisplayStateValueType(signalType type);
    void updateSomeIpNodeDisplayStateSignalType(const SysVarType& showType);
    void setSomeipItemVisibility(QStandardItem *item, const QString &target);

    /// @date: 2024.08.23 change by jyq
    /// @brief:计算数据库默认值的小数点位数
    int getDecimalPlaces(double factor) const;

protected:
    StateMap buildModels() override;

private:
    /// @date: 2024.08.23 change by jyq
    /// @brief:初始化数据库的帧显示

    //can...
    void createCanMessageDispersedItem(QStandardItem *chnNameItem);
    void createCanMessageSimulationItem(QStandardItem *chnNameItem);
    void createCanMessageSigGroupItem(QStandardItem *chnNameItem);
    void createCanSignalItem(QStandardItem *chnNameItem);

    //把模拟，离散量信号汇总到一起
    void createCanMessageItem(QStandardItem *chnNameItem);

    //flexray...
    void createFxrMessageDispersedItem(QStandardItem *chnNameItem);
    void createFxrMessageSimulationItem(QStandardItem *chnNameItem);
    void createFxrMessageSigGroupItem(QStandardItem *chnNameItem);
    void createFxrSignalItem(QStandardItem *chnNameItem);

    void createFrxMessageItem(QStandardItem *chnNameItem);
    void createSysVarItems(QStandardItem *sysVarRootItem);

    void createSomeIpMessageItem(QStandardItem *chnNameItem);
    void expandSomeIpInstanceItem(QStandardItem *instanceItem);
    void expandSomeIpFieldItem(QStandardItem *fieldItem) override;
    void makeTypeReferenceItem(std::shared_ptr<Cpp> cpp, QStandardItem *parentItem);
    void makeVectorItem(std::shared_ptr<Cpp> cpp, QStandardItem *parentItem, ParentItemType pItemType, const QString &cppName = "", int index = 0);
    void makeArrayItem(std::shared_ptr<Cpp> cpp, QStandardItem *parentItem, ParentItemType pItemType, const QString &cppName = "", int index = 0);
    void makeStructureItem(std::shared_ptr<Cpp> cpp, QStandardItem *parentItem, ParentItemType pItemType, const QString &cppName = "", int index = 0);
    void makeItemByCategory(std::shared_ptr<Cpp> cpp, QStandardItem *parentItem);
    void getVector2StName(std::shared_ptr<Cpp> cpp, QString &scName);
    void makeItemFieldInfo(QStandardItem *item, QStandardItem *parentItem, const QString &info);
    void setTypeReferenceItemType(QStandardItem *item, std::shared_ptr<Cpp> cpp);
    void updateItemVisable() override;
    void setItemFlagsRecursively(QStandardItem* rootItem, signalType type, bool enableItem);
    void processProxyNodeRecursive(const QModelIndex &proxyIndex,signalType type,bool enableItem);
    QStandardItem* findItemByUserRoleData(QStandardItem *item, const QString &itemInfo);

    void setTextNodeEnable();
    void setRecursiveTextNodeEnable(QStandardItem *item);
    void setNumberNodeEnable();
    void setRecursiveNumberNodeEnable(QStandardItem *item);
    void setAllNodenable();
    void setRecursiveAllNodenable(QStandardItem *item);
    /// @date: 2024.08.23 change by jyq
    /// @brief:选择信号及信号组
    SelectedResult getAllResult();
    SelectSignalGroupResult getSignalGroup();

    signalType m_type;
    SysVarType m_sysVarShowType{SysVarType::All};
    SysVarType m_fieldShowType{SysVarType::All};
    QStandardItem *m_sysVarRootItem{nullptr};
    QStandardItem *m_ethRootItem{nullptr};
};

#endif // PANELSIGANALDISPLAYDIALOG_H
