#ifndef PULLEYFILTER_H
#define PULLEYFILTER_H

#include <QObject>

//过滤滑轮事件
class PulleyFilter : public QObject
{
    Q_OBJECT
public:
    explicit PulleyFilter(QObject *parent = nullptr);
    void setObject(QObject *obj);

protected:
    bool eventFilter(QObject *obj, QEvent *event) override;

private:
    QObject *m_obj;
};

#endif // PULLEYFILTER_H
