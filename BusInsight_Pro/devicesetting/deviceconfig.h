#ifndef DEVICECONFIG_H
#define DEVICECONFIG_H

#include "wizbus_message.h"
#include"wizbus_error.h"
#include <QDialog>
#include<QTableWidget>
#include <QWheelEvent>
#include <QSet>
#include <QRegExp>
class QTableWidgetItem;
class QTreeWidgetItem;

namespace Ui {
class DeviceConfig;
}

class ComboBoxEventFilter : public QObject
{
    Q_OBJECT

public:
    ComboBoxEventFilter(QObject *parent = nullptr) : QObject(parent) {}

protected:
    bool eventFilter(QObject *obj, QEvent *event) override
    {
        if (event->type() == QEvent::Wheel) {
            // 只对鼠标滚轮事件做处理
//            QWheelEvent *wheelEvent = static_cast<QWheelEvent *>(event);
            // 禁用滚轮事件
            return true;
        }
        // 对其他事件传递给基类处理
        return QObject::eventFilter(obj, event);
    }
};

//界面中“硬件设置”对应的窗口
//主要功能：设置可以保存至下位机中的一些参数
class DeviceConfig : public QDialog
{
	Q_OBJECT
public:
    explicit DeviceConfig(QWidget *parent = nullptr);
	~DeviceConfig();

signals:

		
public slots:
    // 槽函数
    void SlotQMessageBox(QString _title, QString _text);
    void on_cansamplepoint(int index);
    void on_canfdsamplepoint(int index);

private slots:
    void on_treeWidget_itemClicked(/*const QModelIndex &index,*/QTreeWidgetItem *item, int column);
    void on_btnCancel_clicked();
    void on_btnApply_clicked();
    void on_btnSave_clicked();
    void on_btnRefresh_clicked();
    void on_btnRestore_clicked();
    void on_btnReboot_clicked();
    void on_btnLoadConfig_clicked();
    void on_btnSaveConfig_clicked();		
    void on_cbFR1Controller_currentIndexChanged(int index);

    int getSampleList(const QString &rChnName,wb_uint64_t rate,bool isDataField);

    /// @date: 2024.08.23 change by jyq
    /// @brief:双击周期性消息的数据列表弹出数据编辑窗口
    void handleCellDoubleClicked(int row, int column);

private:
    Ui::DeviceConfig *ui;

    bool isUpload =false;
    bool isDownload =false;

    std::vector<wizbus::SamplePoint_T> aSamplePoint;
    std::vector<wizbus::SamplePoint_T> dSamplePoint;
    QSet<QString> interfaceConflictSet;
    QSet<QString> interfaceConflictSetIpv6;

protected:
    void showEvent(QShowEvent *) override;

private:
    //WB_HANDLE m_handle;
    void initChannelModule();
    void setRowItemCount(QTreeWidgetItem *item,int count,const QString &prefix);

    void queryParentItemData(int pageIdx);
    void queryChildItemData(int pageIdx,int chnIdx);

    //DeviceInfo页面
    void queryDeviceInfo();
    void queryIpSetting();
    void configureIpSetting();
    void initIpPage();

    //CyclicMessage页面
    void queryLinCyclicMesssage(int index);
    void queryCanCyclicMesssage(int index);
    void configureCyclicMessage();

    /// @date: 2024.08.23 change by jyq
    /// @brief:can e2e 的值计算及相应的crc16计算算法
    void e2eVerification(QByteArray &res, QByteArray data,quint32 id);    //canE2E计算算法
    quint16 calculateCRC16(const QByteArray &data,quint16 poly,quint16 init,quint16 xorout);

    void initCycMsgPage();
    void initCanFilterPage();
    void initLinFilterPage();
    void resetCycMsgPage();
    //can filter
    void queryCanFilter(int index);
    void clearIdListTable(QTableWidget* idListTable);
    void configureCanFilter();
    //lin filter
    void queryLinFilter(int index);
    void configureLinFilter();
    //void setCycChnNameCb();
    QPair<QRegExp,QString> getCycMsgIdReAndTip(const QString &typeStr);
    QPair<QRegExp,QString> getCycMsgDataReAndTip(const QString &typeStr,bool useChecksum);

    //CanSettings页面
    void queryCanSettings(int chnIdx);
    void configureCanSettings();
    void initCanPage();

    //LinSettings页面
    void queryLinSettings(int chnIdx);
    void configureLinSettings();
    void initLinPage();

    //FxrSettings页面
    void queryFxrSettings(int chnIdx);
    void configureFxrSettings();
    void initFxrPage();
    QVector<QString> queryFxrCfHelper(const QString &rChnName,bool isMaster);
    void queryFxrDbHelper(const QString &vChnName);
    QString getFxrControllerText(const QString &vChnName,bool isMaster);
    void setFxrControllerText(const QString &rChnName,bool isMaster);
    void enableTheseWidget(bool enable);
    void enableTheseCanFdWidget(bool enable);

