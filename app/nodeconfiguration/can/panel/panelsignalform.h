#ifndef PANELSIGNALFORM_H
#define PANELSIGNALFORM_H

#include <QFrame>
#include <QMenu>
#include <QEvent>

#include "paneldialog.h"

namespace Ui {
class PanelSignalForm;
}

enum SignalType{
  SignalContinuous,
  SignalDiscrete
};

class PanelSignalForm : public QFrame
{
    Q_OBJECT

public:
    explicit PanelSignalForm(SignalType type, SignalInfo sigInfo, QWidget *parent = nullptr, QString comment = "", QString currenRawValue = "", QString currenText = "");
    ~PanelSignalForm();

    quint32 msgId() {return m_signalInfo.m_msgId;}
    QString sigName() {return m_signalInfo.m_sigName;}
    QString comment() {return m_comment;}
    QString value() {return m_value;}

    void setCanMove(bool canMove);

signals:
    void sigValueChanged(quint32 msgId, QString sigName, QString value);
    void needDelete(const QString &name);

protected:
//    bool eventFilter(QObject *watched, QEvent *event) override;  //no need drag
    void contextMenuEvent(QContextMenuEvent* event) override;

private:
    Ui::PanelSignalForm *ui;
    bool m_canMove = true;
    QMenu m_menu;
    QAction *m_deleteSelf = nullptr;
    SignalInfo m_signalInfo;
    QString m_comment = "";
    QString m_value = "";

    void CreateContextMenu();
    void DoContext(QAction *selectedAction);
    void resize_to_content();
private slots:
//    void SigValueChanged(QString value);
};

#endif // PANELSIGNALFORM_H
