#ifndef DEVICECONFIG_H
#define DEVICECONFIG_H

#include "iconfig.h"
#include "xcommdefine.h"
#include "canbittiming.h"
//#include "app_fr.h"
//#include "wizbus_basic.h"
//#include "channel.h"

#include <QDialog>
#include <QAction>
#include <QThread>
#include <QTimer>
#include <QPushButton>
#include <QButtonGroup>
#include "wizbus_types.h"
#include <QObject>
#include "wizbus_message.h"


/// @date: 2023.08.30 change by name
/// @brief:

namespace Ui {
class DeviceConfig;
}

class QRadioButton;
class QComboBox;
class QCheckBox;
class QLineEdit;
class QGroupBox;
class IProject;
class QTableWidget;
class QTableWidgetItem;
class QButtonGroup;
class QTreeWidgetItem;
class QListWidgetItem;

#define CAN_NODE_NUM       	BUS_CAN_NUMBER
#define LIN_NODE_NUM       	BUS_LIN_NUMBER
#define CONF_PROTO_NUM      16
#define LIN_SST_NUM         10
#define PERIOD_MSG_LEN      16
#define PERIOD_MSG_NUM      16
#define ISOTP_CHN_NUM       2
#define FILTER_MSG_NUM      8

enum DHCP_STATE{
    CLOSE = 0,
    OPEN,
    INVALID
};

enum FILTER_MODE{
      DISABLED,
      BLACKLIST,
      WHITELIST
};


typedef struct CAN_CONF_ST_t
{
public:

	quint16 freq;
    quint8 stdRateIndex;
    quint8 canType;
    quint8 trcvMode;
    quint8 trfcMode;
    quint8 swcanMode;
    quint8 fdEnable;
    quint8 fdBrsEnable;
    quint8 fdArbiRate;
    quint8 fdDataRate;
	quint16 opt;
    quint8 isStdRateSetByManual;    // customize std rate by bit timing parameters
    quint8 isFDRateSetByManual;     // customize fd data rate by bit timing parameters

} CAN_CONF_ST;

typedef struct ETHERNET_CONF_ST_t
{
    quint32 ip;
    quint32 subMask;
    quint32 gateWay;
    quint16 port;
    DHCP_STATE dhcp;
}ETH_CONF_ST;

typedef struct LIN_SST_ST_t
{
public:
	quint8 enable;
	quint8 id;
	quint8 chksum;
	QByteArray data;

	enum {
		COL_ENABLE 	= 0,
		COL_ID      = 1,
//		COL_PID     = 2,
        COL_CKSUM	= 2,
        COL_DATA	= 3,
        COL_COUNT   = 4//(COL_DATA+1)
	};
} LIN_SST_ST;

typedef struct LIN_CONF_ST_t
{
public:
	quint8 ver;
	quint32 baudrate;
	quint8 autochksum;
	LIN_SST_ST sst[LIN_SST_NUM];
} LIN_CONF_ST;

typedef struct{
	quint8  opt;
	quint8  stmin_ms;
	quint8  id_type;
	quint32 id;
	quint8  ext_id;
	quint8  configed;
	quint8  fc_stmin;
} ISO15765_2_TX_ST;

typedef struct{
	quint8   opt;
	quint8   id_type;
	quint32  id;
	quint8   ext_id;
	quint32  mask;
	quint8   ext_mask;
	quint8   configed;
} ISO15765_2_RX_ST;

typedef struct{
	quint8  opt;
	quint8  block_size;
	quint8  stmin;
	quint8  id_type;
	quint32 id;
	quint8  ext_id;
	quint8  configed;
} ISO15765_2_FC_ST;

typedef struct{
	ISO15765_2_TX_ST tx;
	ISO15765_2_RX_ST rx;
	ISO15765_2_FC_ST fc;
} ISO_CONF_ST; //ISO15765_2_CONF_ST;

typedef struct FILTER_CONF_ST_t
{
    bool enable;
    quint8 bus;
    QByteArray data;
    enum {
        COL_ENABLE 	= 0,       
        COL_BUS	= 1,
        COL_ID = 2,
        COL_MASK = 3,
        //COL_DATA = 3,
        COL_COUNT
    };
}FILTER_CONF_ST;

