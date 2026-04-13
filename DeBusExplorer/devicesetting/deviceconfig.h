#ifndef DEVICECONFIG_H
#define DEVICECONFIG_H

#include "Debus_Types.h"
#include <QDialog>
#include <QLineEdit>
#include <QApplication>
#include<QTableWidget>
#include <QWheelEvent>
#include <QSet>
#include <QRegExp>
#include <QDebug>
#include <QSpinBox>
#include <QCheckBox>
#include "globalconstants.h"
class QTableWidgetItem;
class QTreeWidgetItem;

namespace Ui {
class DeviceConfig;
}

using namespace DeBusDevice;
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

class IpLineEditFilter : public QObject
{
    Q_OBJECT

public:
    IpLineEditFilter(QObject *parent = nullptr) : QObject(parent) {}
    void appendLineEdit(QLineEdit *le)
    {
        m_lineEditList.append(le);
    }

protected:
    bool eventFilter(QObject *obj, QEvent *event) override
    {
        if (event->type() == QEvent::KeyPress)
        {
            QKeyEvent* keyEvent = static_cast<QKeyEvent*>(event);
            QLineEdit* currentEdit = qobject_cast<QLineEdit*>(obj);

            // 处理 Ctrl 键按下事件
            if (keyEvent->key() == Qt::Key_Control)
            {
                ctrlPressed = true;
                return false;
            }

            // 处理 Ctrl 组合键
            if (ctrlPressed)
            {
                if (keyEvent->key() == Qt::Key_A)
                {
                    return false;
                }
                if (keyEvent->key() == Qt::Key_C)
                {
                    return false;
                }
                if (keyEvent->key() == Qt::Key_V)
                {
                    return false;
                }
            }

            // 处理按下小数点键
            if (keyEvent->key() == Qt::Key_Period)
            {
                if (currentEdit)
                {
                    focusNextLineEdit(currentEdit);
                    return true;
                }
            }
            else
            {
                if (keyEvent->key() >= Qt::Key_0 && keyEvent->key() <= Qt::Key_9)
                {
                    if (currentEdit)
                    {
                        // 检查当前 QLineEdit 是否有选中的文本
                        if (!currentEdit->selectedText().isEmpty())
                        {
                            return false;
                        }

                        // 获取当前 QLineEdit 的文本长度
                        int length = currentEdit->text().size();
                        if (length >= 3)
                        {
                            // 调用函数将焦点切换到下一个 QLineEdit
                            QLineEdit *nextLineEdit = nextInFocusChain(currentEdit);
                            nextLineEdit->setFocus();
                            nextLineEdit->selectAll();
                            QKeyEvent newKeyEvent(QEvent::KeyPress, keyEvent->key(), keyEvent->modifiers(), keyEvent->text());
                            QApplication::sendEvent(nextLineEdit, &newKeyEvent);
                            return true;
                        }
                    }
                }
                else if(keyEvent->key() == Qt::Key_Backspace)
                    return false;
                else
                    return true;
            }
        }
        else if (event->type() == QEvent::KeyRelease)
        {
            QKeyEvent* keyEvent = static_cast<QKeyEvent*>(event);
            // 处理 Ctrl 键释放事件
            if (keyEvent->key() == Qt::Key_Control)
            {
                ctrlPressed = false;
            }
        }

        // 调用基类的事件过滤器处理其他事件
        return QObject::eventFilter(obj, event);
    }
private:
    void focusNextLineEdit(QLineEdit *le)
    {
        int index = m_lineEditList.indexOf(le);
        if(index == -1 || index >= m_lineEditList.size() - 1) return;
        m_lineEditList[index + 1]->setFocus();
        m_lineEditList[index + 1]->selectAll();
    }
    QList<QLineEdit*> m_lineEditList;
    bool ctrlPressed = false;
    QLineEdit *nextInFocusChain(QLineEdit *le)
    {
        int index = m_lineEditList.indexOf(le);
        if(index == -1 || index >= m_lineEditList.size() - 1) return nullptr;
        return m_lineEditList[index + 1];
    }
};

enum class TreeWidgetHardwareRow;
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
    void on_btnRefresh_clicked();
    void on_btnRestore_clicked();
    void on_btnReboot_clicked();
    void on_btnLoadConfig_clicked();
    void on_btnSaveConfig_clicked();		
    void on_cbFR1Controller_currentIndexChanged(int index);

    int getSampleList(const QString &rChnName,c_uint64_t rate,bool isDataField);

    /// @date: 2024.08.23 change by jyq
    /// @brief:双击周期性消息的数据列表弹出数据编辑窗口
    void handleCellDoubleClicked(int row, int column);

