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
    explicit PanelSignalForm(SignalType type, SignalInfo sigInfo, PanelDialog *panel, QWidget *parent = nullptr, QString comment = "", QString currenRawValue = "", QString currenText = "");
    ~PanelSignalForm();

    QString frameName() {return m_signalInfo.m_frameName;}
    QString sigName() {return m_signalInfo.m_sigName;}
    QString comment() {return m_comment;}
    QString value() {return m_value;}

    void setCanMove(bool canMove);

signals:
    void sigValueChanged(QString frameName, QString sigName, QString value);

protected:
//    bool eventFilter(QObject *watched, QEvent *event) override;  //no need drag
    void contextMenuEvent(QContextMenuEvent* event) override;

private:
    Ui::PanelSignalForm *ui;
    bool m_canMove = true;
    QMenu m_menu;
    QAction *m_deleteSelf = nullptr;
    PanelDialog *m_panel;
    SignalInfo m_signalInfo;
    QString m_comment = "";
    QString m_value = "";

    void CreateContextMenu();
    void DoContext(QAction *selectedAction);
    void resize_to_content();
private slots:
    void SigValueChanged(QString value);
};

class PanelCustomEvent: public QEvent
{
public:
    void *data;
    PanelCustomEvent(QEvent::Type t): QEvent(t) {}
    ~PanelCustomEvent() {data = NULL;}
};
#endif // PANELSIGNALFORM_H
