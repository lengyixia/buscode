#ifndef ECUWIDGET_H
#define ECUWIDGET_H
#define MAX_LOG_COUNT 50
#include"wizbus_types.h"
#include"CellEditorDialog.h"
#include <QWidget>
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
//ECU
struct ResponseTableData{
    ResponseTableData():request("1001"),
        Resonse("2233"),isEnable(true){}
    ResponseTableData(const ResponseTableData& other):
    request(other.request),Resonse(other.Resonse),isEnable(other.isEnable){}
    ~ResponseTableData()=default;
    QString request;
    QString Resonse;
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

//DAQ
struct DAQTableData{
    QString address;
    QString Length;
    QVariant encryption;
    QString odtnumber;
    QString daqnumber;
    QString period;
    bool isEnable;
    DAQTableData():Length("char"),isEnable(true){}
    DAQTableData(const DAQTableData& other):
    address(other.address),Length(other.Length),encryption(other.encryption),odtnumber(other.odtnumber),daqnumber(other.daqnumber),isEnable(other.isEnable){}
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
//    QMap<QString, bool> rowCheckStateMap;//映射每行request对应的复选框状态       can
//    QMap<int ,QString> rowRequestMap;//映射每行行号对应request的值
    // 指令与动作函数的映射

    int m_canMessageCount=0;
//    int m_linMessageCount=0;
//    int m_ipMessageCount=0;
    void initUi();
    void initConnect();
    void setLineEditValidator(QLineEdit *lineEdit);
    void loadSetting();
    void saveSetting();
    void initDevice();//注册端口变化回调函数
//   void recvDoCanDataCallBack(const wb_uint8_t *data, wb_uint16_t dataLen);
//    void recvDoLinDataCallBack(wb_uint8_t id,wb_uint8_t nad,wb_uint8_t* data,wb_uint16_t dataLen);

    void recvDoCanDataCallBack(const wb_uint8_t *data, wb_uint16_t dataLen, int err);
    void recvDoLinDataCallBack(wb_uint8_t id, wb_uint8_t nad, wb_uint8_t* data, wb_uint16_t dataLen, int error);

    void onIdChanged();//绑定requestID和responseID

    void sendResponseData(const QString& resp);//发送CAN诊断回复
    void sendLinResponseData(const QString& resp);//lin
    void onGetNewDiagData(const QString &requestData);//往界面写收到的数据
    void onGetNewLinDiagData(const QString &requestData);
    void on_comboBox_curLinPort_currentIndexChange(const QString &arg1);//使能端口DOLIN
    void on_comboBox_curCanPort_currentIndexChange(const QString &arg1);//CAN
    void on_tableWidget_canData_cellDoubleClicke(int row, int column);//弹出编辑单元格对话框
    void on_checkBox_enableCanFD_clicke(bool checked);//设置CAN FD相关参数
    //void on_checkBox_enableBrs_clicke(bool checked);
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
    void setCanfdBaudrate();//设置canfd波特率
    void setLinBaudrate();//设置lin波特率
    void on_comboBox_canFdDataLen_currentIndexChange(const QString &arg1);//设置CAN FD帧数据长度
    void setDoLinPadding(const char* chnName);//LIN数据填充
    void setDoLinStMin(const char* chnName);
     void setSlaveNad(const char* chnName);
     //ip
     QUdpSocket m_udpSocket;
     QPointer<QTcpSocket> m_tcpSocket{nullptr};
     QTcpServer m_tcpServer;
     enum class FrameType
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
     bool isHeaderRight(const QByteArray& data);
     bool isAvailableFrameType( const quint16& frameType);
     QStringList getAvailableIP();

     QList<ResponseTableData*>  ResponseDataList;//ECU
     QList<CTOTableData*> CtodataList; //Calibration
     QList<DAQTableData*> DaqdataList;//DAQ
private slots:
    void onChNamesChanged(const char* nameList);//端口变化处理
    void on_pushButton_addNewCanResponse_clicked();//在界面上添加一行响应
    void on_tableWidget_canData_customContextMenuRequested(const QPoint &pos);//右击编辑表格弹出菜单
    void on_tableWidget_canData_cellChanged(int row, int column);//编辑表格后自动更新hash
    void on_pushButton_clearRecv_clicked();
    void onLoadResponseFromFile();//从文件加载response
    void on_pushButton_clearLinRecv_clicked();
    void on_pushButton_apply_clicked();//can 应用按钮，所有设置点击应用后才会写到下位机
    void on_pushButton_linApply_clicked();

    void on_CanfdcheckboxClicked();//canfd使能
    //ip
//    void onLoadIpResponseFromFile();
    void onUdpReadyRead();
    void onTcpReadyRead();
    void onTcpSocketStatusChanged(QAbstractSocket::SocketState socketState);
    void activateResponse(const QByteArray& frame);
    bool checkAddress(const QByteArray& frame);
    void onlineResponse(const QByteArray& frame);
    void diagnosticResponse(const QByteArray& frame);
    void onNewConnection();
    void on_pushButton_clearIpRecv_clicked();
    void on_pushButton_listen_clicked(bool checked);
    void on_lineEdit_sourceAddress_editingFinished();
    void on_lineEdit_targetAddress_editingFinished();
    void on_lineEdit_furtherAction_editingFinished();
    void on_lineEdit_eid_editingFinished();
    void on_lineEdit_gid_editingFinished();



//Calibration
     void onIdChanged2();//绑定requestID和responseID
    void on_pushButton_addNewCanResponse_2_clicked();

    void on_comboBox_curCanPort_2_currentIndexChange(const QString &arg1);//calibration can

    void on_pushButton_apply_2_clicked();

    void on_pushButton_clearLinRecv_4_clicked();

    void on_tableWidget_CalibrationcanData_cellChanged(int row, int column);//编辑表格后更新

    void on_tableWidget_CalibrationcanData_customContextMenuRequested(const QPoint &pos);//右击菜单

    void on_tableWidget_CalibrationcanData_cellDoubleClicke(int row, int column);

    void onGetNewCtoDiagData(const QString &requestData);//往表中写

    void sendCtoResponseData(const QString& resp);//回复
//DAQ



    void on_pushButton_addNewCanResponse_3_clicked();
    void updateSecondColumn(int row, const QString &type);
    void on_tableWidget_DAQcanData_customContextMenuRequested(const QPoint &pos);
    void on_tableWidget_DAQcanData_cellDoubleClicke(int row, int column);

    void on_tableWidget_DAQcanData_cellChanged(int row, int column);

    void onGetNewDaqData();


//    void on_pushButton_clicked();

private:
    enum class DataType
    {
        clearDAQ=0XD6,
        createODT=0XD4,
        createEntry=0XD3,
        controlDAQ=0XDD,
        controlDAQNumber=0XDE,
        configureEntry=0XE2,
        configureEntryextend=0XE1,
        setSendCycle=0xE0
    };
    void recvCalibrationCanDataCallBack(const wb_uint8_t *data, wb_uint16_t dataLen, int err);
signals:
    void sigGetCanData(const QString &data);
    void sigGetCalibrationCanData(const QString &data);
};


#endif // ECUWIDGET_H
