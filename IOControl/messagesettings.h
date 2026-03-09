#ifndef MESSAGESETTINGS_H
#define MESSAGESETTINGS_H

#include <QDialog>
#include <QList>
#include "configframe.h"
namespace Ui {
class MessageSettings;
}

class MessageSettings : public QDialog
{
    Q_OBJECT

public:
    explicit MessageSettings(QWidget *parent = nullptr);
    ~MessageSettings();
    void resizeEvent(QResizeEvent *event) override;

private slots:

    void on_tb_addMessage_clicked();

    void on_tb_deleteMessage_clicked();

    void on_tableView_doubleClicked(const QModelIndex &index);

private:
    Ui::MessageSettings *ui;
    QList<ConfigFrame*> m_frameList;
    void initModel();
};

#endif // MESSAGESETTINGS_H
