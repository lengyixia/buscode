#ifndef LINMSGDISPLAYDIALOG_H
#define LINMSGDISPLAYDIALOG_H

#include "dbdisplaydialog.h"

//LIN消息选择对话框
//主要功能：在LIN消息配置界面中点击第一列可以通过该窗口来选择一条LIN消息
class LinMsgDisplayDialog : public DbDisplayDialog
{
    Q_OBJECT
public:
    explicit LinMsgDisplayDialog(QWidget *parent = nullptr);

    //<ret,chnName,msgName,id>
    std::tuple<bool,QString,QString,quint8> getMessage();
    std::tuple<bool,QString,QString,quint8> getMessage(const Channel &chn);

protected:
    StateMap buildModels() override;

private:
    void createLinMessagesItem(QStandardItem *chnNameItem);
    void createLinNodesItem(QStandardItem *chnNameItem);
    std::tuple<bool,QString,QString,quint8> getSelectResult();
};

#endif // LINMSGDISPLAYDIALOG_H
