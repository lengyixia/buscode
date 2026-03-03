#ifndef MESSAGESETTINGS_H
#define MESSAGESETTINGS_H

#include <QDialog>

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

    void on_tb_messageSetting_clicked();

    void on_tb_deleteMessage_clicked();

private:
    Ui::MessageSettings *ui;
};

#endif // MESSAGESETTINGS_H
