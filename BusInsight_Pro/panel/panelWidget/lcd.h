#pragma once

#include <QWidget>
#include "PanelWidgetBase.h"
namespace Ui {
class Lcd;
}

class Lcd : public PanelWidgetBase
{
    Q_OBJECT
    //    Q_PROPERTY(int Digit READ getdigit WRITE setdigit MEMBER m_digitnumber)
    Q_PROPERTY(int Effectivedecimalplaces READ getDecimal WRITE setDecimal MEMBER m_decimalPlace)
public:
    explicit Lcd(QWidget *parent = nullptr);
    void setText(const QString &text) override;
    void setTextColor(const QColor &color) override;
    void setTextFont(const QFont &font) override;
    ~Lcd();
    //    int getdigit() const
    //    {
    //        return m_digitnumber;
    //    }


    //    void setdigit(int digitnumber)
    //    {
    //        m_digitnumber = digitnumber;
    //        pictureshow(m_digitnumber);

    //    }

    int getDecimal() const
    {
        return m_decimalPlace;
    }

    void setDecimal(const int &place)
    {
        m_decimalPlace=place;
        numbershow(place);
    }
    virtual void copyControl(PanelWidgetBase* control) override;


private:
    Ui::Lcd *ui;
    void addPropToEditor(PanelPropertyEditorDialog *editor) override;
    virtual void updateAppearanceBySignal(const signalInfo &signal) override;
    static int sm_widgetCount;
    int m_decimalPlace=4;
    QString m_un;
    double m_pi;
    void setvalue(const SigValueInfo& value) override;
    virtual void decreaseModuleCount(const int &subtrahend) override;
    //    int m_digitnumber=5;
private slots:
    void numbershow(const int &place);
};

