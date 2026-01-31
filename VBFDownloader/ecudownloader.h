#ifndef ECUDOWNLOADER_H
#define ECUDOWNLOADER_H

#include <QWidget>
#include <thread>
#include "globaldefine.h"
#include <QMutex>
#include <logwriter.h>
#include <QDate>

namespace Ui {
class ECUDownloader;
}

enum class ParseRespResult{
    ENTERSESSIONFAIL = -701, //否定应答
    UNLOCKFAIL,
    ERASE_RESP_NRC,
    REQUESTDONLOAD_RESP_NRC,
    TRANSTERDATA_RESP_NRC,
    ENDTRANSFER_RESP_NRC,
    CALC_CRC_RESP_NRC,
    CRC_RESP_NOT_EQUAL,//CRC校验结果不符
    RUN_ACTIVE_BOOTLOADER_RESP_NRC,
    RUN_CHECK_VALID_APP_RESP_NRC,
    RUN_CHECK_VALID_APP_RESP_NOT_AVALIABLE, //APP未就绪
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

    static QStringList getCurrentDownloadChn();
    void setEnable(bool enable);
    void setUsingChannel(const QString channel);

public slots:
    void updateCanChannel(const QStringList& list);

signals:
    void runDownLoadStepInfo(const QString& info,int runState,int ret);
private slots:
    void on_pushButton_clicked();

    void on_testConnect_clicked();

private:
    Ui::ECUDownloader *ui;
    QByteArray chnNameArray;
    bool downLoadIsRunning=false;
    bool userStopDownLoad=false;
    void setEcuParamit();
    int enterDefaultSession();
    int enterDownLoadSession();
    int beforeDownLoad();
    int downLoad();
    int afterDownLoad();

    int sendReqWaitResp(const QByteArray& req,QByteArray& resp,int maxWaitTimeNrc=5000);
    int sendReqNoResp(const QByteArray& req);
    std::thread downLoadThread;
    LogWriter* logWriter=nullptr;
    QString usedLogDir;
    QString defaultStyle;

    static QMutex mutex; //保护canChnUsedList
    static QStringList canChnUsedList;

    void writeLog(const QStringList& logData);
    QDate lastLogDate;

    void displayAndLog(const QString& str, int state, int ret);
    void addUdsDataToDisplay(const QString &requestData, const QString &responseData, int state, int ret);
};

#endif // ECUDOWNLOADER_H
