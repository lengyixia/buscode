#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

#include <QMap>
#include <QTimer>
#include "libdemodatamodel.h"
#include <QAtomicInt>
#include "sendobject.h"
#include "wizbus_types.h"
#include "wizbus_message.h"
#include <QStringListModel>


QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

typedef QPair<QString,int> SlaveDataKey;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void on_pushButton_clicked();

    void on_pushButton_2_clicked();

    void on_pushButton_3_clicked();

    void on_pushButton_4_clicked();

    void on_pushButton_5_clicked();

    void on_pushButton_6_clicked();

//    void on_pushButton_7_clicked();

    void on_pushButton_8_clicked();

    void on_pushButton_9_clicked();

    void on_pushButton_10_clicked();

    void on_pushButton_11_clicked();

    void on_pushButton_12_clicked();

    void on_pushButton_13_clicked();

    void on_pushButton_14_clicked();

    void on_pushButton_15_clicked();

    void on_pushButton_16_clicked();

    void on_pushButton_17_clicked();

    void on_pushButton_18_clicked();

    void on_pushButton_19_clicked();

    void on_pushButton_20_clicked();

    void on_pushButton_21_clicked();

    void on_pushButton_22_clicked();

    void on_pushButton_23_clicked();

    void on_pushButton_24_clicked();

    void on_checkBox_toggled(bool checked);

    void on_pushButton_25_clicked();

    void on_pushButton_28_clicked();

    void on_pushButton_29_clicked();

    void on_pushButton_26_clicked();

    void callback(wb_uint8_t, wb_uint32_t id, wb_uint8_t leng, wb_uint8_t * data,
                  wb_uint64_t time,
                  wb_uint16_t errcode,
                  wb_int8_t *ch
                  );

    void on_pushButton_27_clicked();

    void on_checkBox_2_toggled(bool checked);

    void on_pushButton_30_clicked();

    void on_pushButton_31_clicked();

    void on_pushButton_32_clicked();

    void on_pushButton_33_clicked();

    void on_pushButton_34_clicked();

    void closeEvent(QCloseEvent *)override;

    void on_pushButton_35_clicked();

