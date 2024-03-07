#ifndef PANELSIGNALFORM_H
#define PANELSIGNALFORM_H

#include <QFrame>
#include <QMenu>
#include <QEvent>

namespace Ui {
class PanelSignalForm;
}

enum SignalType{
  SignalContinuous,
  SignalDiscrete
};

struct SignalInfo
{
    quint32 m_msgId;//QString m_frameName;
    QString m_vname;
    QString m_sigName;
    QStringList m_valueList;
    QString m_unit;
    double m_minPhyValue;
    double m_maxPhyValue;
};

class PanelSignalForm : public QFrame
{
    Q_OBJECT
public:
    explicit PanelSignalForm(SignalType type, SignalInfo sigInfo, QWidget *parent = nullptr, QString currenRawValue = "", QString currenText = "");
    ~PanelSignalForm();

    quint32 msgId() {return m_signalInfo.m_msgId;}
    QString vName() {return m_signalInfo.m_vname;}
    QString sigName() {return m_signalInfo.m_sigName;}
    QString value() {return m_value;}
    QString customName();
    void setCustomName(const QString &name);

    void setCanMove(bool canMove);
    void setSelected(bool selected);

signals:
    void sigValueChanged(quint32 msgId,const QString &vName,const QString &sigName,const QString &sigValue);
    void needDelete(const QString &name);
    void selected(const QString &name);

protected:
    void contextMenuEvent(QContextMenuEvent* event) override;
    void mousePressEvent(QMouseEvent *event) override;

private:
    Ui::PanelSignalForm *ui;
    bool m_canMove = true;
    QMenu m_menu;
    QAction *m_deleteSelf = nullptr;
    QAction *m_renameAct = nullptr;
    QAction *m_uncheckAct = nullptr;
    SignalInfo m_signalInfo;
    QString m_value = "";

    static bool m_selected;

    void CreateContextMenu();
    void DoContext(QAction *selectedAction);
    void resize_to_content();
private slots:
    void SigValueChanged(const QString &value);
};

#endif // PANELSIGNALFORM_H
