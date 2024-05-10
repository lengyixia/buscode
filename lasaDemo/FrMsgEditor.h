#pragma once

#include <QWidget>

namespace Ui {
class FrMsgEditor;
}

class FrMsgEditor : public QWidget
{
    Q_OBJECT

public:
    explicit FrMsgEditor(const QStringList& chNameList,QWidget *parent = nullptr);
    ~FrMsgEditor();
    bool getEnableMsg() const;
    QString getChName() const;
    quint32 getMsgID() const;
    quint32 getOffset() const;
    quint32 getRepetition() const;
    QByteArray getData() const;
public slots:
    void onFrChNameChanged(const QStringList& chNameList);

private:
    Ui::FrMsgEditor *ui;
};
