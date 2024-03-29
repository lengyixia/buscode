#ifndef FXRMSGDISPLAYDIALOG_H
#define FXRMSGDISPLAYDIALOG_H

#include "dbdisplaydialog.h"
#include "FibexKey.h"

class FxrMsgDisplayDialog : public DbDisplayDialog
{
    Q_OBJECT
public:
    explicit FxrMsgDisplayDialog(QWidget *parent = nullptr);

    //<ret,chnName,msgName,key>
    std::tuple<bool,QString,QString,FibexFrameKey> getMessage();
    std::tuple<bool,QString,QString,FibexFrameKey> getMessage(const Channel &chn);

protected:
    bool buildModels() override;

private:
    void createFxrMessagesItem(QStandardItem *chnNameItem);
    void createFxrNodesItem(QStandardItem *chnNameItem);
    std::tuple<bool,QString,QString,FibexFrameKey> getSelectResult();
};

#endif // FXRMSGDISPLAYDIALOG_H
