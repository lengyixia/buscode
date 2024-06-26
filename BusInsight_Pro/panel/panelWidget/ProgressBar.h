#pragma once
#include"panel/PanelPropertyEditorDialog.h"
#include"panel/panelWidget/PanelWidgetBase.h"
#include<QWidget>
#include<QPointer>

namespace Ui {
class ProgressBar;
}

class ProgressBar : public PanelWidgetBase
{
    Q_OBJECT
    Q_PROPERTY(int ValuePos READ getValuePos WRITE setValuePos)
    Q_PROPERTY(int Orientation READ getOrientation WRITE setOrientation)
    Q_PROPERTY(int DecimalPlace READ getDecimalPlace WRITE setDecimalPlace)
    Q_PROPERTY(QColor IndicatorColor READ getIndicatorColor WRITE setIndicatorColor)

public:
    explicit ProgressBar(QWidget *parent = nullptr);
    ~ProgressBar();
    void setText(const QString &text) override;
    void setTextColor(const QColor &color) override;
    QColor getTextColor() const;
    void setValuePos(int alignment);
    int getValuePos() const;
    void setOrientation(int orientation);
    int getOrientation() const;
    void setDecimalPlace(const int &place);
    int getDecimalPlace() const;
    void setIndicatorColor(const QColor &color);
    QColor getIndicatorColor() const;

private:
    Ui::ProgressBar *ui;
    static int sm_widgetCount;
    int m_decimalPlace=1;
    QColor m_indicatorColor=Qt::green;
    QPoint m_mousePoint;     // 鼠标当前位置点
    bool m_isMousePress;      // 鼠标是否按下
    float m_pi=3.1415926;
    QMap<QString,int> m_valuePosMap={{tr("Outside"),0},{tr("Inside"),1}};
    QMap<QString,int> m_orientationMap={{tr("Horizontal"),0},{tr("Vertical"),1}};
    void addPropToEditor( PanelPropertyEditorDialog *editor) override;
    inline QString color2String(const QColor &color,const QString &colorFormat);

protected:
    void mousePressEvent(QMouseEvent *event) override;


};

