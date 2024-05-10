#ifndef WIDGET_H
#define WIDGET_H
#include"wizbus_message.h"
#include "wizbus_basic_c++.h"
#include"MsgEditorItem.h"
#include"SettingDialog.h"
#include"FrMsgsEditWidget.h"
#include"TableHorizontalHeader.h"
#include"FrTableHorizontalHeader.h"
#include <QWidget>
#include<QPointer>
#include<QList>
#include<QSpacerItem>

//#include<QVBoxLayout>

QT_BEGIN_NAMESPACE
namespace Ui {
class Widget;
}
QT_END_NAMESPACE

class Widget : public QWidget
{
    Q_OBJECT

public:
    Widget(QWidget *parent = nullptr);
    ~Widget();

private slots:
    void on_pushButton_connect_clicked(bool checked);
    void on_pushButton_send_clicked();
    void onRecvNewMsg(PRxMsg msgs);
    void on_pushButton_addNewItem_clicked();
    void on_comboBox_names_currentTextChanged(const QString &arg1);
    void on_pushButton_clearRecv_clicked();
    void on_pushButton_setting_clicked();
    void on_pushButton_rcevMsg_clicked();
    void on_pushButton_addFrMsg_clicked();

    void on_pushButton_sendFrMsgs_clicked();

    void on_comboBox_recvMode_currentTextChanged(const QString &arg1);

    void on_comboBox_filterMode_currentTextChanged(const QString &arg1);


    void on_pushButton_loadFrDb_clicked();

    void on_pushButton_stopSendFrMsg_clicked();

    void on_pushButton_sendLibMsg_clicked();

    void on_pushButton_stopSendLigMsg_clicked();

private:
    Ui::Widget *ui;
    QStringList m_boxNameList;
    QStringList m_canTypeList{"CAN STD","CAN FD"};
    QStringList m_dataLenght{"0","1","2","3","4","5","6","7"};
    WB_HANDLE m_handle;
    const char* mp_currentChName{nullptr};
    QList<MsgEditorItem*> m_msgEditorsList;
    QList<FrMsgEditor*> m_frMsgEditorList;
    QSpacerItem m_contaierV{20,40,QSizePolicy::Minimum,QSizePolicy::Expanding};
    QSpacerItem m_frContaierV{20,40,QSizePolicy::Minimum,QSizePolicy::Expanding};
    QPointer<SettingDialog> m_settingDialog{nullptr};
    QString m_lastPath = "./";
     //QPointer<FrMsgsEditWidget> m_frMsgsEditWidget{nullptr};
    QPointer<TableHorizontalHeader> m_canTableHeader{nullptr};
    QPointer<FrTableHorizontalHeader> m_frTableHeader{nullptr};
    void onAddChName2Box(const char* nameList);
    void bindCh2Handle(const QString &chName);
    void oniEgineStateChanged(bool enableed);
    void initMsgEditor();
    void initHandle();
    void onBusParaChanged(QString busName,int para);
    void initConnect();
    void setFilter(const QString &chName);

signals:
    void sigChNamesChanged(const QStringList &chNameList);

};
#endif // WIDGET_H
