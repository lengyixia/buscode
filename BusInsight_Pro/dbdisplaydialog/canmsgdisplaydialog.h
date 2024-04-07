#ifndef CANMSGDISPLAYDIALOG_H
#define CANMSGDISPLAYDIALOG_H

#include "dbdisplaydialog.h"

class CanMsgDisplayDialog : public DbDisplayDialog
{
    Q_OBJECT
public:
    explicit CanMsgDisplayDialog(QWidget *parent = nullptr);

    //<ret,chnName,msgName,id>
    std::tuple<bool,QString,QString,quint32> getMessage();
    std::tuple<bool,QString,QString,quint32> getMessage(const Channel &chn);

protected:
    bool buildModels() override;

private:
    void createCanMessagesItem(QStandardItem *chnNameItem);
    void createCanNodesItem(QStandardItem *chnNameItem);
    std::tuple<bool,QString,QString,quint32> getSelectResult();
};

#endif // CANMSGDISPLAYDIALOG_H
