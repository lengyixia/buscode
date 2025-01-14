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
//    Q_PROPERTY(int DisplayOnly READ getdisplayValue WRITE setdisplayValue MEMBER m_displayValue)
    Q_PROPERTY(int NumberSetting READ getnumber WRITE setnumber MEMBER m_number)
//    Q_PROPERTY(QStringList RadioButtonValue READ getvalue WRITE setvalue MEMBER m_value)
public:
    explicit RadioButton(QWidget *parent = nullptr);
    void setText(const QString &text) override;
    void setTextColor(const QColor &color) override;
    void setTextFont(const QFont &font) override;

//    int getdisplayValue() const
//    {
//        return m_displayValue;
//    }
    int getNumChange()const{return numChange;}

//    void setdisplayValue(const int &displayValue)
//    {
//        m_displayValue=displayValue;
//        sabug<<displayValue;
//        DisPlay(!displayValue);
//    }

    int getnumber() const
    {
        return m_number;
    }

    void setnumber(const int &number)
    {
        numChange=number-m_number;
        m_number=number;
        btAdded=SetRadio(number);
    }
    QList<QRadioButton*> getAddedBt()const{return btAdded;}
    virtual void loadCfg(const PAttriArray &attri) override;
    virtual void saveCfg(PAttriArray& attri) override;

    QList<QRadioButton*> m_radioButtons; // 存储所有创建的QRadioButton指针
    void setRValue(int index,const QString& value);
    ~RadioButton();

private:
    Ui::RadioButton *ui;
    void addPropToEditor(PanelPropertyEditorDialog *editor) override;
    virtual void updateAppearanceBySignal(const signalInfo &signal) override;
    static int sm_widgetCount;
//    int m_displayValue;
    int m_number=1;
    int numChange=0;
    int m_type;
    QStringList number;
    QStringList m_analog;
    QStringList m_value;
    QButtonGroup *m_buttonGroup;
    QList<QRadioButton*> btAdded;
    QMap<QString,QString> RadioMap;
    QMap<QString,QString> reRadioMap;
    virtual void customInstallFilter(bool install) override;
    virtual void decreaseModuleCount(const int &subtrahend) override;
private slots:
//    void DisPlay(const int &displayValue);
    QList<QRadioButton *> SetRadio(const int &number);
protected:
    bool eventFilter(QObject* watched,QEvent* event) override;
};

