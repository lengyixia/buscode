#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QMap>

#include "globaldefine.h"
#include "VbfStruct.h"

class QListWidgetItem;
class ProjectLoader;
class ProjectSaver;
class FlashingFileConfigDialog;
class QTreeWidgetItem;
class ActivePeriodicMessage;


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
    bool getFileToDownLoadByName(const QString &vbfPath, VBFFileInfoToDownLoad *&fileToDownLoad);
    static void addPeriodicMessage(const QList<ActivePeriodicMessage> &periodicMessageList);
    static  CHANNEL_PARAMETER& getChnParamiter();
    static  DIAGNOSE_PARAMETER& getDiagParamiter();
    static  ProgrammeSettings& getProgrameSettings();
    static  QList<VBFFileInfoToDownLoad>& getFileToDownLoad();
    static QList<ActivePeriodicMessage> &getActivePeriodicMessage();
    static ServiceBeforeAndAfterFlush& getServiceBeforeAndAfterFlush();
    static bool checkEraseRoutineIdValid();//检查
    static bool checkCalcCrcRoutineIdValid();//检查
    static bool checkActiveBooloaderRoutineIdValid();//检查

private slots:
    void on_toolButton__project_clicked();
    void on_toolButton_about_clicked();
    void on_toolButton_channelSetting_clicked();
    void on_toolButton_save_clicked();
    void on_toolButton_open_clicked();
    void on_toolButton_fileConfig_clicked();
    void on_startAllEcu_clicked();
    void on_stopAllEcu_clicked();
    void closeEvent(QCloseEvent* e)override;
    void on_toolButton_ActiveMessageConfig_clicked();
    void on_toolButton_open_2_clicked();
    void on_toolButton_open_3_clicked();

    void on_toolButton_configUserService_clicked();

signals:
    void canChannelChanged(const QStringList& list);

private:
    Ui::MainWindow *ui;
    static CHANNEL_PARAMETER m_channelParameter;
    static DIAGNOSE_PARAMETER m_diagnoseParameter;
    static QList<VBFFileInfoToDownLoad> m_vbfInfoList;
    static ProgrammeSettings programeSetting;
    static QList<ActivePeriodicMessage> m_activePeriodicMessageList;
    static ServiceBeforeAndAfterFlush serviceBeforeAndAfterFlush;
    QMenu *m_openMenu = nullptr;
    QMenu *m_saveMenu = nullptr;

    bool getVBFInfoByName(const QString &vbfPath, VBF* vbfInfo);
    void removeVBFInfoByName(const QString &vbfPath);


    ProjectLoader *m_projectLoader = nullptr;
    ProjectSaver *m_projectSaver = nullptr;

    void clearPrject();
};

#endif // MAINWINDOW_H
