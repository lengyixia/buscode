#pragma once
#include"PanelWidgetBase.h"
#include <QWidget>

namespace Ui {
class Clock;
}

class Clock : public PanelWidgetBase
{
    Q_OBJECT
    Q_PROPERTY(QString Time READ getTime WRITE setTime MEMBER m_time)

public:
    explicit Clock(QWidget *parent = nullptr);
    void setText(const QString &text) override;
    ~Clock();

    QString getTime() const
    {
        return m_time;
    }

    void setTime(const QString &time)
    {
        m_time=time;
        timeshow(time);
    }



protected:
    void mousePressEvent(QMouseEvent *event) override;
private:
    Ui::Clock *ui;
    void addPropToEditor(PanelPropertyEditorDialog *editor) override;
    static int sm_widgetCount;
    QString m_time;

private slots:
    void timeshow(const QString &time);
};


