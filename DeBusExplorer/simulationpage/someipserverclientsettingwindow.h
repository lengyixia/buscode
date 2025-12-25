#ifndef SOMEIPSERVERCLIENTSETTINGWINDOW_H
#define SOMEIPSERVERCLIENTSETTINGWINDOW_H

#include <QMainWindow>
#include <QList>
#include <QMap>
#include <QStandardItem>
#include <QSet>

#include "someiptracemodel.h"
#include "someipmanager.h"

struct ElementValue;


class SomeipTraceModel;
class FieldModel;
class MethodModel;
class EventGroupModel;
class FieldItem;
class FieldModel;
class PythonHandlerControl;
class SomeIpManager;
class FieldDelegate;
class MethodDelegate;

typedef std::vector<char> RawByteArray;
using FieldDataPair = QPair<QString, QByteArray>;
using ServiceInstanceInfoPair = QPair<QString/*instancename.arxmlfilePath*/, QList<FieldDataPair>/*存储实例中field对应报文，加载项目时如果是Offer或者Required有set方法，需要进行设置*/>;
using ServiceInstancePythonInfoPait  = QPair<QString/*instancename.arxmlfilePath*/, QString/*python Path*/>;
using RequiredInstanceInfoPair = QPair<QString/*instancename.arxmlfilePath*/, QList<uint16_t>/*存储订阅的事件组id*/>;


namespace Ui {
class SomeipServerClientSettingWindow;
}

class SomeipServerClientSettingWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit SomeipServerClientSettingWindow(QWidget *parent = nullptr);
    ~SomeipServerClientSettingWindow();

    QList<RequiredInstanceInfoPair> getRequiredInstanceParamit();
    QList<ServiceInstanceInfoPair> getOfferInstanceDataParamit(); // 获取配置的服务，以及服务中field的数据
    QList<ServiceInstancePythonInfoPait> getOfferInstancePythonParamit(); // 获取配置的服务，以及服务绑定的python脚本路劲
    void configRequiredInstanceParamit(const QList<RequiredInstanceInfoPair> &instanceInfo);
    void configOfferInstanceDataParamit(const QList<ServiceInstanceInfoPair> &instanceInfo);
    void configOfferInstancePythonParamit(const QList<ServiceInstancePythonInfoPait> &instanceInfo);

public:

public slots:
    void onSigRecvFieldValue(ServiceId serviceId, MethodId method, const QString& fieldName, const QByteArray& bytes,int status); // field数据更改刷新树结构
    void onsubscripteStateChange(const QList<SubscriptState> &offersState, const QList<SubscriptState> &requiredState);
    void onSigRecvMethodValue(ServiceId serviceId, MethodId method, const QByteArray &bytes, char returnCode);
    void onupdataMethodOutValueItem(ServiceId serviceId, MethodId methodId, CharVector inData, CharVector outData);

private slots:
    void on_serviceView_clicked(const QModelIndex &index);
    void onAddInstance();
    void onClearAllInstance();
    void onSubscriptInfoSettings();
    void on_pb_clearTrace_clicked();
    void on_pb_methodCall_clicked();
    void on_pb_Get_clicked();
    void on_pb_Set_clicked();
    void on_pb_Apply_clicked();

    void on_serviceView_customContextMenuRequested(const QPoint &pos);

private:
    Ui::SomeipServerClientSettingWindow *ui;
    QList<QPair<QString/*filename*/, QString/*instancename*/>> m_loadedInstanceList;
    QList<QPair<QString, QString>> m_InstanceList;
    QSet<QString> m_instanceSet;
    QStandardItem *p_CurrentClickItem = nullptr;
    QStandardItem *p_TopInstanceItem = nullptr;
    // tool bar
    QAction *m_addAct=nullptr;
    QAction *m_clearAct=nullptr;
    QAction *m_settings=nullptr;

private:
    void initToolBar();
    // 注册信号中的自定义类型，创建分割线
    void initWindow();
    void switchToFieldPage(const QString &fieldName);
    void switchToMethodPage(const QString &methodName);
    bool addInstanceItem(const QPair<QString, QString> selectResult);
    // 加载项目使用 role: 0 client 1 server
    bool configInstance(QStandardItem *itemParent);
    void removeInstance(const QString &arxmlfilePath, const QString &instanceName);
    bool isFieldDataChanged(ServiceId serviceid, MethodId methodid, const QByteArray &data);
    bool isMethodDataChanged(ServiceId serviceid, MethodId methodid, const QByteArray &data);
    QStandardItem *getInstanceItemByServiceId(ServiceId serviceid);
    void bindPythonScript(const QString &arxmlfilePath, const QString &instanceName, const QString &pythonPath);
    SomeipTraceModel *p_TraceModel{nullptr};
    QStandardItemModel *p_ServiceModel{nullptr};
    QStandardItemModel *p_PropertiesModel{nullptr};
    FieldModel *p_FieldModel{nullptr};
    MethodModel *p_MethodModel{nullptr};
    FieldDelegate* p_fieldDelegate{nullptr};
    MethodDelegate* p_methodDelegate{nullptr};
    QMenu *p_instanceMenu{nullptr};
    QMenu *p_fieldMenu{nullptr};
    QMenu *p_methodMenu{nullptr};
    SomeIpManager* someIpManger{nullptr};
    PythonHandlerControl* m_pythonHandler;
    QSet<QString> m_pythonLoadStsSet;
    QMap<ServiceId, QStandardItem*> m_instanceMap;

    QMap<QString/*instanceid.fieldid*/, QByteArray> m_methoddataMap;
    QMap<QString/*intsnaceid.fieldid*/, QByteArray> m_fielddataMap;

    // 加载项目时使用
    void addInstanceItemAsService(const QPair<QString, QString>& infoPair, const QList<QPair<QString, QByteArray>> &dataInfo);
    void addInstanceItemAsClient(const QPair<QString, QString>& infoPair, QList<EventId> eventList);
    void addCallProcess(const QString &name, Direction_ENUM direction, const QString &status, const QByteArray &rawData);
};

#endif // SOMEIPSERVERCLIENTSETTINGWINDOW_H
