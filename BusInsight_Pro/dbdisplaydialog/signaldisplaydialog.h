#ifndef SIGNALDISPLAYDIALOG_H
#define SIGNALDISPLAYDIALOG_H

#include "dbdisplaydialog.h"
#include "channel.h"

class SignalDisplayDialog : public DbDisplayDialog
{
    Q_OBJECT
public:
    explicit SignalDisplayDialog(QWidget *parent = nullptr);

    //返回<vname,signame,id>
    QList<std::tuple<QString,QString,quint32>> getSignalInfo();
    QList<std::tuple<QString,QString,quint32>> getSignalInfo(const Channel &chn);

protected:
    bool buildModels() override;

private:
    QList<std::tuple<QString,QString,quint32>> getSelectResult();
};

#endif // SIGNALDISPLAYDIALOG_H
