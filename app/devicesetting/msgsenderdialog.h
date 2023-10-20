#ifndef DIALOGMSGSENDER_H
#define DIALOGMSGSENDER_H
/// @date: 2023.08.30 change by name
/// @brief:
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
    explicit MsgSenderDialog(Project *p, QWidget *parent = 0);
    ~MsgSenderDialog();

signals:
	void sendMsgRaw(const QByteArray &);

public slots:
	void handleCmdResponse(const QByteArray &);
	
private slots:
    void on_m_pbSendCmd_clicked();
    void on_m_pbSendMsg_clicked();
    void on_m_pbClear_clicked();
    void msgRaw_returnPressed();
    void on_m_pbLoad_clicked();
    void on_m_lwMsgFile_itemDoubleClicked(QListWidgetItem *item);
    void on_pbSendFile_clicked();

private:
    void sendHexStrCmd(const QString &hexStr);
    
    Ui::MsgSenderDialog *ui;
	Project *pro;
	bool m_isQueryResponseTimeout;
};

#endif // DIALOGMSGSENDER_H
