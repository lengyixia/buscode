#ifndef PANELSIGANALDISPLAYDIALOG_H
#define PANELSIGANALDISPLAYDIALOG_H

#include "dbdisplaydialog.h"
#include "channel.h"

//panel信号选择窗口
class PanelSiganalDisplayDialog : public DbDisplayDialog
{
    Q_OBJECT
public:
    explicit PanelSiganalDisplayDialog(QWidget *parent = nullptr);

    //返回<vname,signame>
    QList<std::pair<QString,QString>> getBaseSignalInfo(DbDisplayDialog::ChannelFlag flag = DbDisplayDialog::kAllFlag);
    QList<std::pair<QString,QString>> getBaseSignalInfo(const Channel &chn);
    //返回<vname,signame,id>
    QList<std::tuple<QString,QString,quint32>> getAllSignalInfo(DbDisplayDialog::ChannelFlag flag = DbDisplayDialog::kAllFlag);
    QList<std::tuple<QString,QString,quint32>> getAllSignalInfo(const Channel &chn);

    void showEsPanelSiganelDisDialog(int);
    void setItemsVisibility(int column, bool visible);
    void setItemAndChildrenVisibility(QStandardItem *item, bool visible);

protected:
    bool buildModels() override;

private:
    void createCanMessageDispersedItem(QStandardItem *chnNameItem);
    void createCanMessageSimulationItem(QStandardItem *chnNameItem);
    void createCanMessageSigGroupItem(QStandardItem *chnNameItem);
    void createCanSignalItem(QStandardItem *chnNameItem);
    void createLinMessageItem(QStandardItem *chnNameItem);
    void createLinSignalItem(QStandardItem *chnNameItem);
    void createFxrMessageItem(QStandardItem *chnNameItem);
    void createFxrSignalItem(QStandardItem *chnNameItem);

    QList<std::pair<QString,QString>> getBaseResult();
    QList<std::tuple<QString,QString,quint32>> getAllResult();

    int m_mode;
};

#endif // PANELSIGANALDISPLAYDIALOG_H
