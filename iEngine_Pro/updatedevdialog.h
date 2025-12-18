#ifndef UPDATEDEVDIALOG_H
#define UPDATEDEVDIALOG_H

#include <QDialog>
#include "canconnection.h"
#include <QPointer>
#include <devclient.h>

namespace Ui {
class UpdateDevDialog;
}

class UpdateDevDialog : public QDialog
{
    Q_OBJECT

public:
    explicit UpdateDevDialog(const QString& devName,CANCon::Connect_Type ctype,QWidget *parent = nullptr);
    ~UpdateDevDialog();
public slots:
    void dealDevUnswer(UPGRADESTEP, quint8);
    void devCommError(int);
    void setDevClient(QPointer<DevClient>);
private slots:

    void on_loadBin_clicked();

    void on_startUpdate_clicked();

    QByteArray makeMd5(const QByteArray& arr);

    void startWaitHandShakeAnswer(int ms);
    void showErrorMessage();
    void setSendProgress(int value);

    void setStep(int step);
    void showHand(int number);
    void enableStep(int number);
    void on_pushButton_clicked();
    void closeEvent(QCloseEvent *)override;
    void startWriteTime(int ms);

    void sendCancelUpgrade();

signals:
    void updateError(const QString& str);   
    void stopWait();
    void upgradeWindowClose();

private:
    Ui::UpdateDevDialog *ui;
    QByteArray binData;
    QString m_devName;
    CANCon::Connect_Type m_ctype;
    QPointer<DevClient> p_client;
    void runUpdate();
    void readAndAddMD5(const QString& str);
    void updateClientp(const QString& name);

    int devRunRet=-1; //下位机执行结果
    QTimer* waitTime=nullptr;
    QTimer* recvWriteTime=nullptr;
    bool WriteError=false;
    QString m_fileName;
    bool runningUpgrade=false;
};

#endif // UPDATEDEVDIALOG_H
