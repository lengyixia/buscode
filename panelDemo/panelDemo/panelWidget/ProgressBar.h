#pragma once
#include"PanelPropertyEditorDialog.h"
#include <QWidget>
#include<QPointer>

namespace Ui {
class ProgressBar;
}

class ProgressBar : public QWidget
{
    Q_OBJECT
    Q_PROPERTY(QString Text WRITE setText)
    Q_PROPERTY(QColor TextColor WRITE setTextColor)
    Q_PROPERTY(int Width WRITE setWidth)
    Q_PROPERTY(int Height WRITE setHeight)
    Q_PROPERTY(Qt::Alignment ValuePos WRITE setValuePos)
    Q_PROPERTY(Qt::Orientation Orientation WRITE setOrientation)
    Q_PROPERTY(int DecimalPlace WRITE setDecimalPlace)

public:
    explicit ProgressBar(QWidget *parent = nullptr);
    ~ProgressBar();
    void setText(const QString &text);
    void setTextColor(const QColor &color);
    void setWidth(const int &width);
    void setHeight(const int &height);
    void setValuePos(Qt::Alignment alignment);
    void setOrientation(Qt::Orientation orientation);
    void setDecimalPlace(const int &place);

private:
    Ui::ProgressBar *ui;
    static int sm_widgetCount;
    QString m_widgetName="ProgressBar";
    QString m_text;
    QColor m_textColor=Qt::black;
    int m_decimalPlace=1;
    QPoint m_mousePoint;     // 鼠标当前位置点
    QPointer<PanelPropertyEditorDialog> mp_editor=nullptr;
    bool m_isMousePress;      // 鼠标是否按下
    float m_pi=3.1415926;

    void addPropToEditor();

protected:
    //bool eventFilter(QObject *obj,QEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;

signals:
    void removeItem();
};

