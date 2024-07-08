#pragma once
#include"PanelWidgetBase.h"
#include <QWidget>
#include"lasaLog.h"

namespace Ui {
class CheckBox;
}

class CheckBox : public PanelWidgetBase
{
    Q_OBJECT
   // Q_PROPERTY(QString Textname READ getTextname WRITE setTextname MEMBER m_textname)
    Q_PROPERTY(int DisplayOnly READ getdisplayValue WRITE setdisplayValue MEMBER m_displayValue)
    Q_PROPERTY(int CheckedValue READ getcheckedValue WRITE setcheckedValue)
    Q_PROPERTY(int UnCheckedValue READ getuncheckedValue WRITE setuncheckedValue)
public:
    explicit CheckBox(QWidget *parent = nullptr);
    void setText(const QString &text) override;


//    QString getTextname() const
//    {
//        return m_textname;
//    }
//    void setTextname(const QString &textname)
//    {
//        m_textname=textname;
//        Textnameshow(textname);
//    }

    int getdisplayValue() const
    {
        return m_displayValue;
    }

    void setdisplayValue(const int &displayValue)
    {
        m_displayValue=displayValue;
        sabug<<displayValue;
        DisPlay(displayValue);
    }


    int getcheckedValue() const
    {
        return m_checkedValue;
    }

    void setcheckedValue(const int &checkedValue)
    {
        m_checkedValue=checkedValue;
        sabug<<checkedValue;
    }

    int getuncheckedValue() const
    {
        return m_uncheckedValue;
    }

    void setuncheckedValue(const int &uncheckedValue)
    {
        m_uncheckedValue=uncheckedValue;
        sabug<<uncheckedValue;
    }
    virtual void loadCfg(const PAttriArray &attri) override;
    virtual void saveCfg(PAttriArray& attri) override;

    ~CheckBox();


private:
    Ui::CheckBox *ui;
    void addPropToEditor(PanelPropertyEditorDialog *editor) override;
    static int sm_widgetCount;
    QString m_textname;
    int m_checkedValue;
    int m_uncheckedValue;
    int m_displayValue;
private slots:
    void DisPlay(const int &displayValue);
    void Textnameshow(const QString &textname);
    void CheckBoxState(int);
};


