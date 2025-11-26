#ifndef SIGNALDISPLAYDIALOG_H
#define SIGNALDISPLAYDIALOG_H

#include "dbdisplaydialog.h"
#include "channel.h"
#include "someiphelp.h"

class Cpp;

struct SigInfo
{
    QString m_sigName;
    QString m_fileName; //存储文件名(arxml)或帧名
    std::shared_ptr<Cpp> m_cpp;
    bool m_isField=false;
};

//节点选择窗口，在需要选择一个数据库信号时会使用（如：在datawindow和graphicwindow中就需要添加信号）
//主要功能：根据设置虚拟端口来展示该端口数据库中所有的信号信息
class SignalDisplayDialog : public DbDisplayDialog
{
    Q_OBJECT
public:
    explicit SignalDisplayDialog(QWidget *parent = nullptr);

    //返回<vname,signame>
    QList<std::pair<QString,SigInfo>> getBaseSignalInfo(DbDisplayDialog::ChannelFlag flag = DbDisplayDialog::kAllFlag);
    //返回值中含有帧名称
    QList<std::pair<QString,SigInfo>> getBaseFrameSignalInfo(DbDisplayDialog::ChannelFlag flag = DbDisplayDialog::kAllFlag);
    QList<std::pair<QString,SigInfo>> getBaseSignalInfo(const Channel &chn);
    //返回<vname,signame,id>
    QList<std::tuple<QString,QString,quint32>> getAllSignalInfo(DbDisplayDialog::ChannelFlag flag = DbDisplayDialog::kAllFlag);
    QList<std::tuple<QString,QString,quint32>> getAllSignalInfo(const Channel &chn);

protected:
    StateMap buildModels() override;

private:
    void createCanMessageItem(QStandardItem *chnNameItem);
    void createCanSignalItem(QStandardItem *chnNameItem);
    void createLinMessageItem(QStandardItem *chnNameItem);
    void createLinSignalItem(QStandardItem *chnNameItem);
    void createFxrMessageItem(QStandardItem *chnNameItem);
    void createFxrSignalItem(QStandardItem *chnNameItem);
    void createSomeIpMessageItem(QStandardItem *ethRootItem);
    void expandSomeIpInstanceItem(QStandardItem *instanceItem);
    void expandSomeIpFieldItem(QStandardItem *fieldItem) override;
    void makeItemByCategory(std::shared_ptr<Cpp> cpp,QStandardItem *parentItem);
    void makeVectorItem(std::shared_ptr<Cpp> cpp,QStandardItem *parentItem,PARENT_ITEM_TYPE pItemType,const QString &cppName="",int index=0);
    void makeArrayItem(std::shared_ptr<Cpp> cpp,QStandardItem *parentItem,PARENT_ITEM_TYPE pItemType,const QString &cppName = "",int index=0);
    void makeStructureItem(std::shared_ptr<Cpp> cpp,QStandardItem *parentItem,PARENT_ITEM_TYPE pItemType,const QString &cppName="",int index=0);
    void configTypeReferenceItem(QStandardItem *item, std::shared_ptr<Cpp> cpp);
    void constructPathInfo(QStandardItem *parentItem,QStandardItem *item,const QString &addString);
    QString getVector2StName(std::shared_ptr<Cpp> cpp);
    QList<std::pair<QString,SigInfo>> getBaseResult();
    QList<std::pair<QString,SigInfo>> getBaseFSResult();//返回值中包含帧名称
    QList<std::tuple<QString,QString,quint32>> getAllResult();
    QStandardItem *m_ethRootItem=nullptr;
};

#endif // SIGNALDISPLAYDIALOG_H
