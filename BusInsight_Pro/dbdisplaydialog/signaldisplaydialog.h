#ifndef SIGNALDISPLAYDIALOG_H
#define SIGNALDISPLAYDIALOG_H

#include "dbdisplaydialog.h"
#include "channel.h"

class SignalDisplayDialog : public DbDisplayDialog
{
    Q_OBJECT
public:
    explicit SignalDisplayDialog(QWidget *parent = nullptr);

    //返回<vname,signame>
    QList<std::pair<QString,QString>> getBaseSignalInfo(DbDisplayDialog::ChannelFlag flag = DbDisplayDialog::kAllFlag);
    QList<std::pair<QString,QString>> getBaseSignalInfo(const Channel &chn);
    //返回<vname,signame,id>
    QList<std::tuple<QString,QString,quint32>> getAllSignalInfo(DbDisplayDialog::ChannelFlag flag = DbDisplayDialog::kAllFlag);
    QList<std::tuple<QString,QString,quint32>> getAllSignalInfo(const Channel &chn);

protected:
    bool buildModels() override;

private:
    void createCanMessageItem(QStandardItem *chnNameItem);
    void createCanSignalItem(QStandardItem *chnNameItem);
    void createLinMessageItem(QStandardItem *chnNameItem);
    void createLinSignalItem(QStandardItem *chnNameItem);
    void createFxrMessageItem(QStandardItem *chnNameItem);
    void createFxrSignalItem(QStandardItem *chnNameItem);

    QList<std::pair<QString,QString>> getBaseResult();
    QList<std::tuple<QString,QString,quint32>> getAllResult();
};

#endif // SIGNALDISPLAYDIALOG_H
