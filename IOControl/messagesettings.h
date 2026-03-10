#ifndef MESSAGESETTINGS_H
#define MESSAGESETTINGS_H

#include <QDialog>
#include <QList>
#include "configframe.h"

class ConfigFrameModel;
namespace Ui {
class MessageSettings;
}

class MessageSettings : public QDialog
{
    Q_OBJECT

public:
    explicit MessageSettings(QWidget *parent = nullptr);
    ~MessageSettings();

private slots:

    void on_tb_addMessage_clicked();

    void on_tb_deleteMessage_clicked();

    void on_tableView_doubleClicked(const QModelIndex &index);

    void on_pb_apply_clicked();

    void on_pb_cancel_clicked();

private:
    Ui::MessageSettings *ui;
    QList<ConfigFrame*> m_frameList;
    ConfigFrameModel *p_model = nullptr;
    void initModel();
    void queryDeviceInfo();
};

#endif // MESSAGESETTINGS_H
