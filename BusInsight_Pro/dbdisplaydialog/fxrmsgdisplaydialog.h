#ifndef FXRMSGDISPLAYDIALOG_H
#define FXRMSGDISPLAYDIALOG_H

#include "dbdisplaydialog.h"
#include "FibexKey.h"

//FlexRay消息选择对话框
//主要功能：在FlexRay消息配置界面中点击第一列可以通过该窗口来选择一条FlexRay消息
class FxrMsgDisplayDialog : public DbDisplayDialog
{
    Q_OBJECT
public:
    explicit FxrMsgDisplayDialog(QWidget *parent = nullptr);

    //<ret,chnName,msgName,key>
    std::tuple<bool,QString,QString,FibexFrameKey> getMessage();
    std::tuple<bool,QString,QString,FibexFrameKey> getMessage(const Channel &chn);

protected:
    StateMap buildModels() override;

private:
    void createFxrMessagesItem(QStandardItem *chnNameItem);
    void createFxrNodesItem(QStandardItem *chnNameItem);
    std::tuple<bool,QString,QString,FibexFrameKey> getSelectResult();
};

#endif // FXRMSGDISPLAYDIALOG_H
