#pragma once
#include <QWidget>
#include<QLineEdit>
#include"MyType.h"

namespace Ui {
class MsgEditorItem;
}

class MsgEditorItem : public QWidget
{
    Q_OBJECT

public:
    explicit MsgEditorItem(const QStringList& chNameList,QWidget *parent = nullptr);
    ~MsgEditorItem();
    MessageType getMessage() const;
    quint8 getMsgName() const;
    quint8 getMsgID() const;
    QString getChName() const;
    QString getCanType() const;
    bool getEnableBrs() const;
    int getDataLen() const;
    bool getEnableMsg() const;
    QByteArray getData();

public slots:
    void onChNameChanged(const QStringList& chNameList);

private slots:
    void on_comboBox_dataLen_currentTextChanged(const QString &arg1);

    void on_comboBox_dataLen_currentIndexChanged(int index);

    void on_comboBox_canType_currentTextChanged(const QString &arg1);

    void on_comboBox_chNames_currentTextChanged(const QString &arg1);

private:
    Ui::MsgEditorItem *ui;
    inline void onSetDataLen(QStack<QLineEdit*> &lineEditStack,int hideNum);
};
