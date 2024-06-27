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
    Q_PROPERTY(int DecimalPlace READ getDecimalPlace WRITE setDecimalPlace MEMBER m_decimalPlace)
public:
    explicit Lcd(QWidget *parent = nullptr);
    void setText(const QString &text) override;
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

    int getDecimalPlace() const
    {
        return m_decimalPlace;
    }

    void setDecimalPlace(const int &place)
    {
        m_decimalPlace=place;
        numbershow(place);
    }


protected:
    void mousePressEvent(QMouseEvent *event) override;
private:
    Ui::Lcd *ui;
    void addPropToEditor(PanelPropertyEditorDialog *editor) override;
    static int sm_widgetCount;
    int m_decimalPlace=8;
    double m_pi=3.1415926;
//    int m_digitnumber=5;
private slots:
    void numbershow(const int &place);
};

