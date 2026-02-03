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
    void loadVBFFile(const QString &vbfFiles);
    static VbfDownloadLib::VBFFILEHANDLE getHandleByFilePath(const QString &filePath);
    static QList<ActivePeriodicMessage>& getActivePeriodicMessageList();
    static void removeVbfPair(const QString &vbfPath);
    static void moveVbfPairUp(const QString &vbfPath);
    static void enableActiveMessage(bool state);
    static bool isEnableActiveMessage();

private slots:

    void on_toolButton_fileConfig_clicked();

    void on_toolButton_configUserService_clicked();

    void on_toolButton_channelSetting_clicked();

    void on_toolButton_ActiveMessageConfig_clicked();

    void on_startAllEcu_clicked();

signals:
    void canChannelChanged(const QStringList& list);

private:
    Ui::MainWindow *ui;
    // 存储VBF文件对应的handle，用户可以以handle为索引获取文件信息
    static QList<QPair<QString, VbfDownloadLib::VBFFILEHANDLE>> m_handleList;
    static QList<ActivePeriodicMessage> m_activeMessageList;
    static bool m_enableActiveMessage;
    QMenu *m_openMenu = nullptr;
    QMenu *m_saveMenu = nullptr;
    void initToolButton();
};

#endif // MAINWINDOW_H