typedef struct PERIOD_CONF_ST_t
{
	quint8 	enable;
	quint16 period;
	quint16 delay;
    quint8 	bus;	// CAN/LIN bus index
    bool    isFD;
	QByteArray data;

public:
	enum {
		COL_ENABLE 	= 0,
        COL_DELAY	= 1,
		COL_PERIOD 	= 2,
//        COL_BUS	= 3,
        COL_FORMAT  = 3,
        COL_BRS = 4,
        COL_ID      = 5,
        COL_DATA	= 6,
        COL_COUNT
	};
} PERIOD_CONF_ST;

typedef struct ISOTP_CONF_ST_t
{
    //bool Actived;
//Tx:
    bool TxPadWith00;
    bool TxIncludeExtendedID;
    bool TxOverridSTmin;
    quint8 TxStminValue;  //YY
    quint32 TxRevFlowCtrlCanId;
    quint8 TxRevFlowCtrlExtendedID;
    bool TxDisISOTPFrameOnly;

//Rx:
    quint32 RxRevID;
    quint8 RxRevExtendedID;
    bool RxRevExtendedIDIncluded;
    quint32 RxRevIDMask;
    quint8 RxRevExtendedIDMask;
    bool RxRevExtendedIDMaskIncluded;
    bool RxRevSendFlwCtrlFrmFF;
    bool RxRevDisOnlyISOTPFrame;
//flow control
    quint32 RxFlwCtrlCanId;
    quint8 RxFlwCtrlExtendedId;
    bool RxFlwCtrlExtendedIdIncluded;
    bool RxFlwCtrlPadWith00;
    bool RxFlwCtrlFlowStatus;
    quint8 RxFlwCtrlBlockSize;
    quint8 RxFlwCtrlSTmin;

} ISOTP_CONF_ST;

typedef struct FR_CONF_ST_t
{
    /** element SPEED */
    quint64 speed = 10000000;


public:
    enum {
        COL_NAME        = 0,
        COL_CUSTOM,
        COL_DATABASE,
        COL_UNIT,
        COL_DESCRIPTION,
        COL_COUNT
    };

} FR_CONF_ST;



class DeviceConfig : public QDialog
{
	Q_OBJECT
public:
    enum FlexRayClusterParamIndex {
        eFrCp_gColdstartAttempts                = 0x00,
        eFrCp_gdActionPointOffset               = 0x01,
        eFrCp_gdCASRxLowMax                     = 0x02,
        eFrCp_gdDynamicSlotIdlePhase            = 0x03,
        eFrCp_gdMinislot                        = 0x04,
        eFrCp_gdMinislotActionPointOffset       = 0x05,
        eFrCp_gdStaticSlot                      = 0x06,
        eFrCp_gdSymbolWindow                    = 0x07,
        eFrCp_gdTSSTransmitter                  = 0x08,
        eFrCp_gdWakeupSymbolRxIdle              = 0x09,
        eFrCp_gdWakeupSymbolRxLow               = 0x10,
        eFrCp_gdWakeupSymbolRxWindow            = 0x11,
        eFrCp_gdWakeupSymbolTxIdle              = 0x12,
        eFrCp_gdWakeupSymbolTxLow               = 0x13,
        eFrCp_gListenNoise                      = 0x14,
        eFrCp_gMacroPerCycle                    = 0x15,
        eFrCp_gMaxWithoutClockCorrectionFatal   = 0x16,
        eFrCp_gMaxWithoutClockCorrectionPassive = 0x17,
        eFrCp_gNumberOfMinislots                = 0x18,
        eFrCp_gNumberOfStaticSlots              = 0x19,
        eFrCp_gOffsetCorrectionStart            = 0x20,
        eFrCp_gPayloadLengthStatic              = 0x21,
        eFrCp_gSyncNodeMax                      = 0x22,
        eFrCp_gNetworkManagementVectorLength    = 0x23,
    };

