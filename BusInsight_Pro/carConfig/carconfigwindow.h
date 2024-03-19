#ifndef CARCONFIGWINDOW_H
#define CARCONFIGWINDOW_H

#include <QDialog>
#include <QMap>

struct CarConfigItem {
    QString ccp;
    QString itemName;
    QList<QString> itemValues;
    QList<QString> itemInfos;
    QString currentText;
};

namespace Ui {
class CarConfigWindow;
}

class CarConfigWindow : public QDialog
{
    Q_OBJECT
public:
    explicit CarConfigWindow(QWidget *parent = nullptr);
    ~CarConfigWindow();

private:
    bool parseFile(const QString &fileName);
    bool parseIniFile(const QString &fileName);
    bool parseXlsxFile(const QString &fileName);
    bool calXlsxFileResult();
    bool parseVsysvarFile(const QString &fileName);
    bool parseCarconfigFile(const QString &fileName);
    void createConfigControls();
    void destoryConfigControls();

    void setSendStatus(bool running);
    quint8 getCCPConfigValue(quint32 ccp);
    void updateFrMsgSignal(const QString &frameName, const QList<QString> sigNames, const QVector<double> sigPhyValue);
    void sendStopCommand();

private slots:
    void onFxrChnNumChange(int num);
    void updateConfigValue();
    void onTimeOut();

    void on_loadBtn_clicked();

    void on_clearBtn_clicked();

    void on_startBtn_clicked();

    void on_stopBtn_clicked();

    void on_closeBtn_clicked();

private:
    Ui::CarConfigWindow *ui;
    QString m_lastDir;
    QMap<quint32, CarConfigItem*> m_configData;
    QMap<QString,QMap<quint32,QString>> m_configKind;
    QTimer *m_sendTimer;

    bool m_isXlsxFile;
    int m_blkId;
};

#endif // CARCONFIGWINDOW_H
