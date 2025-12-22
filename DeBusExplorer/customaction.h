#ifndef CUSTOMACTION_H
#define CUSTOMACTION_H

#include <QWidgetAction>
#include <QLabel>
class QHBoxLayout;

class TestLabel : public QLabel
{
    Q_OBJECT
public:
    TestLabel(QString str,QWidget *parent = nullptr);

signals:
    void clicked();

protected:
    void enterEvent(QEvent *event) override;
    void leaveEvent(QEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *ev) override;
};

class CustomAction : public QWidgetAction
{
    Q_OBJECT
public:
    CustomAction(const QString &text,bool hasBtn = false,QObject *parent = nullptr);

    void setLabelText(const QString &text);

signals:
    void labelClick();
    void delClick();

private:
    QHBoxLayout *initWidget();
    TestLabel *m_lab;
};

#endif // CUSTOMACTION_H
