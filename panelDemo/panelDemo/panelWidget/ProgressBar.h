#pragma once
#include"PanelPropertyEditorDialog.h"
#include"panelWidget/PanelWidgetBase.h"
#include <QWidget>
#include<QPointer>

namespace Ui {
class ProgressBar;
}

class ProgressBar : public QWidget
{
    Q_OBJECT
    Q_PROPERTY(QString WidgetName MEMBER m_widgetName)
    Q_PROPERTY(QString Text READ getText WRITE setText)
    Q_PROPERTY(QColor TextColor READ getTextColor WRITE setTextColor)
    Q_PROPERTY(int Width READ getWidth WRITE setWidth)
    Q_PROPERTY(int Height READ getHeight WRITE setHeight)
    Q_PROPERTY(int ValuePos READ getValuePos WRITE setValuePos)
    Q_PROPERTY(int Orientation READ getOrientation WRITE setOrientation)
    Q_PROPERTY(int DecimalPlace READ getDecimalPlace WRITE setDecimalPlace)
    Q_PROPERTY(QColor IndicatorColor READ getIndicatorColor WRITE setIndicatorColor)

public:
    explicit ProgressBar(QWidget *parent = nullptr);
    ~ProgressBar();
    void setText(const QString &text);
    QString getText() const;
    void setTextColor(const QColor &color);
    QColor getTextColor() const;
    void setWidth(const int &width);
    int getWidth() const;
    void setHeight(const int &height);
    int getHeight() const;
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
    QString m_widgetName="ProgressBar";
    QString m_text;
    QColor m_textColor=Qt::black;
    int m_decimalPlace=1;
    QColor m_indicatorColor=Qt::green;
    QPoint m_mousePoint;     // 鼠标当前位置点
    QPointer<PanelPropertyEditorDialog> mp_editor=nullptr;
    bool m_isMousePress;      // 鼠标是否按下
    float m_pi=3.1415926;

    void addPropToEditor();
    inline QString color2String(const QColor &color,const QString &colorFormat);

protected:
    void mouseMoveEvent(QMouseEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;

signals:
    void removeItem();
};

