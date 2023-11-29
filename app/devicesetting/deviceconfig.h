#ifndef DEVICECONFIG_H
#define DEVICECONFIG_H

#include "iconfig.h"
#include "xcommdefine.h"
#include "canbittiming.h"
//#include "app_fr.h"
#include "wizbus_basic.h"
#include "channel.h"

#include <QDialog>
#include <QAction>
#include <QThread>
#include <QTimer>
#include <QPushButton>
#include <QButtonGroup>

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
//typedef bitTimingParameter_t BITTIMING_CONF_ST;
struct BITTIMING_CONF_ST //: public bitTimingParameter_t
{
    quint8 propseg;     /* Propagation segment in TQs */
    quint8 pseg1;       /* Phase buffer segment 1 in TQs */
    quint8 pseg2;       /* Phase buffer segment 2 in TQs */
    quint16 brp;        /* Bit-rate prescaler */
    quint8 sjw;         /* Synchronisation jump width in TQs */
    quint8 reserve1;    /* reserved byte for controller private use */
    quint8 reserve2;    /* reserved byte for controller private use */

    quint32 bitrate;
    quint32 sptInt;     // spt * 10
};

typedef struct CAN_CONF_ST_t
{
public:
    /*
    CAN_CONF_ST_t()
        :freq(0), canType(0), trcvMode(0), swcanMode(0), fdEnable(0)
        ,fdBrsEnable(0), fdArbiRate(0), fdDataRate(0), opt(0)
        ,propSeg(0), pseg1(0), pseg2(0), bpr(0), sjw(0), btOpt1(0), btOpt2(0) {}
    */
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
    BITTIMING_CONF_ST stdBt;
    BITTIMING_CONF_ST fdBt;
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

    // Cluster parameters, sub command is 0x00
//    fr_ClusterParameters cluster;

    // Node Controller and Connector parameters, sub command is 0x01
//    fr_NodeParameters node;
	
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

typedef struct SYS_CONF_ST_t
{
	quint32 magic1;
    quint8 	protocols[CONF_PROTO_NUM];
	CAN_CONF_ST canConf[CAN_NODE_NUM];
    LIN_CONF_ST linConf[LIN_NODE_NUM];
	ETH_CONF_ST ethConf;
    ISOTP_CONF_ST isotpConf[ISOTP_CHN_NUM];
    //ISO_CONF_ST isoConf[CAN_NODE_NUM];
	PERIOD_CONF_ST periodConf[PERIOD_MSG_NUM];
    FILTER_CONF_ST filterConf[FILTER_MSG_NUM];
    FILTER_MODE filterMode;
    FR_CONF_ST frConf;
	quint32 magic2;
} SYS_CONF_ST;

class DeviceConfig : public QDialog
{
	Q_OBJECT
public:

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

    explicit DeviceConfig(/*IProject *pro, */QWidget *parent = 0,int cannum = 0,int linnum = 0);
	~DeviceConfig();
	int getHwInterfacesSize() {return hwInterfacesList.size();}
	QString hwInterface(int i) {return hwInterfacesList[i];}
	static const QStringList pageLabel;
	void loadBlankProject();
	void setHighlight(int m);
	void initAndShow();
    QString filename1;

    SYS_CONF_ST &sysConfWrite();
    int cannums;
    int linnums;
    int m_canSpeedIndex = 0;
    int m_canFDSpeedIndex = 0;

    int m_index=0;
signals:
	//void sendMsgRaw(const QByteArray &);
    void emitQMessageBox(QString _title,QString _text);
    void sendMsgRaw(const QByteArray &);
    void senddata(QByteArray m_rdata);
    void showdatalen();
    void sendCurname(QString name);

    void bustypeChanged(int row);
		
public slots:
    void showDatalenError();
	void handleCmdResponse(const QByteArray &);
    void onManual_canBitTimingSelected(int subBusId);
    void handleCmdResponse1(const QByteArray &raw);
    void handleCmdResponse2(const QByteArray &raw);
    void handleCmdResponse3(const QByteArray &raw);
    void handleCmdResponse4(const QByteArray &raw);
    // 槽函数
    void SlotQMessageBox(QString _title, QString _text);
    void onUpdateChnList(int nums);
    //void onCAN1BitTimingSelected();
    void handleCmdResponse5(wb_uint8_t *datalen,wb_uint16_t dll);

	
    void onUpdatecanChnList(int nums);
private slots:
    void recshowdata(QByteArray m_rdata);
    void on_treeWidget_itemClicked(/*const QModelIndex &index,*/QTreeWidgetItem *item, int column);
//    void on_treeWidget_clicked();
	void on_radioTTypeHCAN2_clicked() {resetRadios(2, true, true, false, false, false);}
	void on_radioTTypeFTCAN2_clicked() {resetRadios(2, true, false, true, false, false);}
	void on_radioTTypeSCAN2_clicked() {resetRadios(2, true, false, true, true, true);}
	void on_radioTTypeHCAN1_clicked(){resetRadios(1, true, true, false, false, false);}
	void on_radioTTypeFTCAN1_clicked() {resetRadios(1, true, false, true, false, false);}
	void on_radioTTypeSCAN1_clicked() {resetRadios(1, true, false, true, true, true);}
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
    void on_cbCAN1Enable_toggled(bool checked);
    void on_cbCAN2Enable_toggled(bool checked);
    void on_cbLIN1Enable_toggled(bool checked);

    void on_btnLoadConfig_clicked();
//    void on_btnLoadConfig_clicked1();
    void on_btnSaveConfig_clicked();	
    void applayFinish();

//    void testpushButton();
    void sendcm(const QString& );
//    static void sendcm1(DeviceConfig* window);
//    static void receivecmd1(DeviceConfig* window1);

//    void on_cbLIN1Enable_clicked();

    void on_btnCan1BtList_clicked();


    void on_canFreq1_activated(int index);
    void on_fdDataFreq1_activated(int index);
    void onManual_gpCan1StdRateMode_toggled(int id, bool checked);
    void onManual_gpCan2StdRateMode_toggled(int id, bool checked);
    void onManual_gpCan1FDRateMode_toggled(int id, bool checked);
    void onManual_gpCan2FDRateMode_toggled(int id, bool checked);


    void on_canFreq2_activated(int index);

    void on_fdDataFreq2_activated(int index);

    void on_btnCan1FDBtList_clicked();

    void on_btnCan2BtList_clicked();

    void on_btnCan2FDBtList_clicked();

    void on_btnCan1Confirm_clicked();   //added by ly 2023.6.29

    void on_btnCan2Confirm_clicked();

    void on_btnCan1FDConfirm_clicked();

    void on_btnCan2FDConfirm_clicked();

    void on_leCan1BtPrs_editingFinished();

    void on_pb_filterEnAll_clicked();

//    void on_pushButton_clicked();

//    void on_pushButton_3_clicked();

//    void on_pushButton_4_clicked();

    void sendHexCmd(const QString &hexStr);

    void on_pb_filterDisAll_clicked();

    void on_pb_filterDeleteAll_clicked();

    void on_cb_Isotp1_toggled(bool checked);

    void on_cb_Isotp2_toggled(bool checked);

    void on_pbLIN2SSTAdd_clicked();
    void on_pbLIN2SSTDelete_clicked();
    void on_tblLIN2SST_itemChanged(QTableWidgetItem *item);
    void on_cbLIN2Enable_toggled(bool checked);
	
    void on_cbFR1Controller_currentIndexChanged(int index);


//    void on_msgsend_clicked();
    void on_msgsend_clicked();
    void on_msgclear_clicked();
    void comboBox_returnPressed();
    void on_msgloadfile_clicked();
    void on_listWidget_itemDoubleClicked(QListWidgetItem *item);
    void on_msgsendfile_clicked();


//    void downloadconfig();

//    void msgRec();

    void on_tblPeriodicMsg_itemChanged(QTableWidgetItem *item);
    void onComboBoxIndexChanged(int index);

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
//    QString myarr;
    int responseResult;
    int totalpackNumber;
    int downloadResponse;
//    int dec10;
//    QString mRequest;
//    QString myarr10;
    bool isUpload =false;
    bool isDownload =false;
    QString mRawTitle;
    QByteArray mRawEnd;
    QString mRawTitleEnd;
//    QString filename2;


    IProject *pro = nullptr;
	Ui::DeviceConfig *ui;
    QButtonGroup *m_gpCan1StdRateMode;
    QButtonGroup *m_gpCan2StdRateMode;
    QButtonGroup *m_gpCan1FDRateMode;
    QButtonGroup *m_gpCan2FDRateMode;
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
    QTimer *m_responseTimeoutTimer = NULL;
	int need_save = 0;
    FlexCANBitTiming m_cbt;
    bitTimingParameter_t m_stdBtpTmp[2];
    bitTimingParameter_t m_fdBtpTmp[2];
    QString m_frCtrollerName;
    int m_frControllerIndex = 0;

    SYS_CONF_ST m_sysConfRead;
    SYS_CONF_ST m_sysConfWrite;

    void configureISOTPProtocols();
    quint32 getLineEditValue(bool &ok, QLineEdit *le, quint32 min, quint32 max);
    void receiveMessageConfiguration(int chn);
    void flowControlMessageConfiguration(int chn);
    void configureTransmitData(int chn);
    void configureReceiveData(int chn);
    bool ScanISOTPConfiguration();
    bool ScanISOTPPage(int chn);
    void SendISOTPCmdsToDevice(int chn);
    void ISOTPcmdSet();
    void feedBackISOTP(int chn);
    void parseRawToISOTPsysReadconf(quint8 bus, QByteArray &data);
    void parseRawToISOTPsysReadconfTransmit(quint8 bus, QByteArray &data);
    void parseRawToISOTPsysReadconfReceive(quint8 bus, QByteArray &data);
    void parseRawToISOTPsysReadconfFlwCtrl(quint8 bus, QByteArray &data);

	void newInterface(QString name, QString);
	void initHwDevAvailList(int);
	void resetRadios(int, bool normal, bool standby, bool sleep, bool hs, bool hv);
	void createHelper();
	bool interfaceIsAvail(QString);
	void getHwAvailableInterface();

	void fillInterfacesTree();
	void fillInterfacesData();
	void fillInterfaceTableWidget();
	void fillCANPageData(int idx, IniNode &);
    void fillLINPageData(int busIndex, IniNode &);
    void fillISOTPPageData(int chn) ;
	void fillConfig();
    void fillEthernetSettings();
		
	void feedbackInterfaceTree();
    void feedbackCAN(int subBusId);
    void feedbackLIN(int subBusId, QGroupBox *linEnable, QComboBox *lversion, QLineEdit *speed, QCheckBox *cksum);
	void feedbackConfig();
    void feedbackIpSettings();
    void configureIpSettings(quint32 ip, quint32 submask, quint32 gateWay, quint16 port);
    quint32 constructUint32FromUint8(quint8 seg3, quint8 seg2, quint8 seg1, quint8 seg0);
	void canModeCmdSet(int subBusId, QRadioButton *hsCan, QRadioButton *swCan, QRadioButton *ftCan,
						QRadioButton *normal, QRadioButton *standby, QRadioButton *sleep,
						QRadioButton *hs, QRadioButton *hv);
	void canFreqCmdSet(int subBusId, QComboBox *canfreq, QLineEdit *canfreqRaw);
    void canFreqCmdSet(int subBusId, QLineEdit *canfreqRaw);
    void canFreqCmdSet(int busIndex, quint16 freqRawData);
    void canFdOptionsCmdSet(int bus, quint8 enable, quint8 brs, quint8 arbiRate, quint8 dataRate);

    void initFilterTable();
    void resetFilterTable();
    void resetFilterTblRow(int row);
    void updateFilterMessageTable(int row);
    void updateFilterMode(FILTER_MODE mode);
    void fillFilterMessageTable();
    void feedBackFilterMessageTable();

    void initPMSGTable();
	void addRow(QTableWidget *tableWidget, int colCount);
    void addRow1(QTableWidget *tableWidget, int colCount);
    void updatePeriodicMessageTable(int row);
    void updatePeriodicMessageTableDelay(int row);
	void fillPeriodicMessageTable();
	void feedbackPeriodicMessageTable();
	int parseSysConf(QByteArray &ba);
    void queryDeviceConfig();
    void deviceinfo();
    void resetPMSGTblRow(int row);
    void resetPeriodicMessageTable();

    void initSSTTable(int busIndex);
    void resetSSTTableRow(int busIndex, int row);
    void resetSSTTable(int busIndex);
    void updateSSTTable(int busIndex, int row);
    void fillSSTTable(int busIndex);
    void feedbackSSTTable(int busIndex);
    void querySSTReportConfig(int busIndex);
    LIN_SST_ST *sstGetFirstNullEntry(int busIndex);
    void handle_pbSSTAdd_clicked(int busIndex);
    void handle_pbSSTDelete_clicked(int busIndex);
    void handle_tblLIN1SST_itemChanged(QTableWidgetItem *item);
    void presentDataInitialize();
    bool isBusProtocolIdxEnable(quint8 protocolIdx);
    bool isBusProtocolEnable(quint8 *protocols, quint8 protocol);
    int addBusProtocol(quint8 *protocols, quint8 protocol);
    void removeBusProtocol(quint8 *protocols, quint8 protocol);
    void feedbackProtocols();

    void feedbackFr(int subBusId);
    void initFR1ProtocolTable();
    void resetFR1ProtocolTable();
    void fillFR1ProtocolTable();
    void appendFR1ProtocolTblRowItems(int row, const QString &name, const QString &unit, const QString description, const QString &customValue, const QString &dbValue);
//    void updateFr1ProtocolTableCluster(const fr_ClusterParameters &cluster);
//    void updateFr1ProtocolTableNode(const fr_NodeParameters &node);
    void feedBackFR1ProtocolTable();

    void uploadCAN(int, QString str,  QCheckBox *, QRadioButton*ht, QRadioButton*ft, QRadioButton*st, QRadioButton*mnm, QRadioButton*msy, QRadioButton*mhs, QRadioButton*msl, QRadioButton*mhv, QComboBox *cf);
    int uploadLIN1(QString str);
    int uploadLIN2(QString str);
    void uploadLINTable(QString str, int busIndex);
	void uploadPeriMsg(QString str, int i);
    QString downloadcan(int, QCheckBox *, QRadioButton*ht, QRadioButton*ft, QRadioButton*st, QRadioButton*mnm, QRadioButton*msy, QRadioButton*mhs, QRadioButton*msl, QRadioButton*mhv, QComboBox *cf);
    QString downloadLIN1();
    QString downloadLIN2();
    QString downloadLINTable(int busIndex);
	QString downloadperimsg();

    void fillInterfaceInfo();
	
    void clearISOTPTxConfigure(int chn);

    void clearISOTPRxConfigure(int chn);

//    void sendcmd();
    void receivecmd(const QString& );





    void isotp_warning(QString arg);
//    void action_canFreq_activated(int index, int subBusId);
//    void action_canFDFreq_activated(int index, int subBusId);
    void action_canFreq_currentTextChanged(int index, int subBusId);
    void action_canFDFreq_currentTextChanged(int index, int subBusId);
    void action_gpCanStdRateMode_toggled(int id, int subBusId);
    void action_gpCanFDRateMode_toggled(int id, int subBusId);
    void action_btnCanBtList_clicked(bool isFD, int subBusId);
    void action_btnCanConfirm_clicked(bool isFD, int subBusId);

    void initUIWidgets();
    void queryIsotpSettings(int chn);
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
//    QThread* uploadThread=nullptr;
    std::condition_variable cv2;
	void sendHexStrCmd(const QString &hexStr);
    bool m_isQueryResponseTimeout;

    void on_availableDeviceChanged();
    char chnNameList[1024] = {'\0'};
    char chnName[1024]= {'\0'};
    wb_uint16_t length =1024;
    unsigned char softversion[1024]= {'\0'};
    QStringList m_devname;




    void delAllChildeItem(QTreeWidgetItem *item);
    void addChannel(int nums);
    void addcanChannel(int nums);
    void delcanChildeItem(QTreeWidgetItem *item);

    QMap<int, QComboBox*> map;

};

Q_DECLARE_OPERATORS_FOR_FLAGS(DeviceConfig::CanConfReadOptions)

#endif // DEVICECONFIG_H
