#ifndef SOMEIPSERVERCLIENTSETTINGWINDOW_H
#define SOMEIPSERVERCLIENTSETTINGWINDOW_H

#include <QMainWindow>
#include <QList>
#include <QMap>
#include <QStandardItem>
#include <QSet>

#include "someiptracemodel.h"
#include "arxmlfile.h"
#include "someipmanager.h"

struct ElementValue;


class SomeipTraceModel;
class FieldModel;
class MethodModel;
class EventGroupModel;
class FieldItem;
class FieldModel;
class PythonHandlerControl;

typedef std::vector<char> RawByteArray;


namespace Ui {
class SomeipServerClientSettingWindow;
}

class SomeipServerClientSettingWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit SomeipServerClientSettingWindow(QWidget *parent = nullptr);
    ~SomeipServerClientSettingWindow();

public:
    void initServiceView();
    void addCallProcess(const QString& name, Direction_ENUM direction, const QString &status, const QString& data);
    void getInstanceList(QList<QMap<QString, QVariant>> &result);
    void loadConfigInstance(const QList<QMap<QString, QVariant>> &mp);

signals:
    void updateVectorSize(const QString &fileName, const QString &fieldName);

public slots:
    void onUpdateVectorData();
    void onUpdateVectorDataMethod();
    void onSigRecvFieldValue(ServiceId serviceId,MethodId method,const QString& fieldName,const QByteArray& bytes);
    void onSigRecvMethodValue(ServiceId serviceId, MethodId method, const QByteArray &bytes, char returnCode);
    void onUpdateMethodOutValueItem(ServiceId serviceId, MethodId method, RawDataType inData, RawDataType outData);
private slots:
    void on_serviceView_clicked(const QModelIndex &index);
    void on_pb_Apply_clicked();
    void on_pb_Get_clicked();
    void on_pb_Set_clicked();
    void on_pushButton_clicked();
    void on_serviceView_customContextMenuRequested(const QPoint &pos);
    void on_pushButton_2_clicked();
    void on_methodCall_clicked();


private:
    Ui::SomeipServerClientSettingWindow *ui;
    QList<QPair<QString, QString>> m_InstanceList;
    QMap<QString, int> m_ServiceType;
    QStandardItem *p_CurrentClickItem = nullptr;
    QMap<QString, int> m_ItemTypeMp;
    QList<QString> m_PsvList;
    QList<QString> m_RsvList;
    QStandardItem *p_TopInstanceItem = nullptr;

private:
    void initTableView();
    int getNodeLevel(const QModelIndex& index);
    QStandardItemModel* getPropertiesViewModel();
    void showFiledInfo(const QString &fieldName);
    void showMethodInfo(const QString &methodName);
    void showEventGroupInfo(const QString &eventGroupName);
    void clearModelData(QStandardItemModel* model);
    void addInstanceItem(const QPair<QString, QString> instanceList);
    void expandInstanceItem(QStandardItem *item);
    void configInstance(QStandardItem *itemParent, QStandardItem *curItem);
    void removeInstance(const QString &fileNm, const QString &instanceNm);
    void getTraceData(RawByteArray &rawData, QString &showInfo);
    void makeRawDataByElementValue(RawByteArray &rawData, std::shared_ptr<Cpp> cppType, ElementValue value);
    void setFileInfoValue(ServiceField &serviceField, std::shared_ptr<Cpp> cpp, RawDataType &rawData);
    bool buildItemsByRawData(RawDataType &rawData, std::shared_ptr<FieldInfo> fieldInfo);
    InstanceRole convertTypeStrToEnum(const QString &typeName);
    QString vectorToHexString(const vector<char>& data);
    vector<char> hexStringToVector(const QString& hexString);
    SomeipTraceModel *p_TraceModel;
    QStandardItemModel *p_ServiceModel;
    QStandardItemModel *p_PropertiesModel;
    FieldModel *p_FieldModel = nullptr;
    MethodModel *p_MethodModel = nullptr;
    EventGroupModel *p_EventGrpModel = nullptr;
    QMenu *p_instanceMenu = nullptr;
    QMenu *p_fieldMenu = nullptr;
    QMenu *p_methodMenu = nullptr;
    SomeIpManager* someIpManger;
    PythonHandlerControl* m_pythonHandler;
    QSet<QString> m_pythonLoadStsSet;
};

#endif // SOMEIPSERVERCLIENTSETTINGWINDOW_H
