#ifndef SOMEIPSERVERCLIENTSETTINGWINDOW_H
#define SOMEIPSERVERCLIENTSETTINGWINDOW_H

#include <QMainWindow>
#include <QList>
#include <QMap>
#include <QStandardItem>

#include "someiptracemodel.h"
#include "arxmlfile.h"


class SomeipTraceModel;
class FieldModel;
class MethodModel;
class EventGroupModel;
class FieldItem;
class FieldModel;

typedef std::vector<unsigned char> RawByteArray;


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
    void addCallProcess(const QString& name, ACTION_ENUM ae, const QString& Counterpart, const QString& data);

public slots:
    void onUpdateVectorData();

private slots:
    void on_serviceView_clicked(const QModelIndex &index);
    void on_pb_Apply_clicked();
    void on_pb_Get_clicked();
    void on_pb_Set_clicked();
    void on_pushButton_clicked();

    void on_cb_CounterPart_currentIndexChanged(int index);

private:
    Ui::SomeipServerClientSettingWindow *ui;
    QList<QString> m_InstanceList;
    QMap<QString, int> m_ServiceType;
    QStandardItem *p_CurrentClickItem;
    QMap<QString, int> m_ItemTypeMp;
    QList<QString> m_PsvList;
    QList<QString> m_RsvList;
    QStandardItem *p_TopInstanceItem = nullptr;

private:
    void initTableView();
    // 计算节点所在层级的函数
    int getNodeLevel(const QModelIndex& index);
    QStandardItemModel* getPropertiesViewModel();
    void showFiledInfo(const QString &fieldName);
    void showMethodInfo(const QString &methodName);
    void showEventGroupInfo(const QString &eventGroupName);
    void clearModelData(QStandardItemModel* model);
    void addInstanceItem(const QString &instanceName);
    void expandInstanceItem(QStandardItem *item);
    void configInstance(QStandardItem *itemParent, QStandardItem *curItem);
    void makeRawData(RawByteArray &rawData, const std::shared_ptr<Cpp>& cpp);
    void parseRawData(RawByteArray &rawData, std::shared_ptr<Cpp>& cpp);
    void parseTypeReferenceData(RawByteArray &rawData, std::shared_ptr<Cpp>& cpp);
    void parseStructureData(RawByteArray &rawData, std::shared_ptr<Cpp> &cpp);
    void parseVectorData(RawByteArray &rawData, std::shared_ptr<Cpp> &cpp);
    void parseArrayData(RawByteArray &rawData, std::shared_ptr<Cpp> &cpp);
    void fillRawDataTypeReference(RawByteArray &rawData, const std::shared_ptr<Cpp>& cpp);
    void fillRawDataVector(RawByteArray &rawData, const std::shared_ptr<Cpp>& cpp);
    void fillRawDataArray(RawByteArray &rawData, const std::shared_ptr<Cpp>& cpp);
    void fillRawDataStructure(RawByteArray &rawData, const std::shared_ptr<Cpp>& cpp);
    void traverseLeafNodes(const FieldItem *item, RawByteArray &rawData);
    void makeFieldRawData(FieldModel *model, RawByteArray &rawData);
    void getTraceData(RawByteArray &rawData, QString &showInfo);
    SomeipTraceModel *p_TraceModel;
    QStandardItemModel *p_ServiceModel;
    QStandardItemModel *p_PropertiesModel;
    FieldModel *p_FieldModel = nullptr;
    MethodModel *p_MethodModel = nullptr;
    EventGroupModel *p_EventGrpModel = nullptr;
};

#endif // SOMEIPSERVERCLIENTSETTINGWINDOW_H
