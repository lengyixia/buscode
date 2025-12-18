#ifndef INSTANCEWIDGET_H
#define INSTANCEWIDGET_H

#include <QWidget>

namespace Ui {
class InstanceWidget;
}

struct DiagnoseInfo
{
    int channel;
    QString txTime;
    QByteArray service;
    QByteArray serviceData;
    QString endTime;
    QString ret;
    QByteArray rxData;
};
Q_DECLARE_METATYPE(DiagnoseInfo)
class InstanceWidget : public QWidget
{
    Q_OBJECT

public:
    explicit InstanceWidget(QWidget *parent = nullptr);
    explicit InstanceWidget(const QString& ip,QWidget *parent = nullptr);
    ~InstanceWidget();
    qint64 getInsNumber()const{return instance;}
    void start();
    void stop();
signals:
    void diagnoseResult(const DiagnoseInfo& info);
    void singalEnableTeseterprenset(bool);
private slots:
    void on_pushButton_2_clicked();
    void on_pushButton_4_clicked();

    void on_pushButton_5_clicked();

    void on_pushButton_clicked();
    void setEnalbleTeseterprenset(bool);

private:
    Ui::InstanceWidget *ui;
    qint64 instance;
    void runTest();
    bool running=false;
    int sendDiag(int service,const QByteArray& sdata);
    QThread* thread=nullptr;
    QTimer* testpresnetTimer=nullptr;

};

#endif // INSTANCEWIDGET_H
