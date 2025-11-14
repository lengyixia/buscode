#ifndef DIALOGMSGSENDER_H
#define DIALOGMSGSENDER_H

#include <QDialog>

namespace Ui {
class MsgSenderDialog;
}

class QListWidgetItem;
class Project;

class MsgSenderDialog : public QDialog
{
    Q_OBJECT

public:
    explicit MsgSenderDialog(QWidget *parent = 0);
    ~MsgSenderDialog();

signals:
    void recvDevResponse(const QByteArray &ba);

protected:
    void showEvent(QShowEvent *) override;
	
private slots:
//    void on_msgsend_clicked();
//    void on_msgclear_clicked();
//    void comboBox_returnPressed();
//    void on_msgloadfile_clicked();
//    void on_listWidget_itemDoubleClicked(QListWidgetItem *item);
//    void on_msgsendfile_clicked();
//    void recshowdata(QByteArray m_rdata);

//    void handleCmdResponse5(wb_uint8_t *datalen,wb_uint16_t dll);
    void onRecvDevResponse(const QByteArray &ba);

    void on_refreshBtn_clicked();
    void on_sendBtn_clicked();
    void on_loadFileBtn_clicked();
    void on_autoRunBtn_clicked();
    void on_clearBtn_clicked();
    void on_devNamesCb_currentTextChanged(const QString &arg1);

private:
    void devRawDataCb(const quint8 *data, quint16 len);
    //void sendHexStrCmd(const QString &hexStr);
    
    Ui::MsgSenderDialog *ui;
};

#endif // DIALOGMSGSENDER_H
