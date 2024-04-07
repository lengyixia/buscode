#ifndef NODEDISPLAYDIALOG_H
#define NODEDISPLAYDIALOG_H

#include "dbdisplaydialog.h"

class NodeDisplayDialog : public DbDisplayDialog
{
    Q_OBJECT
public:
    explicit NodeDisplayDialog(QWidget *parent = nullptr);

    QList<QPair<QString,QString>> getNodeName(DbDisplayDialog::ChannelFlag flag = DbDisplayDialog::kAllFlag);
    QString getNodeName(const Channel &chn);

protected:
    bool buildModels() override;

private:
    void createCanNodeItem(QStandardItem *chnNameItem);
    void createLinNodeItem(QStandardItem *chnNameItem);
    void createFxrNodeItem(QStandardItem *chnNameItem);
    QList<QPair<QString,QString>> getSelectResult();
};

#endif // NODEDISPLAYDIALOG_H
