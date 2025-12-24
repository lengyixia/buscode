#pragma once
#include"PanelWidgetBase.h"
#include <QWidget>
#include"lasaLog.h"
#include<QButtonGroup>
#include<QRadioButton>
#include<QVBoxLayout>
namespace Ui {
class RadioButton;
}

class RadioButton : public PanelWidgetBase
{
    Q_OBJECT
    Q_PROPERTY(int value READ getButtonValue WRITE setButtonValue MEMBER m_value)
public:
    explicit RadioButton(QWidget *parent = nullptr);
    void setText(const QString &text) override;
    void setTextColor(const QColor &color) override;
    void setTextFont(const QFont &font) override;
    int getCurValue() { return m_value; }
    void resetButtonStatus();
    void setButtonStatus();
    bool getButtonStatus();
    int getNumChange()const{return numChange;}

    int getButtonValue() const
    {
        return m_value;
    }

    void setButtonValue(const int& value)
    {
        m_value = value;
    }
    QList<QRadioButton*> getAddedBt()const{return btAdded;}
    virtual void loadCfg(const PAttriArray &attri) override;
    virtual void saveCfg(PAttriArray& attri) override;

    QList<QRadioButton*> m_radioButtons; // 存储所有创建的QRadioButton指针
    void setRValue(int index,const QString& value);
    ~RadioButton();
    virtual void copyControl(PanelWidgetBase* control) override;
    virtual void customInstallFilter(bool install) override;
    void setInputValue(const unsigned long long rawvalue) override;

private:
    Ui::RadioButton *ui;
    void addPropToEditor(PanelPropertyEditorDialog *editor) override;
    virtual void updateAppearanceBySignal(const signalInfo &signal) override;
    virtual void updateAppearanceBySysVar() override;
    static int sm_widgetCount;
    int numChange=0;
    int m_type;
    QStringList number;
    QStringList m_analog;
    int m_value = 0;
    QList<QRadioButton*> btAdded;
    QMap<QString,QString> RadioMap;
    QMap<QString,QString> reRadioMap;
    virtual void decreaseModuleCount(const int &subtrahend) override;
private slots:
protected:
    bool eventFilter(QObject* watched,QEvent* event) override;
};

