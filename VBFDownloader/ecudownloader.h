#ifndef ECUDOWNLOADER_H
#define ECUDOWNLOADER_H

#include <QWidget>
#include <thread>
#include "globaldefine.h"

namespace Ui {
class ECUDownloader;
}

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

    void setEcuParamit();


    int connectEcu();
    int beforeDownLoad();
    int downLoad();
    int afterDownLoad();


    std::thread downLoadThread;


};

#endif // ECUDOWNLOADER_H
