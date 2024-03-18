#include "pulleyfilter.h"
#include <QEvent>

PulleyFilter::PulleyFilter(QObject *parent)
    : QObject(parent)
    , m_obj(nullptr)
{
}

void PulleyFilter::setObject(QObject *obj)
{
    Q_ASSERT(!m_obj);
    m_obj = obj;
}

bool PulleyFilter::eventFilter(QObject *obj, QEvent *event)
{
    if (event->type() == QEvent::Wheel && obj == m_obj) {
        // 拦截鼠标滚轮事件，阻止其传递给 QComboBox
        return true;
    }
    return QObject::eventFilter(obj, event);
}