    enum FlexRayNodeParamIndex {
        eFrNp_pAllowHaltDueToClock              = 0x00,
        eFrNp_pAllowPassiveToActive             = 0x01,
        eFrNp_pdAcceptedStartupRange            = 0x02,
        eFrNp_pClusterDriftDamping              = 0x03,
        eFrNp_pDecodingCorrection               = 0x04,
        eFrNp_pDelayCompensation_A              = 0x05,
        eFrNp_pDelayCompensation_B              = 0x06,
        eFrNp_pdListenTimeout                   = 0x07,
        eFrNp_pdMaxDrift                        = 0x08,
        eFrNp_pExternOffsetCorrection           = 0x09,
        eFrNp_pExternRateCorrection             = 0x10,
        eFrNp_pKeySlotId                        = 0x11,
        eFrNp_pKeySlotUsedForStartup            = 0x12,
        eFrNp_pKeySlotUsedForSync               = 0x13,
        eFrNp_pLatestTx                         = 0x14,
        eFrNp_pMacroInitialOffset_A             = 0x15,
        eFrNp_pMacroInitialOffset_B             = 0x16,
        eFrNp_pMicroInitialOffset_A             = 0x17,
        eFrNp_pMicroInitialOffset_B             = 0x18,
        eFrNp_pMicroPerCycle                    = 0x19,
        eFrNp_pOffsetCorrectionOut              = 0x20,
        eFrNp_pRateCorrectionOut                = 0x21,
        eFrNp_pSingleSlotEnabled                = 0x22,
        eFrNp_pWakeupChannel                    = 0x23,
        eFrNp_pWakeupPattern                    = 0x24,
        eFrNp_pPayloadLengthDynMax              = 0x26,
    };

    enum CanConfReadOption {
        CanReadOptionNone           = 0,
        CanReadOptionFrequency      = 1 << 0,
        CanReadOptionType           = 1 << 1,
        CanReadOptionTrcvMode       = 1 << 2,
        CanReadOptionFdOpt          = 1 << 3,
        CanReadOptionAll            = CanReadOptionFrequency | CanReadOptionType | CanReadOptionTrcvMode,
        CanReadOptionAllFd          = CanReadOptionFrequency | CanReadOptionType | CanReadOptionTrcvMode | CanReadOptionFdOpt
    };
    Q_DECLARE_FLAGS(CanConfReadOptions, CanConfReadOption);

    enum LinConfReadOption {
        LinReadOptionNone           = 0,
        LinReadOptionVersion        = 1 << 0,
        LinReadOptionBaudrate       = 1 << 1,
        LinReadOptionAutoCksum      = 1 << 2,
        LinReadOptionSST            = 1 << 3,
        LinReadOptionAll            = LinReadOptionVersion | LinReadOptionBaudrate | LinReadOptionAutoCksum | LinReadOptionSST
    };
    Q_DECLARE_FLAGS(LinConfReadOptions, LinConfReadOption);

    enum EthernetConfReadOption {
        EthernetReadOptionNone           = 0,
        EthernetReadOptionIp        = 1 << 0,
        EthernetReadOptionSubMask      = 1 << 1,
        EthernetReadOptionGateWay      = 1 << 2,
        EthernetReadOptionPort            = 1 << 3,
        EthernetReadOptionAll            = EthernetReadOptionIp | EthernetReadOptionSubMask | EthernetReadOptionGateWay | EthernetReadOptionPort
    };
    Q_DECLARE_FLAGS(EthernetConfReadOptions, EthernetConfReadOption);
	static const char *Interfaces;
	static const char *dbc;
	static const char *ldf;
	static const char *notConfigured;

    explicit DeviceConfig(QWidget *parent = nullptr);
	~DeviceConfig();
	int getHwInterfacesSize() {return hwInterfacesList.size();}
	QString hwInterface(int i) {return hwInterfacesList[i];}
	static const QStringList pageLabel;
	void setHighlight(int m);
    void initPage();
    QString filename1;

    short m_index=0;
signals:
    void sendCurname(const QString&);
		
public slots:
    void onManual_canBitTimingSelected(int subBusId);

    // 槽函数
    void SlotQMessageBox(QString _title, QString _text);
    void onUpdateChnList(int nums);

    void onUpdatecanChnList(int nums);
    void on_cansamplepoint(int index);
    void on_canfdsamplepoint(int index);

private slots:
    void on_treeWidget_itemClicked(/*const QModelIndex &index,*/QTreeWidgetItem *item, int column);

    void on_btnCancel_clicked();
    void on_btnApply_clicked();
    void on_btnSave_clicked();
    void on_btnPmTblClear_clicked();
    void on_btnPmTblEnAll_clicked();
    void on_btnPmTblDisAll_clicked();
    void on_btnRefresh_clicked();
    void on_pbLIN1SSTAdd_clicked();
    void on_pbLIN1SSTDelete_clicked();
    void on_tblLIN1SST_itemChanged(QTableWidgetItem *item);
    void on_btnRestore_clicked();
    void on_btnReboot_clicked();

