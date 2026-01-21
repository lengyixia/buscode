#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QMap>

#include "channelsettingdialog.h"
#include "debusvbfparser.h"

class QListWidgetItem;
class ProjectLoader;
class ProjectSaver;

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
    void initToolButton();
    void initOpenRecentMenu();
    void checkSaveProject();
    void loadVBFFile(const QString &vbfFiles);
    void setUseChannelSettings(bool useChannelSettings);
    void setDiagnoseParameter(const DIAGNOSE_PARAMETER& parameter);
    void setChannelSettings(const CHANNEL_PARAMETER& parameter);
    bool saveProject(bool isSaveAs);

public slots:
    void openProject();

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

    void on_checkBox_useFlowControlPadding_stateChanged(int arg1);

    void on_checkBox_useTransmitFramePadding_stateChanged(int arg1);

    void on_lineEdit_transmitFramePadding_editingFinished();

    void on_checkBox_useChannelSettings_stateChanged(int arg1);

    void on_lineEdit_flowControlPadding_editingFinished();

    void on_listWidget_filelist_itemClicked(QListWidgetItem *item);

    void on_toolButton_openProject_clicked();

    void on_toolButton_saveProject_clicked();

    void on_toolButton_clicked();

private:
    Ui::MainWindow *ui;
    CHANNEL_PARAMETER m_channelParameter;
    DIAGNOSE_PARAMETER m_diagnoseParameter;
    bool m_useChannelSettings = false;
    QList<QPair<QString, VBF>> m_vbfInfoList;
    QMenu *m_openMenu = nullptr;
    QMenu *m_saveMenu = nullptr;
    QMenu *m_openRecentMenu = nullptr;

    bool getVBFInfoByName(const QString &vbfPath, VBF* vbfInfo);

    ProjectLoader *m_projectLoader = nullptr;
    ProjectSaver *m_projectSaver = nullptr;
};

#endif // MAINWINDOW_H
