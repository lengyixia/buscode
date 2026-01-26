#ifndef ECUDOWNLOADER_H
#define ECUDOWNLOADER_H

#include <QWidget>
#include <thread>
#include "globaldefine.h"

namespace Ui {
class ECUDownloader;
}

enum class ParseRespResult{
    ENTERSESSIONFAIL = -701, //否定应答
    UNLOCKFAIL,
    REQUESTDONLOAD_RESP_NRC,
    TRANSTERDATA_RESP_NRC,
    ENDTRANSFER_RESP_NRC,
    RESP_NOT_MATCH_USERDEFINED,
};

class ECUDownloader : public QWidget
{
    Q_OBJECT

public:
    explicit ECUDownloader(QWidget *parent = nullptr);
    ~ECUDownloader();
    void setEcuName(const QString& name);
    QString getEcuName()const;
    bool isEnable()const;
    QString getCanChnName()const;

    void startDownLoad();
    void stopDownLoad();

public slots:
    void updateCanChannel(const QStringList& list);

signals:
    void runDownLoadStepInfo(const QString& info,int ret);
private slots:
    void on_pushButton_clicked();

private:
    Ui::ECUDownloader *ui;
    QByteArray chnNameArray;
    bool downLoadIsRunning=false;
    bool userStopDownLoad=false;
    void setEcuParamit();
    int enterDownLoadSession();
    int beforeDownLoad();
    int downLoad();
    int afterDownLoad();

    int sendReqWaitResp(const QByteArray& req,QByteArray& resp,int maxWaitTimeNrc=5000);
    int sendReqNoResp(const QByteArray& req);
    std::thread downLoadThread;

    static QStringList canChnUsedList;
};

#endif // ECUDOWNLOADER_H
