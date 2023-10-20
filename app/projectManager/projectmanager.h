#ifndef PROJECTMANAGER_H
#define PROJECTMANAGER_H
/// @date: 2023.08.30 change by name
/// @brief:
#include <QObject>
#include "xnode.h"
#include <QMap>
#include <QSettings>
#include "channel.h"
//#include "ChannelSelDialog.h"
//#include "statisticsdialog.h"
//#include "connectdialog.h"

namespace WizbusPorject {
enum Protocol:uchar{
    Protocol_CAN=0,
    Protocol_LIN=1,
    Protocol_ETH=2
};
typedef QMap<QString,QString> PortDBPath;
typedef QList<XNode*> NodeList;
class ProjectManager : public QObject
{
    Q_OBJECT
public:
    static ProjectManager* instance(){
        static  ProjectManager manager;
        return &manager;
    }
    XNode* creatNewNode(Protocol /*协议*/,
                        const QString&/*端口名*/,
                        NodeType/*节点类型*/,
                        const QString&/*节点名*/,
                        bool enable);

    void removeNode(XNode* node);
    void removeNode(Protocol /*协议*/,
                    const QString&/*端口名*/,
                    NodeType/*节点类型*/,
                    const QString&/*节点名*/);
    const NodeList& getAllNodes(Protocol);
    bool getProjectChanged();

    //加载配置
    void loadConfigFromFile(const QString& path);
    void saveConfgiToFile(const QString& path);

    //数据库地址设定
    void changDbPath(Protocol /*协议*/,QString/*通道名*/,QString/*数据库路径*/);
    const PortDBPath& getDbpathConfig(Protocol);

    void connectSignalAboutChannel();
//    ChannelSelDialog *m_channelSelDialog = nullptr;
//    StatisticsDialog *m_canStatisticsDialog = nullptr;  //can统计窗口（显示负载率）
//    ConnectDialog *m_connectDialog;
    QWidget *mw;
    bool devIsConnected();
    bool isChn();
    void getChannelList(const QList<Channel> &chnList);
    QList<Channel> m_chnList;
private:
    explicit ProjectManager(QObject *parent = nullptr);
    XNode* creatNewNode(Protocol /*协议*/
                        );
    //节点配置
    QMap<Protocol,NodeList> m_ProtocolNodeMap;
    //数据库配置
    QMap<Protocol,PortDBPath> portDbPath;

    QString ProtocolToString(Protocol);
    void readNodeConfig(Protocol,const QDomDocument& dom);
    void readDbConfig(Protocol,const QDomDocument& dom);
    bool hasChange=false;
    bool getNodeChanged();


signals:
    void projectReloaded();//当重新加载项目时发送

};

#define  ProIns ProjectManager::instance()
}

#endif // PROJECTMANAGER_H
