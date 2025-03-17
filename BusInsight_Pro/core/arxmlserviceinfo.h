#ifndef ARXMLSERVICEINFO_H
#define ARXMLSERVICEINFO_H

#include <QObject>
#include <QList>
#include <QMap>

#include "libarxml.h"
#include "databasemanager.h"


using loadResultNotice=std::function<void(int)>;

class ArxmlServiceInfo : public QObject
{
    Q_OBJECT
public:
    explicit ArxmlServiceInfo(QObject *parent = nullptr);
    void loadArxmlFile(const QString &name, loadResultNotice noticeFunction, bool isSync);
    void unloadArxmlFile(const QString &name);
    QList<QString> getFileListLoaded();
    QList<QString> getServicesListInFile(const QString &name);
    InterfaceInformation* getInterfaceInformation(const QString &name);
    QList<Field*> getFieldInInterface(InterfaceInformation* inif);
    QList<Method*> getMethodInInterface(InterfaceInformation *inif);
    Field *getFieldByName(const QString &name);
    Method *getMethodByName(const QString &name);


    QList<QString> getPdusInFile(const QString &name);
    QList<QString> getInterfacesInFile(const QString &name);
    QList<QString> getAllInterfaceInformation();
    QList<QString> getServicesInPdus(const QString &name);
    QList<QString> getServicesInInterface(const QString &name);
    bool isFieldHasGetting(uint8_t state);
    bool isFieldHasSetting(uint8_t state);
    bool isFieldHasNotifier(uint8_t state);
    bool isInterfaceProvide(InterfaceInformation *iif);
    QString getVlanIdStrByInterfaceNm(const QString &name);

signals:
    void arxmlFileUpdate();


private:
    QMap<QString, ServiceInterface> m_SerivceInterfaceMp;
    QMap<QString, LibArxml*> m_ArxmlMp;
    QList<QString> m_FileList;
    QMap<QString, QPair<DataBaseLoadState, LibArxml*>> m_FileLdSt;


};

#endif // ARXMLSERVICEINFO_H
