#ifndef ECUDOWNLOADER_H
#define ECUDOWNLOADER_H

#include <QWidget>
#include "globaldefine.h"
#include "udsdownloaderdefine.h"
#include <QDate>
#include "logwriter.h"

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
    void startDownloadTask();
    bool isDownloadTaskEnable();
    void setDownloadTeskEnable(bool enable);
    QString getUsedChannelName();
    QString getWillUseChannelName();
    void setWillUseChannelName(const QString &channelName);
    DyUdsDownloadLib::TransProtocol getWillUseProtocol();
    QString getDownloadTaskName();
    void setDownloadTaskName(const QString &taskName);
    void configActiveMessages();
    void flushProgressCallback(int progress);
    void flushProgramCallBack(const DyUdsDownloadLib::NoticeInformation* info);
    void setProtocl(int protocl);
    bool isTaskRunning();
    void stopDownload();
    void destroyHandle();

protected:
    bool eventFilter(QObject *obj, QEvent *event) override;

signals:
    void runDownLoadStepInfo(const QString& info,int runState,int ret);

public slots:
    void updateCanChannel(const QStringList& list);
    void setButtonText(const QString &text);

private slots:
    void on_comboBox_currentIndexChanged(const QString &arg1);

    //改为右击菜单触发
    void testConnect();
    void on_startButton_clicked();
    void onOpenLog();


private:
    Ui::ECUDownloader *ui;
    static QStringList canChnUsedList;
    QString m_chnName;
    QString defaultStyle;
    DyUdsDownloadLib::ProgrammingInstance m_instance = 0;
    LogWriter* logWriter=nullptr;

    QDate lastLogDate;
    QString usedLogDir;
    QString m_taskName;
    DyUdsDownloadLib::TransProtocol prot=DyUdsDownloadLib::TransProtocol::TransByDoCan;
    void showContextMenu(const QPoint &globalPos);

private slots:
    void displayAndLog(const QString& str, int state, int ret);
    void writeLog(const QStringList& logData);
};

#endif // ECUDOWNLOADER_H
