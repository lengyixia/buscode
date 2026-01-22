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
    void setChnParamiter(CHANNEL_PARAMETER* chnPara);
    void setDiagParamiter(DIAGNOSE_PARAMETER* diagPara);

public slots:
    void updateCanChannel(const QStringList& list);

signals:
    void runDownLoadStepInfo(const QString& info,int ret);
private:
    Ui::ECUDownloader *ui;
    CHANNEL_PARAMETER* m_chnPara;
    DIAGNOSE_PARAMETER* m_diagPara;
    QByteArray chnNameArray;

    void setEcuParamit();

    int enterDownLoadSession();
    int beforeDownLoad();
    int downLoad();
    int afterDownLoad();

    int sendReqWaitResp(const QByteArray& req,QByteArray& resp);
    int sendReqNoResp(const QByteArray& req);
    std::thread downLoadThread;
};

#endif // ECUDOWNLOADER_H
