#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

#include "channelsettingdialog.h"
#include "debusvbfparser.h"

class QListWidgetItem;

struct DIAGNOSE_PARAMETER
{
    bool useCanFd = false;
    bool enableBrs = false;
    uint8_t maxCanFdDlc = 8;
    uint8_t requestId = 0;
    uint8_t responseId = 0;
    bool useReqExtDd = false;
    uint8_t reqExtId = 0;
    bool useRespExtId = false;
    uint8_t respExtId = 0;
    bool useFlowControlPadding = false;
    uint8_t flowControlPadding = 0;
    bool useTransmitPadding = false;
    uint8_t transmitFramePadding = 0;
    uint8_t stmin = 0;
    uint16_t blockSize = 0;
};

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void on_toolButton_addfile_clicked();

    void on_toolButton_deletefile_clicked();

    void on_toolButton_upperfile_clicked();

    void on_toolButton_channelsettings_clicked();

    void on_checkBox_diagnoseOverFd_stateChanged(int arg1);

    void on_comboBox_canFdDlc_currentIndexChanged(const QString &arg1);

    void on_checkBox_enableBrs_stateChanged(int arg1);

    void on_lineEdit_requestId_editingFinished();

    void on_lineEdit_responseId_editingFinished();

    void on_checkBox__useReqExtId_stateChanged(int arg1);

    void on_lineEdit_reqExtId_editingFinished();

    void on_checkBox_useRespExtId_stateChanged(int arg1);

    void on_lineEdit_respExtId_editingFinished();

    void on_checkBox_useFlowControlPadding_stateChanged(int arg1);

    void on_checkBox_useTransmitFramePadding_stateChanged(int arg1);

    void on_lineEdit_transmitFramePadding_editingFinished();

    void on_spinBox_stMin_valueChanged(int arg1);

    void on_spinBox_blockSize_valueChanged(int arg1);

    void on_checkBox_useChannelSettings_stateChanged(int arg1);

    void on_lineEdit_flowControlPadding_editingFinished();

    void on_listWidget_filelist_itemClicked(QListWidgetItem *item);

private:
    Ui::MainWindow *ui;
    CHANNEL_PARAMETER m_channelParameter;
    DIAGNOSE_PARAMETER m_diagnoseParameter;
    bool m_useChannelSettings = false;
    QMap<QString, VBF> m_vbfInfoMap;
};

#endif // MAINWINDOW_H
