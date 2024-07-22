#include "cane2e.h"
#include "ui_cane2e.h"
#include "projectobject.h"

#include "wizbus_basic.h"
#include "wizbus_devsetting.h"
#include "periodicmsgreceiver.h"

//sdk测试会经常用这个类做测试（jyq）
CanE2e::CanE2e(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::CanE2e)
{
    ui->setupUi(this);
    this->setWindowTitle(tr("E2E Settings"));
    ui->radioButton->setChecked(true);
    setWindowFlags(windowFlags() | Qt::Drawer);

//    connect(&AppSingleton<PeriodicMsgReceiver>::instance(),&PeriodicMsgReceiver::readyRead,this,&CanE2e::onDataFrameReadyRead);
    ui->pushButton->hide();
}

CanE2e::~CanE2e()
{
    delete ui;
}

void CanE2e::updateLineEditValue(QLineEdit *lineEdit, quint16 value)
{
    QString hexValue = QString("0x%1").arg(value, 4, 16, QChar('0'));
    lineEdit->setText(hexValue);
}

void CanE2e::on_buttonBox_accepted()
{
    QString polyStr = ui->polyLineEdit->text();
    QString initStr = ui->initLineEdit->text();
    QString xoroutStr = ui->xoroutLineEdit->text();

    quint16 poly = 0x1021;
    quint16 init = 0xFFFF;
    quint16 xorout = 0x0000;

    QRegularExpression re("^(0x)?[0-9A-Fa-f]{1,4}$");
    if(re.match(polyStr).hasMatch()) poly = polyStr.toUShort(nullptr,16);
    if(re.match(initStr).hasMatch()) init = initStr.toUShort(nullptr,16);
    if(re.match(xoroutStr).hasMatch()) xorout = xoroutStr.toUShort(nullptr,16);

    updateLineEditValue(ui->polyLineEdit, poly);
    updateLineEditValue(ui->initLineEdit, init);
    updateLineEditValue(ui->xoroutLineEdit, xorout);

    AppSingleton<ProjectObject>::instance().e2ePram.poly = poly;
    AppSingleton<ProjectObject>::instance().e2ePram.init = init;
    AppSingleton<ProjectObject>::instance().e2ePram.xorout = xorout;
    AppSingleton<ProjectObject>::instance().e2ePram.Endian = ui->radioButton->isChecked()? 1:2;
}

void CanE2e::onDataFrameReadyRead(const std::vector<std::shared_ptr<BusDataFrame> > &dataframes)
{
    //创建blf文件
    int ret;
    if(isfile){
        wb_int8_t fibexPath[] = "E:/test/test.blf";

        ret = wbCreatBlfLog(fibexPath,&m_blf);
        qDebug() << __FILE__ << __FUNCTION__ << __LINE__ << "wbCreatBlfLog ret :"<< ret;
        isfile = false;
    }

    if(!m_blf) return;
    for(const auto &frame : dataframes)
    {
//        ret = wbWriteBlfLog(m_blf,frame->rxMsg.get(),1);
//        ret = wbWriteBlfLogEs(m_blf,frame->rxMsg.get()->m_Id.msgid,
//                                    frame->rxMsg.get()->data,
//                                    frame->rxMsg.get()->dataLeng,
//                                    frame->rxMsg.get()->m_timestamp.alltime,
//                                    frame->rxMsg.get()->isTx,
//                                    frame->rxMsg.get()->option.CanOption.option,
//                                    0,1);
        qDebug() << __FILE__ << __FUNCTION__ << __LINE__ << ret << PROTOCOL::BusCAN;;
    }
}


void CanE2e::on_pushButton_clicked()
{
    qDebug() << __FILE__ << __FUNCTION__ << __LINE__ << "test";
//    if (m_blf)
//    {
//        int ret = wbCloseBlfLog(m_blf);
//        m_blf = nullptr;
//        qDebug() << __FILE__ << __FUNCTION__ << __LINE__ << ret;
//    }

    //2001:DB8::8:800:200C:417A
    //CDCD:910A:2222:5498:8475:1111:3900:2020
    //1030::C9B4:FF12:48AA:1A2B
    //2000:0:0:0:0:0:0:1
    //2001:DB8:2de::e13
    //2001:0DB8:02de::0e13
//    QString ipTest = "2001:0DB8:02de::0e13";
//    char testedIp[100];
//    char mask;
//    strncpy(testedIp, qPrintable(ipTest), sizeof(testedIp));
//    int ret = wbSetTestedDeviceIPV6Ip("ETH1",testedIp,1);

//    int ret = wbGetTestedDeviceIPV6Ip("ETH1",testedIp,100,&mask);

}
