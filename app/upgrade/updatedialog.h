#ifndef UPDATEDIALOG_H
#define UPDATEDIALOG_H

#include <QDialog>
#include "QSimpleUpdater.h"

class updateNotifyDialog;
class ChangeLogDialog;

static const QString jsonUrl = "http://u158714.weizhan1.com/DownLoad/76855.html?a=download";

namespace Ui {
class UpdateDialog;
}

class UpdateDialog : public QDialog
{
    Q_OBJECT

public:
    explicit UpdateDialog(QWidget *parent = nullptr);
    void updateDevVersion(QString);
    void updateCurSNAndDevIdx(QString);
    ~UpdateDialog();

signals:
    void newVersionNotify();

private slots:
//    void updateChangeLog(const QString &);
    void updateBusInsightUpdateInfo(const QString &);
    void updateWIZBUSUpdateInfo(const QString &);
    void updateNewProductText(const QString &);
    void updateInfo(const QString &);
//    void updateWizbusUpdateInfo(const QString &);
    void downloadFinished(const QString &url, const QString &filepath);
    void networkReplayError(bool);
    void on_pbBusinsightUpdate_clicked();
    void openUpdateDialog();
    void on_pbWizbusUpdate_clicked();
    void showBusInsightLog();
    void showWizbusLog();
    void jumpToWeb(const QString url);

public slots:
    void writeCurVer();

protected:
    void showEvent(QShowEvent *event);

public:
    void checkForUpdates();
private:
    bool compare(QString newV, QString oldV);
    void killCurrentProcess();


private:
    Ui::UpdateDialog *ui;
    QSimpleUpdater *m_simpleUpdater;
    int m_devIndex = -1;
    QString m_devVersion;
    QString m_currentSN;
    QStringList m_newVersionList;
    updateNotifyDialog *m_notifyDialog = nullptr;
    bool m_isNetworkError = true;
    ChangeLogDialog *m_changeLogDialog = nullptr;
    bool m_isFileExist = false;
};

#endif // UPDATEDIALOG_H
