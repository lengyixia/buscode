#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QMap>

#include "globaldefine.h"
#include "vbfdownloaderdefine.h"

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
    static QList<ActivePeriodicMessage>& getActivePeriodicMessageList();
    static void addPeriodicMessage(const QList<ActivePeriodicMessage>& messageList);
    static void removeVbfPair(const QString &vbfPath);
    static void moveVbfPairUp(const QString &vbfPath);
    static void enableActiveMessage(bool state);
    static bool isEnableActiveMessage();
    static ProgrammeSettings getProgrameSettings();
    static void setProgrameSettings(const ProgrammeSettings& programmeSettings);
    bool loadVbfFile(const QString &filePath, uint32_t startAddress = 0);
    bool getVbfFileInfoByName(const QString &filePath, DyUdsDownloadLib::ProgrammingFileHandle *handle);
    static QList<QPair<QString, DyUdsDownloadLib::ProgrammingFileHandle>> getHandleList();
    void clearProject();

private slots:

    void on_toolButton_fileConfig_clicked();

    void on_toolButton_configUserService_clicked();

    void on_toolButton_channelSetting_clicked();

    void on_toolButton_ActiveMessageConfig_clicked();

    void on_startAllEcu_clicked();

    void on_toolButton_save_clicked();

    void on_toolButton_open_clicked();

    void on_toolButton_open_2_clicked();

    void on_toolButton__project_clicked();

    void on_toolButton_about_clicked();
    void closeEvent(QCloseEvent* e)override;

    void on_stopAllEcu_clicked();

signals:
    void canChannelChanged(const QStringList& list);

private:
    Ui::MainWindow *ui;
    // 存储VBF文件对应的handle，用户可以以handle为索引获取文件信息
    static QList<QPair<QString, DyUdsDownloadLib::ProgrammingFileHandle>> m_handleList;
    static QList<ActivePeriodicMessage> m_activeMessageList;
    static bool m_enableActiveMessage;
    QMenu *m_openMenu = nullptr;
    QMenu *m_saveMenu = nullptr;
    ProjectLoader *m_projectLoader = nullptr;
    ProjectSaver *m_projectSaver = nullptr;
    static ProgrammeSettings programeSetting;
    void initToolButton();

};

#endif // MAINWINDOW_H
