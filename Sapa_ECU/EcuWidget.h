#ifndef ECUWIDGET_H
#define ECUWIDGET_H
#define MAX_LOG_COUNT 5000
#include"wizbus_types.h"
#include"wizbus_basic_c++.h"
#include"CellEditorDialog.h"
#include"DaqEvent.h"
#include"dyxcplib.h"
#include<QWidget>
#include<QMenu>
#include<QHash>
#include<QPointer>
#include<QThread>
#include<QSettings>
#include<QUdpSocket>
#include<QTcpSocket>
#include<QTcpServer>
#include<QSharedPointer>
#include<QLineEdit>
#include<QSpinBox>
#include<QComboBox>
#include<QTimer>
#include<QFile>
#include<QTableWidget>

//ECU
struct ResponseTableData
{
    ResponseTableData():request("1001"),Resonse("2233"),isEnable(true){}
    ResponseTableData(const ResponseTableData& other):
    request(other.request),
      Resonse(other.Resonse),
      isEnable(other.isEnable){}
    ~ResponseTableData()=default;
    QString request;
    QString Resonse;
    bool ackDelay=false;
    bool isEnable;
};

//Calibration
struct CTOTableData{
    QString request;
    QString Resonse;
    bool isEnable;
    CTOTableData():request("1001"),
        Resonse("2233"),isEnable(true){}
    CTOTableData(const CTOTableData& other):
    request(other.request),Resonse(other.Resonse),isEnable(other.isEnable){}
    ~CTOTableData()=default;
};

Q_DECLARE_METATYPE(ResponseTableData)
Q_DECLARE_METATYPE(ResponseTableData*)

QT_BEGIN_NAMESPACE
namespace Ui { class EcuWidget; }
QT_END_NAMESPACE
/**
 * @brief The EcuWidget class
 * 主界面类
 */
class DaqTreeModel;
class EcuWidget : public QWidget
{
    Q_OBJECT

public:
    EcuWidget(QWidget *parent = nullptr);
    ~EcuWidget();

private:
    Ui::EcuWidget *ui;
    //自动保存CAN界面编辑的请求数据和回复数据，界面有两个同样的请求值时只存储第二个，有请求时直接从这里查询回复
    QHash<QString,QString> m_responseDataHash;
    QHash<QString,QString> m_linResponseDataHash;//LIN
    QPointer<CellEditorDialog> mp_cellEdtorDialog{nullptr};//编辑数据对话框
    QPointer<QSettings> mp_setting{nullptr};
    bool m_isRunning{false};
    int m_canMessageCount=0;
    void initUi();
    void initConnect();
    void setLineEditValidator(QLineEdit *lineEdit);
    void loadSetting();
    void saveSetting();
    void initDevice();//注册端口变化回调函数
    void recvDoCanDataCallBack(const wb_uint8_t *data, wb_uint16_t dataLen, int err);
    void recvDoLinDataCallBack(wb_uint8_t id, wb_uint8_t nad, wb_uint8_t* data, wb_uint16_t dataLen, int error);
    void onIdChanged();//绑定requestID和responseID
    void sendResponseData(const QString& resp);//发送CAN诊断回复
    void sendLinResponseData(const QString& resp);//lin
    void onGetNewDiagData(const QString &requestData);//往界面写收到的数据
    void enableCalibrationCanfd(const bool enable);

