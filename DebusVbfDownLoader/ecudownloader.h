#ifndef ECUDOWNLOADER_H
#define ECUDOWNLOADER_H

#include <QWidget>
#include "globaldefine.h"
#include "vbfdownloaderdefine.h"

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
    void setDownloadTaskName(const QString &taskName);
    QString getDownloadTaskName();
    void startDownloadTask();
    bool isDownloadTaskEnable();
    QString getUsedChannelName();

signals:
    void runDownLoadStepInfo(const QString& info,int runState,int ret);

public slots:
    void updateCanChannel(const QStringList& list);

private slots:
    void on_comboBox_currentIndexChanged(const QString &arg1);

    void on_testConnect_clicked();

    void on_pushButton_clicked();

    void on_groupBox_toggled(bool arg1);

private:
    Ui::ECUDownloader *ui;
    static QStringList canChnUsedList;
    QString m_chnName;
    QString defaultStyle;
    VbfDownloadLib::DOWNLOADINS m_instance = 0;
};

#endif // ECUDOWNLOADER_H