//    void on_pushButton_36_clicked();

    void on_checkBox_4_toggled(bool checked);
    void getbuslod(float rate,wizbus::TIMESTAMP time,char* portname);

    void on_pushButton_37_clicked();

    void on_pushButton_38_clicked();

    void on_pushButton_39_clicked();

    void on_pushButton_40_clicked();

    void on_pushButton_41_clicked();

    void on_pushButton_42_clicked();

    void recvDianoseData(quint8* ch,quint16 len);

    void on_pushButton_43_clicked();

    void on_pushButton_44_clicked();

    void on_pushButton_45_clicked();

    void on_checkBox_5_toggled(bool checked);

    void on_pushButton_46_clicked();

    void on_pushButton_47_clicked();

    void displaySendnum(int);

    void txFinished(const QString& port);

    void checkLostNum();

    void on_pushButton_48_clicked();

    void on_pushButton_49_clicked();

    void on_pushButton_50_clicked();

    void on_pushButton_51_clicked();

    void on_pushButton_52_clicked();

    void on_pushButton_53_clicked();

    void on_pushButton_54_clicked();

    void on_pushButton_55_clicked();

    void on_pushButton_56_clicked();

    void on_pushButton_57_clicked();

    void on_pushButton_58_clicked();

    void on_pushButton_59_clicked();

    void on_pushButton_60_clicked();

    void on_pushButton_61_clicked();

    void on_pushButton_62_clicked();

    void on_pushButton_63_clicked();

    void on_pushButton_64_clicked();

    void on_pushButton_65_clicked();

    void on_pushButton_66_clicked();

    void on_pushButton_68_clicked();

    void on_pushButton_67_clicked();

    void on_pushButton_69_clicked();

    void on_pushButton_70_clicked();

    void on_pushButton_71_clicked();

    void on_pushButton_72_clicked();

    void on_pushButton_73_clicked();

    void on_pushButton_84_clicked();

    void on_pushButton_76_clicked();

    void on_pushButton_78_clicked();

    void on_pushButton_79_clicked();

    void on_pushButton_80_clicked();

    void on_pushButton_77_clicked();

    void on_pushButton_81_clicked();

    void on_pushButton_74_clicked();

    void on_pushButton_82_clicked();

    void on_pushButton_83_clicked();

    void SlaveRecv(wb_uint8_t id,wb_uint8_t nad,wb_uint8_t* data,wb_uint16_t dataLen);

    void on_pushButton_75_clicked();

    void on_pushButton_85_clicked();

    void on_listView_customContextMenuRequested(const QPoint &pos);

    void on_pushButton_87_clicked();

    void on_pushButton_86_clicked();

    void on_pushButton_90_clicked();

    void on_pushButton_89_clicked();

    void on_pushButton_88_clicked();

    void on_pushButton_91_clicked();

    void on_pushButton_93_clicked();

    void on_pushButton_95_clicked();
    void on_pushButton_94_clicked();

    void on_pushButton_92_clicked();

    void on_pushButton_98_clicked();

    void on_pushButton_105_clicked();

    void on_pushButton_104_clicked();

    void on_listView_2_customContextMenuRequested(const QPoint &pos);

    void on_pushButton_100_clicked();

    void on_pushButton_101_clicked();

    void on_pushButton_102_clicked();

    void on_pushButton_103_clicked();

    void on_pushButton_96_clicked();

    void on_pushButton_97_clicked();

    void on_pushButton_99_clicked();

    void on_pushButton_106_clicked();

    void on_pushButton_107_clicked();

    void on_pushButton_108_clicked();

    void on_pushButton_109_clicked();

    void on_pushButton_110_clicked();

    void on_pushButton_111_clicked();

    void on_pushButton_112_clicked();

    void on_pushButton_113_clicked();

    void on_pushButton_114_clicked();

    void on_pushButton_115_clicked();

    void on_pushButton_116_clicked();

    void on_pushButton_117_clicked();

    void on_pushButton_118_clicked();

    void on_pushButton_119_clicked();

    void on_pushButton_120_clicked();

    void on_pushButton_121_clicked();

    void on_pushButton_122_clicked();

    void on_pushButton_123_clicked();

    void on_pushButton_125_clicked();

    void on_pushButton_126_clicked();

    void on_pushButton_127_clicked();

    void on_pushButton_128_clicked();

    void on_pushButton_129_clicked();

    void on_pushButton_130_clicked();

    void on_pushButton_131_clicked();

    void on_pushButton_132_clicked();

    void updateSignalList(const QString& name);

    void on_comboBox_24_currentTextChanged(const QString &arg1);

    void on_pushButton_133_clicked();

    void on_pushButton_134_clicked();

    void on_pushButton_135_clicked();

    void on_pushButton_136_clicked();

    void on_pushButton_137_clicked();

    void on_pushButton_138_clicked();

    void on_pushButton_139_clicked();

    void on_pushButton_140_clicked();

    void on_pushButton_141_clicked();

    void on_pushButton_147_clicked();

    void on_pushButton_148_clicked();

    void on_pushButton_142_clicked();

    void on_pushButton_143_clicked();

    void on_pushButton_144_clicked();

    void on_pushButton_145_clicked();

    void on_pushButton_146_clicked();

    void on_pushButton_154_clicked();

    void on_pushButton_149_clicked();

    void on_pushButton_150_clicked();

    void on_pushButton_151_clicked();

    void on_pushButton_152_clicked();

    void on_pushButton_153_clicked();

    void on_pushButton_155_clicked();

    void on_pushButton_156_clicked();

    void on_pushButton_157_clicked();
    void runread4();
    void runread5();
    void on_pushButton_158_clicked();

    void on_pushButton_159_clicked();

    void on_pushButton_160_clicked();

    void on_pushButton_161_clicked();

    void on_pb_loadDbc_clicked();

    void on_pushButton_162_clicked();

    void on_pushButton_163_clicked();

    void on_comboBox_28_currentIndexChanged(int index);

    void on_spinBox_28_valueChanged(int arg1);

    void on_spinBox_29_valueChanged(int arg1);
    void on_pushButton_7_clicked();

    void on_pushButton_124_clicked();

    void on_pushButton_164_clicked();

signals:
    void stopTestLin();
    void stopTestRecvLin();
    void stopTestRecvLinSlave();


private:
    Ui::MainWindow *ui;
    void runRead();
    void runread2();
    void runread3();

    QMap<QString,SendObject*> sending;
    bool reading;
    WB_HANDLE recvHandle=nullptr;
    QThread* readingThread=nullptr;
    QThread* readingThread2=nullptr;
    QThread* readingThread3=nullptr;
    LibDemoDataModel* canTestmodel;
    LibDemoDataModel* linTestModel;
    LibDemoDataModel* linSlaveTestModel;
    QString linMasterChn;
    QAtomicInt allsendnum=0;
    QAtomicInt allrecvOKnum=0;
    QAtomicInt allrecvErrornum=0;

    QTimer* freshPageTime;

    typedef QPair<int,QByteArray> LinIdMsg;
    QList<LinIdMsg> masterMsgList;

    QStringListModel masterDataModel;
    QStringListModel slaveDataModel;
    bool linTestRunning=false;
    bool linMasterRecving=false;
    bool linSlaveRecving=false;
    QAtomicInt allSendLinNum=0;
    QAtomicInt masterAllRecvLinOkNum=0;
    QAtomicInt masterAllRecvLinErroNum=0;


    QAtomicInt slaveAllRecvLinOkNum=0;
    QAtomicInt slaveAllRecvLinErroNum=0;
    void autoTestMasterRecvLinMsg();

    QMap<SlaveDataKey,QByteArray> slaveDataMap;
    QList<SlaveDataKey>    slaveMsgList;
    WB_HANDLE linslaveHandle=nullptr;

    void recvFrMsg();

    bool readfr=false;
    QStringList FNameList;
    QMap<QString,int> rollCounter;

    QTimer e2eSendTime;
    QTimer normalSendTime;

    QTimer testGetChnTime;

//    QList<long long> recvNum;
};
#endif // MAINWINDOW_H