    void on_tableWidget_canData_cellDoubleClicke(int row, int column);//弹出编辑单元格对话框
    void on_checkBox_enableCanFD_clicke(bool checked);//设置CAN FD相关参数
    void on_lineEdit_canPadding_textChange(const QString &arg1);//can 帧填充
    void on_checkBox_canPadding_clicke();
    void on_lineEdit_extdID_textChange(const QString &arg1);//设置发送扩展ID
    void on_checkBox_extdID_clicke();
    void on_lineEdit_respExtdID_textChange(const QString &arg1);//回复扩展ID
    void on_checkBox_respExtdID_clicke();
    void on_lineEdit_canFlowPadding_textChange(const QString &arg1);//CAN流控填充
    void on_checkBox_canFlowPadding_clicke();
    void on_lineEdit_STmin_textChange(const QString &arg1);
    void on_lineEdit_blockSize_textChange(const QString &arg1);
    void setCanBaudrate();//设置can波特率
    void setCalibrationCanBaudrate();
    void setCanfdBaudrate();//设置canfd波特率
    void setCalibrationCanfdBaudrate();
    void setLinBaudrate();//设置lin波特率
    void on_comboBox_canFdDataLen_currentIndexChange(const QString &arg1);//设置CAN FD帧数据长度
    void setDoLinPadding(const char* chnName);//LIN数据填充
    void setDoLinStMin(const char* chnName);
    void setSlaveNad(const char* chnName);
    void showLogOnUi(const QString &content,const bool &isReceived);
    void removeTableWidgetCanDataSelectedRows();
     //doip
    enum class UdsTableColumn:int
    {
        RequestData=0,
        SelectRequestData,
        ResponseData,
        SelectResponseData,
        LoadDataFromFile,
        Enable
    };
     QUdpSocket m_udpSocket;
     QPointer<QTcpSocket> m_tcpSocket{nullptr};
     //QPointer<QTcpSocket> m_tcpSocket0{nullptr};
     QTcpServer m_tcpServer;
     enum class FrameType:quint16
     {
         DenyType=0x0000,
         IdentifyType=0x0001,
         EidType=0x0002,
         VinType=0x0003,
         VResponseType=0x0004,
         ActivityType=0x0005,
         ActivityResponse=0x0006,
         OnlineType=0x0007,
         OnlineResponseType=0x0008,
         NodeType=0x4001,
         DiagnosticPowerMode=0x4003,
         DiagnosticSessionControl=0x8001,
         DiagnosticsResponse=0x8002,
         DiagnosticsDenyResponse=0x8003
     };
     QHash<QString,QString> m_ipResponseDataHash;
     QSet<QString> activeSourceId;
     QList<quint8> m_validProtocolVersionList{0x00,0x01,0x02,0x03,0xff};
     QTimer m_announceVinTimer;
     quint64 m_announceTime{3};
     bool isAvailableFrameType( const quint16& frameType);
     QStringList getAvailableIP();
     bool isValidHeader(const QByteArray &wholeFrame,QPointer<QTcpSocket> &tcpSocket);
     bool isValidDoipProtocolVersion(const QByteArray &wholeFrame,QPointer<QTcpSocket> &tcpSocket);
     bool isSupportedProtocolVersion(const quint8 &protocolVersion);
     void headerNegativeResponse(QPointer<QTcpSocket> &tcpSocket,const QString &nackCode);
     bool isPayloadLengthRight(const qint32 &length,const QByteArray &payload) const;
     bool announceVin(const QHostAddress &targetAddr,const int &targetPort);
     bool broadInfo(const QHostAddress &targetAddr,const int &targetPort);
     //calibration
     QList<ResponseTableData*>  ResponseDataList;//ECU
     QList<CTOTableData*> CtodataList; //Calibration
     QTimer m_timer;
     quint32 m_responseValue{0};
     QTimer m_clearLogTimer;
     QSettings m_settings{"DY","UDS ECU Simulation"};
     QString m_projectFilePath;

private slots:
    void onChNamesChanged(const QString &nameList);//端口变化处理
    void on_pushButton_addNewCanResponse_clicked();//在界面上添加一行响应
    void on_tableWidget_canData_customContextMenuRequested(const QPoint &pos);//右击编辑表格弹出菜单
    void on_tableWidget_canData_cellChanged(int row, int column);//编辑表格后自动更新hash
    void on_pushButton_clearRecv_clicked();
    void onLoadResponseFromFile();//从文件加载response
    void on_pushButton_clearLinRecv_clicked();
    void on_pushButton_apply_clicked();//can 应用按钮，所有设置点击应用后才会写到下位机
    void on_pushButton_linApply_clicked();
    void on_CanfdcheckboxClicked();//canfd使能
    void onUdpReadyRead();
    void onTcpReadyRead();

    void onTcpSocketStatusChanged(QAbstractSocket::SocketState socketState);
    void activateResponse(const QByteArray& frame);
    bool checkAddress(const QByteArray& frame);
    void onlineResponse(const QByteArray& frame);
    void diagnosticResponse(const QByteArray& frame);
    void onNewConnection();
    void on_pushButton_clearIpRecv_clicked();
    void on_pushButton_listen_clicked();
    void on_lineEdit_sourceAddress_editingFinished();
    void on_lineEdit_targetAddress_editingFinished();
    void on_lineEdit_furtherAction_editingFinished();
    void on_lineEdit_eid_editingFinished();
    void on_lineEdit_gid_editingFinished();
    void on_pushButton_addNewCanResponse_2_clicked();
    void on_pushButton_apply_2_clicked();
    void on_pushButton_clearLinRecv_4_clicked();
    void on_tableWidget_CalibrationcanData_cellChanged(int row, int column);//编辑表格后更新
    void on_tableWidget_CalibrationcanData_customContextMenuRequested(const QPoint &pos);//右击菜单
    void on_tableWidget_CalibrationcanData_cellDoubleClicke(int row, int column);
    void onGetNewCtoDiagData(const QString &requestData);//往表中写
    void sendCtoResponseData(const QString& resp);//回复

