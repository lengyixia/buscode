#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QMap>

#include "channelsettingdialog.h"

#include "globaldefine.h"
#include "VbfStruct.h"

class QListWidgetItem;
class ProjectLoader;
class ProjectSaver;
class FlashingFileConfigDialog;
class QTreeWidgetItem;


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
    static const CHANNEL_PARAMETER& getChnParamiter(){return m_channelParameter;}
    static const DIAGNOSE_PARAMETER& getDiagParamiter(){return m_diagnoseParameter;}
    static const QList<VBFFileInfoToDownLoad>& getFileToDownLoad(){return m_vbfInfoList;}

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

//    void on_listWidget_filelist_itemClicked(QListWidgetItem *item);

    void on_toolButton_openProject_clicked();

    void on_toolButton_saveProject_clicked();

    void on_toolButton_clicked();
    void on_toolButton_flashingFileConfig_clicked();

    void on_treeWidget_fileList_itemClicked(QTreeWidgetItem *item, int column);

    void on_toolButton_start_clicked();

    void on_toolButton_loaddllPath_clicked();

    void on_lineEdit_variantkey_editingFinished();

signals:
    void canChannelChanged(const QStringList& list);

private:
    Ui::MainWindow *ui;
    static CHANNEL_PARAMETER m_channelParameter;
    static DIAGNOSE_PARAMETER m_diagnoseParameter;
    static QList<VBFFileInfoToDownLoad> m_vbfInfoList;
    QMenu *m_openMenu = nullptr;
    QMenu *m_saveMenu = nullptr;
    QMenu *m_openRecentMenu = nullptr;

    bool getVBFInfoByName(const QString &vbfPath, VBF* vbfInfo);
    void removeVBFInfoByName(const QString &vbfPath);

    ProjectLoader *m_projectLoader = nullptr;
    ProjectSaver *m_projectSaver = nullptr;
    FlashingFileConfigDialog *m_flashFileDialog = nullptr;
};

#endif // MAINWINDOW_H