    void on_btnLoadConfig_clicked();
    void on_btnSaveConfig_clicked();	
    void applayFinish();

    void on_leCan1BtPrs_editingFinished();


	
    void on_cbFR1Controller_currentIndexChanged(int index);


    void on_tblPeriodicMsg_itemChanged(QTableWidgetItem *item);
    void onComboBoxIndexChanged(int index);
    void oncurchannelTextChanged(QString curchn);

    void on_fdBrsEnable1_stateChanged(int state);


    void on_rbCan1StdRateCtv_toggled(bool checked);

    void on_rbCan1FDRateCtv_toggled(bool checked);

    int getSampleList(wb_uint64_t rate,bool isDataField);

    void on_btnCan1BtList_clicked();

    void on_btnCan1FDBtList_clicked();

private:
	static const char *titleName;
	static const char *dbcTitle;
	static const char *dbcHint;
	static const char *ldfTitle;
	static const char *ldfHint;
	static const char *type;
	static const char *mode;
	static const char *freq;
	static const char *freqraw;
	static const char *version;

    unsigned char *devname;
    QString curchn;
    int curindex;


    QString myarray;
    int singlePackNumber;
    int singlePackNumber1;
    QByteArray mRawresult;
    QString mRawTitle1;
    int responseResult;
    int totalpackNumber;
    int downloadResponse;
    bool isUpload =false;
    bool isDownload =false;
    QString mRawTitle;
    QByteArray mRawEnd;
    QString mRawTitleEnd;


    IProject *pro = nullptr;
	Ui::DeviceConfig *ui;
    QButtonGroup *m_gpCan1StdRateMode;
    QButtonGroup *m_gpCan1FDRateMode;
	QMap <QString, int>stackWidgetHelp;
	QStringList hwInterfacesList;
//	IniNode &blockInterfaces;
	QString currentHW;
    bool isQueryResponseTimeout;
    bool m_isReportConfigDone[2];
    bool m_isFeedBackCanEnable[2];
    bool m_isFeedBackLinEnable[2];
    bool m_isFeedBackEthernetEnable;
    CanConfReadOptions canConfReadOptions[2];
    LinConfReadOptions linConfReadOptions;
    EthernetConfReadOptions ethConfReadOptions;
	QTimer timer;
	int need_save = 0;
    FlexCANBitTiming m_cbt;
    bitTimingParameter_t m_stdBtpTmp[2];
    bitTimingParameter_t m_fdBtpTmp[2];
    QString m_frCtrollerName;
    int m_frControllerIndex = 0;

    void configureISOTPProtocols();
    quint32 getLineEditValue(bool &ok, QLineEdit *le, quint32 min, quint32 max);
    void flowControlMessageConfiguration(int chn);
    void configureTransmitData(int chn);
    void configureReceiveData(int chn);

	void newInterface(QString name, QString);
	void initHwDevAvailList(int);

	void createHelper();
	bool interfaceIsAvail(QString);

	void fillInterfacesTree();

		
	void feedbackInterfaceTree();
    void feedbackCAN();
    void feedbackLIN();
	void feedbackConfig();
    void feedbackIpSettings();
    quint32 constructUint32FromUint8(quint8 seg3, quint8 seg2, quint8 seg1, quint8 seg0);
	void canModeCmdSet(int subBusId, QRadioButton *hsCan, QRadioButton *swCan, QRadioButton *ftCan,
						QRadioButton *normal, QRadioButton *standby, QRadioButton *sleep,
						QRadioButton *hs, QRadioButton *hv);
	void canFreqCmdSet(int subBusId, QComboBox *canfreq, QLineEdit *canfreqRaw);
    void canFreqCmdSet(int subBusId, QLineEdit *canfreqRaw);
    void canFreqCmdSet(int busIndex, quint16 freqRawData);
    void canFdOptionsCmdSet(int bus, quint8 enable, quint8 brs, quint8 arbiRate, quint8 dataRate);


    void initPMSGTable();
	void addRow(QTableWidget *tableWidget, int colCount);
    void addRow1(QTableWidget *tableWidget, int colCount);

	void fillPeriodicMessageTable();
	void feedbackPeriodicMessageTable();
	int parseSysConf(QByteArray &ba);
    void queryDeviceConfig();
    void resetPMSGTblRow(int row);
    void resetPeriodicMessageTable();

