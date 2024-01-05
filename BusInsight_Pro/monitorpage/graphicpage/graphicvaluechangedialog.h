#ifndef GRAPHICVALUECHANGEDIALOG_H
#define GRAPHICVALUECHANGEDIALOG_H

#include <QDialog>
#include "graphicpage.h"

namespace Ui {
class GraphicValueChangeDialog;
}
enum widgetType {
    LineEdit,
    Combobox,
    CheckBox
};

class GraphicWindow;

class GraphicValueChangeDialog : public QDialog
{
    Q_OBJECT

public:
    explicit GraphicValueChangeDialog(SignalValueChangeAttri &sigValChangeAttri,/* IProject *pro,*/ QColor color, QWidget *parent = nullptr);
    Ui::GraphicValueChangeDialog *ui;
    ~GraphicValueChangeDialog();

public:
//    static QSharedPointer<XFrameData> updateDBCSendFrames();
//    static QSharedPointer<XFrameData> m_changedFrm;

    bool eventFilter(QObject *obj, QEvent *event);
    void updata();
    QString searchIN(int);
signals:

private slots:
    void valueCommitTrigger();

private:
     QComboBox *m_cmb;
     QCheckBox *m_chk;
     QLineEdit *m_edit;
     widgetType m_widgetType;
     SignalValueChangeAttri m_sigValChangeAttri;
//     IProject *m_pro;
     QString m_value;
     void SigValueChanged(SignalValueChangeAttri &sigValChaAttri, QString value);

};


#endif // GRAPHICVALUECHANGEDIALOG_H
