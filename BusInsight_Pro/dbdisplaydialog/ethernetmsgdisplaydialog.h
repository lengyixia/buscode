#ifndef ETHERNETMSGDISPLAYDIALOG_H
#define ETHERNETMSGDISPLAYDIALOG_H

#include "dbdisplaydialog.h"

class EthernetMsgDisplayDialog : public DbDisplayDialog
{
    Q_OBJECT
public:
    explicit EthernetMsgDisplayDialog(QWidget *parent = nullptr);
    //<ret,chnName,msgName,id>
    std::tuple<bool,QString,QString,quint32> getService();
    std::tuple<bool,QString,QString,quint32> getService(const Channel &chn);

signals:

protected:
    StateMap buildModels() override;

private:
    void createInterfacesItem(QStandardItem *chnNameItem);
    void createPdusItem(QStandardItem *chnNameItem);
    // 返回值 通道名称 服务名称 服务id
    std::tuple<bool,QString,QString,quint32> getSelectResult();

private:
    // 后期通过给SDK函数传入Channel获取下列参数
    QStringList m_ArxmlFiles;
    QStringList m_Interfaces;
    QStringList m_Pdus;
    QMap<QString, QStringList> m_ServiceMap;


};

#endif // ETHERNETMSGDISPLAYDIALOG_H
