#include "udstestdialog.h"
#include "ui_udstestdialog.h"
#include "prot_iso15765.h"

UdsTestDialog::UdsTestDialog(IProject *p, QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::UdsTestDialog)
    , m_pro(p)
{
    ui->setupUi(this);
    m_tplayer = new ISO15765(m_pro, 0, this);
    m_udsClient = new UDSClient(m_tplayer, this);

    connect(m_udsClient, &UDSClient::negativePendingReceived, this, [&](const QByteArray &adu){
        ui->plainTextEdit->appendPlainText(adu.toHex(' ').constData());
    });
}

UdsTestDialog::~UdsTestDialog()
{
    delete ui;
}

void UdsTestDialog::on_pbConfig_clicked()
{
    //ui->leTxFCID->text().toUInt(NULL, 16);
    //m_tplayer->configureOptions(0x07E8, 0x07E8, 0x07E0);
    m_tplayer->initilaize();
}

void UdsTestDialog::on_pbSend_clicked()
{
    QByteArray request = QByteArray::fromHex(ui->leTxData->text().simplified().replace(" ", "").toLatin1());
    QByteArray response;

    int ret = m_udsClient->request(0x07E0, request, response);
    ui->plainTextEdit->appendPlainText(response.toHex(' ').constData());

    m_udsClient->sendTestPresent(0x07E0);
}
