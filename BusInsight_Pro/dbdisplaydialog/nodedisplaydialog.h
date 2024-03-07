#ifndef NODEDISPLAYDIALOG_H
#define NODEDISPLAYDIALOG_H

#include "dbdisplaydialog.h"


class NodeDisplayDialog : public DbDisplayDialog
{
    Q_OBJECT
public:
    explicit NodeDisplayDialog(QWidget *parent = nullptr);

    QList<QPair<QString,QString>> getNodeName();
    QString getNodeName(const Channel &chn);

protected:
    bool buildModels() override;

private:
    QList<QPair<QString,QString>> getSelectResult();
};

#endif // NODEDISPLAYDIALOG_H
