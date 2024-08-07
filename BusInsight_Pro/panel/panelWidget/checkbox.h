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
    //    Q_PROPERTY(int DisplayOnly READ getdisplayValue WRITE setdisplayValue MEMBER m_displayValue)
    Q_PROPERTY(int CheckedValue READ getcheckedValue WRITE setcheckedValue)
    Q_PROPERTY(int UnCheckedValue READ getuncheckedValue WRITE setuncheckedValue)
public:
    explicit CheckBox(QWidget *parent = nullptr);
    void setText(const QString &text) override;
    void setTextColor(const QColor &color) override;

    //    int getdisplayValue() const
    //    {
    //        return m_displayValue;
    //    }

    //    void setdisplayValue(const int &displayValue)
    //    {
    //        m_displayValue=displayValue;
    //        sabug<<displayValue;
    //        DisPlay(!displayValue);
    //    }


    int getcheckedValue() const
    {
        return m_checkedValue;
    }

    void setcheckedValue(const int &checkedValue)
    {
        m_checkedValue=checkedValue;
        if (!m_sig.m_sigName.isEmpty())
        {
            QString valueStr = QString::number(m_checkedValue, 10);
            emit sigValueChanged(m_sig.m_msgId, m_sig.m_vname, m_sig.m_sigName, valueStr);
        }
        sabug<<checkedValue;
    }

    int getuncheckedValue() const
    {
        return m_uncheckedValue;
    }

    void setuncheckedValue(const int &uncheckedValue)
    {
        m_uncheckedValue=uncheckedValue;
        if (!m_sig.m_sigName.isEmpty())
        {
            QString valueStr = QString::number(m_uncheckedValue, 10);
            emit sigValueChanged(m_sig.m_msgId, m_sig.m_vname, m_sig.m_sigName, valueStr);
        }
        sabug<<uncheckedValue;
    }
    virtual void loadCfg(const PAttriArray &attri) override;
    virtual void saveCfg(PAttriArray& attri) override;

    ~CheckBox();


private:
    Ui::CheckBox *ui;
    void addPropToEditor(PanelPropertyEditorDialog *editor) override;
    virtual void updateAppearanceBySignal(const signalInfo &signal) override;
    virtual void customInstallFilter(bool install) override;
     virtual void decreaseModuleCount(const int &subtrahend) override;
    static int sm_widgetCount;
    QString m_textname;
    int m_checkedValue=0;
    int m_uncheckedValue=0;
    int m_type;
    QStringList m_map;
    QMap<int, QString> CheckMap;
    //    int m_displayValue=false;
private slots:
    //    void DisPlay(const int &displayValue);
    //    void Textnameshow(const QString &textname);
    void CheckBoxState(int);

protected:
    bool eventFilter(QObject* watched,QEvent* event) override;
};


