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

private:
    QHBoxLayout *initWidget();

signals:
    void labelClick();
    void delClick();
};

#endif // CUSTOMACTION_H
