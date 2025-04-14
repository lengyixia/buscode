#ifndef ETHERNETMSGDISPLAYDIALOG_H
#define ETHERNETMSGDISPLAYDIALOG_H

#include "dbdisplaydialog.h"

struct RequiredServiceInstace;
struct ProvidedServiceInstace;

class EthernetMsgDisplayDialog : public DbDisplayDialog
{
    Q_OBJECT
public:
    explicit EthernetMsgDisplayDialog(QWidget *parent = nullptr);

signals:

protected:
    StateMap buildModels() override;

public:
    QList<QPair<QString, QString>> getSelectResult();

private:
    // 后期通过给SDK函数传入Channel获取下列参数
    QStringList m_ArxmlFiles;
    QStringList m_Interfaces;
    QStringList m_Pdus;
    QMap<QString, QStringList> m_ServiceMap;
    QMap<QString, QString> m_instanceMaptoInterface;



};

#endif // ETHERNETMSGDISPLAYDIALOG_H
