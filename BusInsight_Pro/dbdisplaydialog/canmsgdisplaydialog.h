#ifndef CANMSGDISPLAYDIALOG_H
#define CANMSGDISPLAYDIALOG_H

#include "dbdisplaydialog.h"

//CAN消息选择对话框
//主要功能：在CAN消息配置界面中点击第一列可以通过该窗口来选择一条CAN消息
class CanMsgDisplayDialog : public DbDisplayDialog
{
    Q_OBJECT
public:
    explicit CanMsgDisplayDialog(QWidget *parent = nullptr);

    //<ret,chnName,msgName,id>
    std::tuple<bool,QString,QString,quint32> getMessage();
    std::tuple<bool,QString,QString,quint32> getMessage(const Channel &chn);

protected:
    StateMap buildModels() override;

private:
    void createCanMessagesItem(QStandardItem *chnNameItem);
    void createCanNodesItem(QStandardItem *chnNameItem);
    std::tuple<bool,QString,QString,quint32> getSelectResult();
};

#endif // CANMSGDISPLAYDIALOG_H