private:
    Ui::DeviceConfig *ui;

    bool isUpload =false;
    bool isDownload =false;

    std::vector<SamplePoint_T> aSamplePoint;
    std::vector<SamplePoint_T> dSamplePoint;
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
    void configureCyclicMessage(ChannelType type);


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

    //SOMEIP 设置页面
    void querySomeipSetting();
    void configSomeipSetting();
    void configA2BSettings();

    // A2BSettings页面
    void queryA2BSettings(int chnIdx);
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
    int getEcuVlanIdIpv6(const QString &vChnName, QList<unsigned short> &vlanIdList);
    int getTargetEcuIpv6(const QString &vChnName, QStringList& ipList, QList<c_int8_t>& v6MaskList);
    int setDutAddressMask(const QString &vChnName, int index, const QString &ip, const QString &mask);
    int setInterfaceIPv4Address(const QString &vChnName, int index, const QString &ip);
    int setSpecifyIpV4Address(const QString &vChnName, int index, const QString &ip);
    int setSpecifyIPv6Address(const QString &vChnName, int index, const QString &ip);
    int setEthChnLanIpv6(const QString &vChnName, int index, const QString &ip);
    int setEcuVlanId(const QString &vChnName, int index, c_uint16_t vlanId);
    int setEcuVlanIdIpv6(const QString &vChnName, int index, c_uint16_t vlanId);
    int setTargetEcuIpv6(const QString &vChnName, int index, const QString &ip, c_int8_t mask);
    QString compressIpv6(const QString &ipV6Str);
    quint32 ipStrConvertToInt(const QString &ipStr);
    bool processCharacter(QString &macStr);
    bool processMacAddress(QString &macStr);
    bool isIpv4AddressVaild(const QString &ipStr);
    void switchInterfaceSettingStateChange(int num);
    void switchInterfaceSettingStateChangeIpv6(int num);
    void gateWaySettingPageStateChange(int num);
    void gateWaySettingPageStateChangeIpv6(int num);
    int getGateWayPageValidNums();
    int getGateWayPageValidNumsIpv6();
    int getSwicthPageValidNums();
    int getSwicthPageValidNumsIpv6();
    bool swHasIpConflicts(int num, QString &warnInfo);
    bool gwHasipConflicts(int num, QString &warnInfo);
    void installLineEditFilter();
    int saveUserConfigByChannel(const QString &virtualName);
    void saveConfig();
private slots:
    void onCanNumChange(int num);
    void onLinNumChange(int num);
    void onFxrNumChange(int num);
    void onEthNumChange(int num);
    void onA2BNumChange(int num);
    void onDeviceNumChange(const QString deviceNames);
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
    void on_CanIdFilterCombox_currentIndexChanged(int index);
    void on_LinidFilterCobox_currentIndexChanged(int index);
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

    void on_rb_autoSearching_toggled(bool checked);

    void on_rb_menu_toggled(bool checked);

    void on_pushButtonSave_clicked();

    void on_checkBox_stateChanged(int arg1);

    void on_cb_router_vlan_1_stateChanged(int arg1);

    void on_sp_gatewayvlan_1_stateChanged(int arg1);

    void on_sp_gatewayvlan_2_stateChanged(int arg1);

    void on_sp_gatewayvlan_3_stateChanged(int arg1);

    void on_sp_gatewayvlan_4_stateChanged(int arg1);

    void on_sp_gatewayvlan_5_stateChanged(int arg1);

    void on_sp_gatewayvlan_6_stateChanged(int arg1);

    void on_sp_gatewayvlan_7_stateChanged(int arg1);

    void on_sp_gatewayvlan_8_stateChanged(int arg1);

    void on_sp_gateway_ipv6_vlan_1_stateChanged(int arg1);

    void on_sp_gateway_ipv6_vlan_2_stateChanged(int arg1);

    void on_sp_gateway_ipv6_vlan_3_stateChanged(int arg1);

    void on_sp_gateway_ipv6_vlan_4_stateChanged(int arg1);

    void on_sp_gateway_ipv6_vlan_5_stateChanged(int arg1);

    void on_sp_gateway_ipv6_vlan_6_stateChanged(int arg1);

    void on_sp_gateway_ipv6_vlan_7_stateChanged(int arg1);

    void on_sp_gateway_ipv6_vlan_8_stateChanged(int arg1);

    void on_cb_brageIpv4Vlan_1_stateChanged(int arg1);

    void on_cb_brageIpv4Vlan_2_stateChanged(int arg1);

    void on_cb_brageIpv4Vlan_3_stateChanged(int arg1);

    void on_cb_brageIpv4Vlan_4_stateChanged(int arg1);

    void on_cb_brageIpv4Vlan_5_stateChanged(int arg1);

    void on_cb_brageIpv4Vlan_6_stateChanged(int arg1);

    void on_cb_brageIpv4Vlan_7_stateChanged(int arg1);

    void on_cb_brageIpv4Vlan_8_stateChanged(int arg1);

    void on_cb_brageIpv6Vlan_1_stateChanged(int arg1);

    void on_cb_brageIpv6Vlan_2_stateChanged(int arg1);

    void on_cb_brageIpv6Vlan_3_stateChanged(int arg1);

    void on_cb_brageIpv6Vlan_4_stateChanged(int arg1);

    void on_cb_brageIpv6Vlan_5_stateChanged(int arg1);

    void on_cb_brageIpv6Vlan_6_stateChanged(int arg1);

    void on_cb_brageIpv6Vlan_7_stateChanged(int arg1);

    void on_cb_brageIpv6Vlan_8_stateChanged(int arg1);
    void setSpinBoxState(QCheckBox *checkbox,QSpinBox *spinbox,quint16 vlanId);

    void on_ckIsFR1DbUsed_stateChanged(int arg1);

    void on_groupBox_linMain_clicked(bool checked);

    void on_groupBox_canMain_clicked(bool checked);

    void on_tb_leftChannel_clicked();

    void on_tb_rightChannel_clicked();

    // mode: 0 Master 1 Slave
    void onA2BModeSwitch(int asMaster);

    void on_rb_masterMode_toggled(bool checked);

    void on_rb_slaveMode_toggled(bool checked);

    void on_pb_discovery_clicked();

    void on_pb_subNodeConfig_clicked();

    void on_ck_injectVolume_toggled(bool checked);

    void on_ck_outputVolume_toggled(bool checked);

    void on_sp_volume1_valueChanged(int arg1);

    void on_sp_volume2_valueChanged(int arg1);

    void on_hs_volume1_valueChanged(int value);

    void on_hs_volume2_valueChanged(int value);

    void on_pb_subNodeRefresh_clicked();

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
    QList<QLineEdit*> m_lineEditList;
    QTreeWidgetItem* getHardwareItem(TreeWidgetHardwareRow index);
    ChannelType currentCycleMsgChnType;
};


#endif // DEVICECONFIG_H
