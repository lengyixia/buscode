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
    static CHANNEL_PARAMETER& getChnParamiter(){return m_channelParameter;}
    static DIAGNOSE_PARAMETER& getDiagParamiter(){return m_diagnoseParameter;}
    static const QList<VBFFileInfoToDownLoad>& getFileToDownLoad(){return m_vbfInfoList;}
    void addServiceBeforeDownload(const QString& vbfPath, const UserDefineService& userdefineService);
    void addServiceAfterDownload(const QString& vbfPath, const UserDefineService& userdefineService);
    bool getFileToDownLoadByName(const QString &vbfPath, VBFFileInfoToDownLoad *fileToDownLoad);

public slots:
    void openProject();

private slots:
    void on_toolButton_openProject_clicked();
    void on_toolButton_saveProject_clicked();
    void on_toolButton__project_clicked();
    void on_toolButton_parameter_clicked();
    void on_toolButton_about_clicked();
    void on_toolButton_channelSetting_clicked();

    void on_toolButton_save_clicked();

    void on_toolButton_open_clicked();

    void on_toolButton_fileConfig_clicked();

    void on_startDwonLoad_clicked();

    void on_startDwonLoad_2_clicked();

    void closeEvent(QCloseEvent* e)override;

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
    void initWorkArea();
};

#endif // MAINWINDOW_H
