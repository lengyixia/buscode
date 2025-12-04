#ifndef ETHERNETMSGDISPLAYDIALOG_H
#define ETHERNETMSGDISPLAYDIALOG_H

#include "dbdisplaydialog.h"
#include <QList>


class EthernetMsgDisplayDialog : public DbDisplayDialog
{
    Q_OBJECT
public:
    explicit EthernetMsgDisplayDialog(QWidget *parent = nullptr);
    QList<QPair<QString, QString>> getSelectResult();

protected:
    StateMap buildModels() override;

public slots:
    void onArxmlFileUpdate();

private:
    int getNodeDepth(const QModelIndex& index);

};



#endif // ETHERNETMSGDISPLAYDIALOG_H
