#pragma once
#include"PanelPropertyEditorDialog.h"
#include"PanelWidgetBase.h"
#include <QWidget>

namespace Ui {
class StaticText;
}

class StaticText : public PanelWidgetBase
{
    Q_OBJECT
    Q_PROPERTY(QColor BackgroundColor READ getBackgroundColor WRITE setBackgroundColor)
    Q_PROPERTY(QFont TextFont  READ getTextFont WRITE setTextFont)
    Q_PROPERTY(int TextAlign READ getTextAlign WRITE setTextAlign)
    Q_PROPERTY(int RotationAngle READ getRotationAngle WRITE setRotationAngle)


public:
    explicit StaticText(QWidget *parent = nullptr);
    ~StaticText();

    QColor getTextColor() const;
    QColor getBackgroundColor() const;
    QFont getTextFont() const;
    int getTextAlign() const;
    int getRotationAngle() const
    {
        return m_rotationAngle;
    }

public slots:
    void setBackgroundColor(QColor backgroundColor);
    void setText(const QString &text) override;
    void setTextColor(const QColor &color) override;
    void setTextFont(const QFont &textFont);
    void setTextAlign(const int &textAlign);
    void setRotationAngle(const int &rotationAngle)
    {
        m_rotationAngle = rotationAngle;
    }

private:
    Ui::StaticText *ui;
    static int sm_widgetCount;
    QColor m_backgroundColor=QColor(Qt::black);
    int m_rotationAngle;
    void updateLabel();
    void addPropToEditor( PanelPropertyEditorDialog *editor) override;


protected:
    void mousePressEvent(QMouseEvent *event) override;
};