    //DAQ
    void onSigGetCalibrationCanData(const quint32 &msgId,const QByteArray &data);
    void sendDaqData();
    void clearCalibrationLog();
    void on_radioButton_master_toggled(bool checked);
    void onGetNewLinDiagData(const QString &requestData);
    void on_lineEdit_canRequestID_2_textChanged(const QString &arg1);
    void on_lineEdit_canResponseID_2_textChanged(const QString &arg1);

private:
    enum class DataType:quint8
    {
        ClearDaq=0xD6,
        CreateDaq=0xD5,
        CreateOdt=0xD4,
        CreateEntry=0xD3,
        GetDaqResolutionInfo=0xD9,
        GetDaqProcessorInfo=0xDA,
        StartStopSynch=0xDD,
        GetDaqClock=0xDC,
        StartStopDaqList=0xDE,
        SetDaqPtr=0xE2,
        WriteDaq=0xE1,
        SetDaqListMode=0xE0
    };
    QByteArray ms;
    void adjusttableWidget_canDataColumnWidth();
    void addNewDoipLine(ResponseTableData *data);
    QString findSecondFromPairList(const QString &key,const QList<QPair<QString,QString>> &pairList);
    quint8 m_odtEntryNumber;
    QString currentOpenchn;
    quint8 m_nextBlockNumber=1;
    QMap<QString,QFile*> m_downLoadFileMap;
    QString m_lastDownLoadFile;
    quint32 m_txId{0};
    quint32 m_rxId{0};

protected:
    void resizeEvent(QResizeEvent *event) override;

signals:
    void sigGetCanData(const QString &data);
    void sigGetLinData(const QString &data);
    void sigGetCalibrationCanData(const quint32 &msgId,const QByteArray &data);
    void sigChNamesChanged(const QString &nameList);
    /************************daq************************/
public:
    static QMap<uint32_t,MeasuredInfo> m_measurementAddrInfoMapping;
    static QMap<uint32_t,QVariant> m_historyValue;
private:
    void sendDaqResponseData(const quint8 &command,const QByteArray &data=QByteArray{});
    void saveLastValue();
    void findTableWidget(QTableWidget *tableWidget,const QString &key);
    QList<PDaqEvent> m_daqEventList;
    QList<ECU::DaqList> m_tmpDaqList;
    ECU::DaqPtr m_daqPtr;
    quint8 m_odtNumber{0};
    QString m_a2lFileFullName;
    DaqTreeModel *m_daqTreeModel{nullptr};
    bool m_doCanRunning{0};
    bool m_doLinRunning{0};
    bool m_doIpRunning{0};

private slots:
    void onGetNewDaqData(const QByteArray &msg);//接收DAQ指令
    void onSendDaqResponseData(const QByteArray& resp);//回复
    void on_pushButtonLoadA2l_clicked();
    void on_comboBoxCurEcu_currentIndexChanged(const QString &arg1);
    void on_pushButtonDeleteSelectedCtoRow_clicked();
    void on_pushButtonDeleteSelectedUdsRow_clicked();
    void on_tabWidget_0_currentChanged(int index);
    void on_checkBox_extdID_stateChanged(int arg1);
    void on_checkBox_respExtdID_stateChanged(int arg1);
    void on_checkBox_canPadding_stateChanged(int arg1);
    void on_checkBox_canFlowPadding_stateChanged(int arg1);
    void on_checkBox_linPadding_stateChanged(int arg1);
    void on_toolButton_file_clicked();
    void on_toolButton_configuration_clicked();
    void on_toolButton_help_clicked();
    void on_toolButton_hideToolBar_toggled(bool checked);
    void on_toolButton_saveAsProject_clicked();
    void on_toolButton_openProject_clicked();
    void on_toolButton_saveProject_clicked();
    void on_toolButtonDiagnostics_toggled(bool checked);
    void on_toolButtonCalibration_toggled(bool checked);
    void on_comboBoxProtocolSettings_currentIndexChanged(int index);
    void on_toolButton_start_clicked();
    void on_toolButton_aboutUdsEcuSimulatoin_clicked();
    void on_checkBox_calibrationEnableCanFD_clicked(bool checked);
    void on_lineEditDiagnosticResponseFilter_textChanged(const QString &arg1);
    void on_lineEditCalibrationFilter_textChanged(const QString &arg1);
};
#endif // ECUWIDGET_H
