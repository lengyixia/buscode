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
    Q_PROPERTY(QFont Font WRITE setFont)
    Q_PROPERTY(QColor BackgroundColor WRITE setBackgroundColor)

public:
    explicit Button(QWidget *parent = nullptr);
    ~Button();
    void setText(const QString &text) override;
    void setTextColor(const QColor &color) override;

    int getPressedValue() const
    {
        return m_pressedValue;
    }

    int getReleasedValue() const
    {
        return m_releasedValue;
    }
    virtual void loadCfg(const PAttriArray &attri) override;
    virtual void saveCfg(PAttriArray& attri) override;
    virtual void setRunningMode(bool mode) override;
    void setFont(const QFont &font);
    void setBackgroundColor(const QColor &backgroundColor);


public slots:
    void setPressedValue(const int &pressedValue)
    {
        qDebug()<<"pressedValue:"<<pressedValue;
        m_pressedValue = pressedValue;
    }

    void setReleasedValue(const int &releasedValue)
    {
        qDebug()<<"releasedValue:"<<releasedValue;
        m_releasedValue = releasedValue;
    }

private slots:
    void on_pushButton_pressed();
    void on_pushButton_released();

private:
    Ui::Button *ui;
    static int sm_widgetCount;
    int m_pressedValue=1;
    int m_releasedValue=0;
    QColor m_buttonBackgroundColor=QColor(Qt::white);
    virtual void updateAppearanceBySignal(const signalInfo &signal) override;
    void addPropToEditor( PanelPropertyEditorDialog *editor) override;
    virtual void customInstallFilter(bool install) override;
    virtual void decreaseModuleCount(const int &subtrahend) override;

protected:
    bool eventFilter(QObject* watched,QEvent* event) override;
};

