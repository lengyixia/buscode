#ifndef PANELSIGANALDISPLAYDIALOG_H
#define PANELSIGANALDISPLAYDIALOG_H

#include "dbdisplaydialog.h"
#include "channel.h"
#include "GlobalDefine.h"

#include <sstream>
#include <iomanip>

typedef std::pair<bool,signalInfo> SelectedResult;
typedef QMap<QString,QList<signalInfo>> SignalGroupInfoMap;
typedef std::pair<bool,SignalGroupInfoMap> SelectSignalGroupResult;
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

    void fillSignalInfo(signalInfo &sigInfo,QString vname, QString signame, quint32 id);
    void fillsigGroupInfo(QMap<QString,QList<signalInfo>> &sigGroup,QString groupName,QString vname, quint32 id);

    void showEsPanelSiganelDisDialog(signalType type);
    void setItemsVisibility(int column, bool visible, signalType type);
    void setItemAndChildrenVisibility(QStandardItem *item, bool visible, signalType type);
    void setAllChildrenVisibility(QStandardItem *item, bool visible,signalType type);
    void setItemVisibilityFlags(QStandardItem *item, bool visible);

    int getDecimalPlaces(double factor) const;

protected:
    StateMap buildModels() override;

private:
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

    SelectedResult getAllResult();
    SelectSignalGroupResult getSignalGroup();

    signalType m_type;
};

#endif // PANELSIGANALDISPLAYDIALOG_H
