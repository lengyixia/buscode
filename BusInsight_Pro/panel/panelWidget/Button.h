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


public slots:
    void setPressedValue(const int &pressedValue)
    {
        m_pressedValue = pressedValue;
    }

    void setReleasedValue(const int &releasedValue)
    {
        m_releasedValue = releasedValue;
    }

private slots:
    void on_pushButton_clicked();
    void on_pushButton_pressed();
    void on_pushButton_released();

private:
    Ui::Button *ui;
    static int sm_widgetCount;
    virtual void updateAppearanceBySignal(const signalInfo &signal) override;
    void addPropToEditor( PanelPropertyEditorDialog *editor) override;
    int m_pressedValue=1;
    int m_releasedValue=0;
    virtual void customInstallFilter(bool install) override;

protected:
    bool eventFilter(QObject* watched,QEvent* event) override;
};

