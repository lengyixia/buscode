#ifndef CUSTOMACTION_H
#define CUSTOMACTION_H

#include <QWidgetAction>
#include <QLabel>
#include <QMouseEvent>
class QHBoxLayout;

class TestLabel : public QLabel
{
    Q_OBJECT
public:
    TestLabel(QString str,QWidget *parent = nullptr) : QLabel(parent) {setText(str);}

signals:
    void clicked();

protected:
    void enterEvent(QEvent *event) override
    {
        this->setStyleSheet("QLabel{background-color:#FFA851}");
        return QLabel::enterEvent(event);
    }
    void leaveEvent(QEvent *event) override
    {
        this->setStyleSheet("QLabel{background-color:transparent}");
        return QLabel::leaveEvent(event);
    }

    void mouseReleaseEvent(QMouseEvent *ev) override
    {
        if(ev->button() == Qt::LeftButton) emit clicked();
        return QLabel::mouseReleaseEvent(ev);
    }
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
