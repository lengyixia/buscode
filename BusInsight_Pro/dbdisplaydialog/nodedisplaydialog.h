#ifndef NODEDISPLAYDIALOG_H
#define NODEDISPLAYDIALOG_H

#include "dbdisplaydialog.h"

//节点选择窗口，在仿真页面中点击添加节点会调用该对话框
//主要功能：根据设置虚拟端口来展示该端口数据库中所有的节点信息
class NodeDisplayDialog : public DbDisplayDialog
{
    Q_OBJECT
public:
    explicit NodeDisplayDialog(QWidget *parent = nullptr);

    QList<QPair<QString,QString>> getNodeName(DbDisplayDialog::ChannelFlag flag = DbDisplayDialog::kAllFlag);
    QString getNodeName(const Channel &chn);

protected:
    StateMap buildModels() override;

private:
    void createCanNodeItem(QStandardItem *chnNameItem);
    void createLinNodeItem(QStandardItem *chnNameItem);
    void createFxrNodeItem(QStandardItem *chnNameItem);
    QList<QPair<QString,QString>> getSelectResult();
};

#endif // NODEDISPLAYDIALOG_H
