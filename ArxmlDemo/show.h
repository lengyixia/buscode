#ifndef SHOW_H
#define SHOW_H
#include <arxmlfile.h>
#include <QtXml/QDomDocument>
#include <QFile>
#include <QTreeWidget>
class Show
{
public:
    Show();
    void visitTree(std::shared_ptr<InterfaceInformation> &interfaceInfo,QTreeWidgetItem *item);
    void parseFile(QTreeWidgetItem *Item,ArxmlFile * ar);
    void vistEndpoint(std::shared_ptr<Endpoint> p,QTreeWidgetItem *parent_Item);
    void visitSd(std::shared_ptr<ServiceDiscocery> sd,QTreeWidgetItem *parent_Item);
    void vistEventGroup(std::shared_ptr<std::vector< std::shared_ptr<EventGroup>>>eventGroup,QTreeWidgetItem *parent_Item);
    void vistField(std::shared_ptr<std::vector< std::shared_ptr<FieldInfo>>>eventGroup,QTreeWidgetItem *parent_Item);
    void vistCpp(std::shared_ptr<Cpp> Cpp,QTreeWidgetItem *parent_Item);
    void visiSubElement( std::shared_ptr<std::vector<std::shared_ptr<SubElement>>> subelement,QTreeWidgetItem *parent_Item);
    void vistComputh(std::shared_ptr<CompuMethod> compu,QTreeWidgetItem *parent_Item);
    void vistDataConstrs(std::shared_ptr<DataConstrs>,QTreeWidgetItem *parent_Item);
    void vistGet(std::shared_ptr<Getting> get,QTreeWidgetItem *parent_Item);
    void vistSet(std::shared_ptr<Setting> set,QTreeWidgetItem *parent_Item);
    void vistNotifier(std::shared_ptr<Notifier> no,QTreeWidgetItem *parent_Item);
    void visitMethod(std::shared_ptr<std::vector< std::shared_ptr<MethodInfo>>>method,QTreeWidgetItem *parent_Item);
    void vistArgument(std::shared_ptr<std::vector< std::shared_ptr<ArgumentData>>> argu,QTreeWidgetItem *parent_Item);
    void visitRequired(std::shared_ptr<std::vector< std::shared_ptr<RequiredServiceInstaceInfo>>>requ,QTreeWidgetItem *parent_Item);
    void visitProvided(std::shared_ptr<std::vector< std::shared_ptr<ProvidedServiceInstaceInfo>>>pro,QTreeWidgetItem *parent_Item);
    void visitClientConfig(std::shared_ptr<ClientConfig>client,QTreeWidgetItem *parent_Item);
    void visitServiceConfig(std::shared_ptr<ServerConfig>server,QTreeWidgetItem *parent_Item);

};

#endif // SHOW_H
