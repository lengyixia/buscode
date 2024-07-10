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
    Q_PROPERTY(int DisplayOnly READ getdisplayValue WRITE setdisplayValue MEMBER m_displayValue)
    Q_PROPERTY(int NumberSetting READ getnumber WRITE setnumber MEMBER m_number)
    Q_PROPERTY(QStringList RadioButtonValue READ getvalue WRITE setvalue MEMBER m_value)
public:
    explicit RadioButton(QWidget *parent = nullptr);
    void setText(const QString &text) override;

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

    int getnumber() const
    {
        return m_number;
    }

    void setnumber(const int &number)
    {
        m_number=number;
        sabug<<number;
        SetRadio(number);
    }

    QStringList getvalue() const
    {
        return m_value;
    }

    void setvalue(const QStringList &value)
    {
        m_value=value;
        sabug<<value;
    }

    void setRValue(int index,const QString& value);
    ~RadioButton();

protected:
    void mousePressEvent(QMouseEvent *event) override;
private:
    Ui::RadioButton *ui;
    void addPropToEditor(PanelPropertyEditorDialog *editor) override;
    static int sm_widgetCount;
    int m_displayValue;
    int m_number=1;
    QStringList m_value;
    QButtonGroup *m_buttonGroup;
    QList<QRadioButton*> m_radioButtons; // 存储所有创建的QRadioButton指针
private slots:
    void DisPlay(const int &displayValue);
    void SetRadio(const int &number);
};