    void initSSTTable();
    void resetSSTTableRow( int row);
    void resetSSTTable();
    void handle_pbSSTAdd_clicked(int busIndex);
    void handle_pbSSTDelete_clicked(int busIndex);
    void handle_tblLIN1SST_itemChanged(QTableWidgetItem *item);
    void presentDataInitialize();

    void feedbackFr(int subBusId);
    void initFR1ProtocolTable();
    void resetFR1ProtocolTable();
    void fillFR1ProtocolTable();
    void appendFR1ProtocolTblRowItems(int row, const QString &name, const QString &unit, const QString description, const QString &customValue, const QString &dbValue);
    void feedBackFR1ProtocolTable();

    void uploadCAN(int, QString str,  QCheckBox *, QRadioButton*ht, QRadioButton*ft, QRadioButton*st, QRadioButton*mnm, QRadioButton*msy, QRadioButton*mhs, QRadioButton*msl, QRadioButton*mhv, QComboBox *cf);
    int uploadLIN1(QString str);
    void uploadLINTable(QString str, int busIndex);
	void uploadPeriMsg(QString str, int i);
    QString downloadcan(int, QCheckBox *, QRadioButton*ht, QRadioButton*ft, QRadioButton*st, QRadioButton*mnm, QRadioButton*msy, QRadioButton*mhs, QRadioButton*msl, QRadioButton*mhv, QComboBox *cf);
    QString downloadLIN1();
	QString downloadperimsg();
	

    void receivecmd(const QString& );

    void isotp_warning(QString arg);

    void action_canFDFreq_currentTextChanged(int index, int subBusId);
    void action_gpCanStdRateMode_toggled(int id, int subBusId);
    void action_gpCanFDRateMode_toggled(int id, int subBusId);
    void action_btnCanConfirm_clicked(bool isFD, int subBusId);

    void initUIWidgets();
    int enabledISOTPChannel();
    void fillBlankPosWithNoneZeroValue(quint8 *array, size_t size);

    void clearISOTPTransmit();
    void clearISOTPReceive();

    void createTableCheckBox(int row, int column, QTableWidget *table, bool ckeckStatus);
    void setTableCheckBoxStatus(int row, int column, QTableWidget *table, bool ckeckStatus);
    bool getTableCheckBoxStatus(int row, int column, QTableWidget *table);
    void setTableStyle(QTableWidget *table);
    QThread* downloadThread=nullptr;
    std::condition_variable cv;
    QThread* uploadThread=nullptr;
    std::condition_variable cv1;
    std::condition_variable cv2;
	void sendHexStrCmd(const QString &hexStr);
    bool m_isQueryResponseTimeout;

    void on_availableDeviceChanged();
    char chnName[1024] ={'\0'};
    char softversion[1024] ={'\0'};
    QStringList m_devname;

    void delAllChildeItem(QTreeWidgetItem *item);
    void addChannel(int nums);
    void addcanChannel(int nums);
    void delcanChildeItem(QTreeWidgetItem *item);

    QMap<int, QComboBox*> map;
    QMap<QString,int> totalChannel;

    std::vector<wizbus::SamplePoint_T> aSamplePoint;
    std::vector<wizbus::SamplePoint_T> dSamplePoint;

    /// @date: 2024.02.22 change by whm
    /// @brief:上面的代码太乱了，新的更改从下方开始有序
private:
    void initChannelModule();
    void setRowItemCount(QTreeWidgetItem *item,int count,const QString &prefix);

    void queryParentItemData(int pageIdx);
    void queryChildItemData(int pageIdx,int chnIdx);
    void queryDeviceInfo();
    void queryIpSetting();
    void queryCyclicMesssage();
    void queryCanSettings(int chnIdx);
    void queryLinSettings(int chnIdx);
    void queryFxrSettings(int chnIdx);

    void configureIpSetting();
    void configureCyclicMessage();
    void configureCanSettings();
    void configureLinSettings();
    void configureFxrSettings();

private slots:
    void onCanNumChange(int num);
    void onLinNumChange(int num);
    void onFxrNumChange(int num);
};

Q_DECLARE_OPERATORS_FOR_FLAGS(DeviceConfig::CanConfReadOptions)

#endif // DEVICECONFIG_H
