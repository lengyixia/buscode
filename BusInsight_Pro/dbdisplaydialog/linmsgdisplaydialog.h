#ifndef LINMSGDISPLAYDIALOG_H
#define LINMSGDISPLAYDIALOG_H

#include "dbdisplaydialog.h"

class LinMsgDisplayDialog : public DbDisplayDialog
{
    Q_OBJECT
public:
    explicit LinMsgDisplayDialog(QWidget *parent = nullptr);

    //<ret,chnName,msgName,id>
    std::tuple<bool,QString,QString,quint8> getMessage();
    std::tuple<bool,QString,QString,quint8> getMessage(const Channel &chn);

protected:
    bool buildModels() override;

private:
    void createLinMessagesItem(QStandardItem *chnNameItem);
    void createLinNodesItem(QStandardItem *chnNameItem);
    std::tuple<bool,QString,QString,quint8> getSelectResult();
};

#endif // LINMSGDISPLAYDIALOG_H
