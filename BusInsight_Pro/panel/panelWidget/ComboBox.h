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
//    virtual void loadCfg(const PAttriArray &attri) override;
//    virtual void saveCfg(PAttriArray& attri) override;
    ~ComboBox();
    virtual void copyControl(PanelWidgetBase* control) override;


private:
    Ui::ComboBox *ui;
    static int cm_widgetCount;
    void addPropToEditor(PanelPropertyEditorDialog *editor) override;
    virtual void updateAppearanceBySignal(const signalInfo &signal) override;
    virtual void decreaseModuleCount(const int &subtrahend) override;
    QStringList maplist;
    QStringList number;
    QStringList str;
    QMap<QString, QString> gearMap;
private slots:
    void onComboBoxTextChanged();
};

