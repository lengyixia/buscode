#ifndef DIALOGMSGSENDER_H
#define DIALOGMSGSENDER_H
/// @date: 2023.08.30 change by name
/// @brief:
#include <QDialog>
#include "wizbus_types.h"

namespace Ui {
class MsgSenderDialog;
}

class QListWidgetItem;
class Project;

class MsgSenderDialog : public QDialog
{
    Q_OBJECT

public:
    explicit MsgSenderDialog(/*Project *p,*/ QWidget *parent = 0);
    ~MsgSenderDialog();
    QString m_curname = "";

signals:
	void sendMsgRaw(const QByteArray &);
    void senddata(QByteArray m_rdata);
    void emitQMessageBox(QString _title,QString _text);



public slots:
//	void handleCmdResponse(const QByteArray &);

	
private slots:
//    void on_m_pbSendCmd_clicked();
//    void on_m_pbSendMsg_clicked();
//    void on_m_pbClear_clicked();
//    void msgRaw_returnPressed();
//    void on_m_pbLoad_clicked();
//    void on_m_lwMsgFile_itemDoubleClicked(QListWidgetItem *item);
//    void on_pbSendFile_clicked();

    void on_msgsend_clicked();
    void on_msgclear_clicked();
    void comboBox_returnPressed();
    void on_msgloadfile_clicked();
    void on_listWidget_itemDoubleClicked(QListWidgetItem *item);
    void on_msgsendfile_clicked();
    void recshowdata(QByteArray m_rdata);

    void handleCmdResponse5(wb_uint8_t *datalen,wb_uint16_t dll);

private:
    void sendHexStrCmd(const QString &hexStr);
    
    Ui::MsgSenderDialog *ui;
	Project *pro;
	bool m_isQueryResponseTimeout;
};

#endif // DIALOGMSGSENDER_H
