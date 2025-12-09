#pragma once
#include"PanelWidgetBase.h"
#include <QWidget>
#include<QComboBox>
#include"lasaLog.h"
#include<QMap>
#include<QStringList>
namespace Ui {
class ComboBox;
}

class ComboBox : public PanelWidgetBase
{
    Q_OBJECT
public:
    explicit ComboBox(QWidget *parent = nullptr);
    void setText(const QString &text) override;
    void setTextColor(const QColor &color) override;
    void setTextFont(const QFont &font) override;
    ~ComboBox();
    virtual void copyControl(PanelWidgetBase* control) override;
    void setSomeipvalue(const double val) override;

private:
    Ui::ComboBox *ui;
    static int cm_widgetCount;
    void addPropToEditor(PanelPropertyEditorDialog *editor) override;
    virtual void updateAppearanceBySignal(const signalInfo &signal) override;
    virtual void updateAppearanceBySysVar() override;
    virtual void decreaseModuleCount(const int &subtrahend) override;
    void setInputValue(const unsigned long long rawvalue) override;
    QStringList maplist;
    QStringList number;
    QStringList str;
    // key:str value:int
    QMap<QString, QString> gearMap;
    QMap<QString,double> m_enumMap;
private slots:
    void onComboBoxTextChanged();
};

