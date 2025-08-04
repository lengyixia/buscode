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


namespace Ui {
class SomeipServerClientSettingWindow;
}

class SomeipServerClientSettingWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit SomeipServerClientSettingWindow(int &configStatus,QWidget *parent = nullptr);
    ~SomeipServerClientSettingWindow();

public:
    void addCallProcess(const QString& name, Direction_ENUM direction, const QString &status, const RawByteArray &rawData);
    // 项目保存使用
    void getInstanceList(QList<QMap<QString, QVariant>> &result);
    void loadConfigInstance(const QList<QMap<QString, QVariant>> &mp);
    // role0:client 1:service
    void addInstance(const QString &instanceName,int role);

signals:
    void updateVectorSize(const QString &fileName, const QString &fieldName);

public slots:
    void onUpdateVectorData();
    void onUpdateVectorDataMethod();
    void onSigRecvFieldValue(ServiceId serviceId,MethodId method,const QString& fieldName,const QByteArray& bytes);
    void onSigRecvMethodValue(ServiceId serviceId, MethodId method, const QByteArray &bytes, char returnCode);
    void onUpdateMethodOutValueItem(ServiceId serviceId, MethodId method, RawDataType inData, RawDataType outData);
    void SubscripteStateCallback(const SubscriptState* offersState,int offersStateNumber,const SubscriptState* requiresState,int requiresNumber);

private slots:
    void on_serviceView_clicked(const QModelIndex &index);
    void on_pb_Apply_clicked();
    void on_pb_Get_clicked();
    void on_pb_Set_clicked();
    void onAddInstance();
    void onClearAllInstance();
    void onSettings();
    void on_serviceView_customContextMenuRequested(const QPoint &pos);
    void on_pushButton_2_clicked();
    void on_methodCall_clicked();

private:
    Ui::SomeipServerClientSettingWindow *ui;
    QList<QPair<QString, QString>> m_InstanceList;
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
    int getNodeLevel(const QModelIndex& index);
    void showFiledInfo(const QString &fieldName);
    void showMethodInfo(const QString &methodName);
    void clearModelData(QStandardItemModel* model);
    bool addInstanceItem(const QPair<QString, QString> instanceList);
    bool configInstance(QStandardItem *itemParent);
    void removeInstance(const QString &fileNm, const QString &instanceNm);
    void getTraceData(const RawByteArray &rawData, QString &showInfo);
    void setFileInfoValue(ServiceField &serviceField, std::shared_ptr<Cpp> cpp, RawDataType &rawData);
    bool buildItemsByRawData(RawDataType &rawData, std::shared_ptr<FieldInfo> fieldInfo);
    InstanceRole convertTypeStrToEnum(const QString &typeName);
    QStandardItem *getInstanceItemByServiceId(ServiceId serviceid);
    QStandardItem* getFieldItemByFieldName(QStandardItem* instanceItem,const QString &fieldName);
    SomeipTraceModel *p_TraceModel;
    QStandardItemModel *p_ServiceModel;
    QStandardItemModel *p_PropertiesModel;
    FieldModel *p_FieldModel = nullptr;
    MethodModel *p_MethodModel = nullptr;
    FieldDelegate* p_fieldDelegate=nullptr;
    MethodDelegate* p_methodDelegate=nullptr;
    QMenu *p_instanceMenu = nullptr;
    QMenu *p_fieldMenu = nullptr;
    QMenu *p_methodMenu = nullptr;
    SomeIpManager* someIpManger;
    PythonHandlerControl* m_pythonHandler;
    QSet<QString> m_pythonLoadStsSet;
};

#endif // SOMEIPSERVERCLIENTSETTINGWINDOW_H