    //EthSettings页面
    void queryEthSettings(int chnIdx);
    void configureEthSettings();

    //避免ip冲突
    bool hasInterfaceConflict(QString &conflictInterface);
    //去除ip地址的前导0
    QString removeLeadingZeros(const QString& ipAddress);
    QString fixedAddressString(QLineEdit* l1, QLineEdit* l2, QLineEdit* l3, QLineEdit* l4);
    int getDutAddressMask(const QString &vChnName, QStringList& ipList, QStringList& maskList);
    int getInterfaceIPv4Address(const QString &vChnName, QStringList& ipList);
    int getSpecifyIpV4Address(const QString &vChnName, QStringList& ipList);
    int getSpecifyIPv6Address(const QString &vChnName, QStringList& ipList);
    int getInterfaceIpv4(const QString &vChnName, QStringList& ipList);
    int getEthChnLanIpv6(const QString &vChnName, QStringList& ipList);
    int getEcuVlanId(const QString &vChnName, QList<unsigned short> &vlanIdList);
    int getTargetEcuIpv6(const QString &vChnName, QStringList& ipList, QList<wb_int8_t>& v6MaskList);
    QString compressIpv6(const QString &ipV6Str);
    quint32 ipStrConvertToInt(const QString &ipStr);
    bool processCharacter(QString &macStr);
    bool processMacAddress(QString &macStr);
    bool isIpv4AddressVaild(const QString &ipStr);
    void switchInterfaceSettingStateChange(int num);
    void gateWaySettingPageStateChange(int num);
    int getInterfaceSettingValidNums();
    int getGateWayPageValidNums();
    bool swHasIpConflicts(int num, QString &warnInfo);
    bool gwHasipConflicts(int num, QString &warnInfo);

private slots:
    void onCanNumChange(int num);
    void onLinNumChange(int num);
    void onFxrNumChange(int num);
    void onEthNumChange(int num);
    void onDeviceNumChange(const QString deviceNames);
    void onDevCbIdxChange();
    //void on_availableDevice_currentIndexChanged(int index);
    void onPortNameChanged(const QString &text);
    void on_tblPeriodicMsg_itemChanged(QTableWidgetItem *item);
    void on_tblLIN1SST_itemChanged(QTableWidgetItem *item);
    void on_btnPmTblEnAll_clicked();
    void on_btnPmTblDisAll_clicked();
    void on_btnPmTblClear_clicked();
    void on_pbLIN1SSTDeleteAll_clicked();
    void on_comboBox_2_currentIndexChanged(int index);
    void on_btnCan1BtList_clicked();
    void on_btnCan1FDBtList_clicked();
    void on_pushButton_newCanID_clicked();
    void on_pushButton_clearCanIdList_clicked();
    void on_comboBox_canType_currentIndexChanged(int index);
    void on_comboBox_linType_currentIndexChanged(int index);
    void on_pushButton_newLinID_clicked();
    void on_pushButton_clearLinIdList_clicked();
    void on_checkBox_enableCanFD_toggled(bool checked);
    void on_rbCan1StdRateCtv_toggled(bool checked);
    void on_rbCan1FDRateCtv_toggled(bool checked);
    void on_canFreq1_activated(int index);
    void on_fdDataFreq1_activated(int index);
    void clearSamplePointText(bool isCanfd);

    void showGateWaySettingItem();
    void hideGateWaySettingItem();

    void on_checkBox_isEnableFlexRayChannel2_clicked(bool checked);



    void on_le_PhyAddress_editingFinished();

    void on_le_PhyAddress_3_editingFinished();

    void on_le_PhyAddress_4_editingFinished();

    void on_le_PhyAddress_5_editingFinished();

    void on_le_PhyAddress_6_editingFinished();

    void on_le_PhyAddress_7_editingFinished();

    void on_pb_AddArp_clicked();

    void on_pb_DeleteArp_clicked();

    void on_tableWidget_itemChanged(QTableWidgetItem *item);

signals:
    void deviceNumChanged(const QString  names);
private:
    ComboBoxEventFilter *filter = nullptr;
    // 0：网关模式  1：交换机模式  2：路由模式
    int m_WorkMode = 0;
    QString m_rChnName;
    QStringList tipInfo = {"GateWay", "Switch", "Router"};
    QString lastMac1 = "00";
    QString lastMac2 = "00";
    QString lastMac3 = "00";
    QString lastMac4 = "00";
    QString lastMac5 = "00";
    QString lastMac6 = "00";
};


#endif // DEVICECONFIG_H
