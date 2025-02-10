#pragma once
#include"PanelWidgetBase.h"
#include <QWidget>
#include<lasaLog.h>
namespace Ui {
class Button;
}

class Button : public PanelWidgetBase
{
    Q_OBJECT
    Q_PROPERTY(int PressedValue READ getPressedValue WRITE setPressedValue)
    Q_PROPERTY(int ReleasedValue READ getReleasedValue WRITE setReleasedValue)
    Q_PROPERTY(QFont Font WRITE setFont READ getFont)
    Q_PROPERTY(QColor BackgroundColor WRITE setBackgroundColor READ getBackgroundColor)

public:
    explicit Button(QWidget *parent = nullptr);
    ~Button();
    void setText(const QString &text) override;
    void setTextColor(const QColor &color) override;
     void setBackgroundColor(const QColor &backgroundColor) override;
    void setTextFont(const QFont &font) override;
    QFont getFont();
    int getPressedValue() const
    {
        return m_pressedValue;
    }

    int getReleasedValue() const
    {
        return m_releasedValue;
    }
    QColor getBackgroundColor(){return m_buttonBackgroundColor;}
    virtual void loadCfg(const PAttriArray &attri) override;
    virtual void saveCfg(PAttriArray& attri) override;
    virtual void setRunningMode(bool mode) override;
    void setFont(const QFont &font);
    virtual void copyControl(PanelWidgetBase* control) override;


public slots:
    void setPressedValue(const int &pressedValue)
    {
        m_pressedValue = pressedValue;
    }

    void setReleasedValue(const int &releasedValue)
    {
        m_releasedValue = releasedValue;

        if(!m_sig.m_sigName.isEmpty())
        {
            auto network = AppSingleton<DataBaseManager>::instance().getDbcNetwork(m_sig.m_vname);
            if(!network) return;
            auto sig = network->findSignalByName(m_sig.m_sigName);
            if(!sig) return;
            auto phyvalue =  sig->rawToPhysicalValue(m_releasedValue);
            emit sigValueChanged(m_sig.m_msgId,m_sig.m_vname,m_sig.m_sigName,QString::number(phyvalue)) ;
        }
    }

private slots:
    void on_pushButton_pressed();
    void on_pushButton_released();

private:
    Ui::Button *ui;
    static int sm_widgetCount;
    int m_pressedValue=1;
    int m_releasedValue=0;
    QString m_releasedValuestr;
    QColor m_buttonBackgroundColor{Qt::white};
    virtual void updateAppearanceBySignal(const signalInfo &signal) override;
    void addPropToEditor( PanelPropertyEditorDialog *editor) override;
    virtual void customInstallFilter(bool install) override;
    virtual void decreaseModuleCount(const int &subtrahend) override;
    QMap<int, QString> ButtonMap;

protected:
    bool eventFilter(QObject* watched,QEvent* event) override;
    virtual void mouseMoveEvent(QMouseEvent *event) override;
};

