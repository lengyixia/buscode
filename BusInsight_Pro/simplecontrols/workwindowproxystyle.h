#ifndef WORKWINDOWPROXYSTYLE_H
#define WORKWINDOWPROXYSTYLE_H

#include <QProxyStyle>
class QMdiSubWindow;

class WorkWindowProxyStyle : public QProxyStyle
{
    Q_OBJECT
public:
    explicit WorkWindowProxyStyle(QMdiSubWindow *sub);
    void drawComplexControl(QStyle::ComplexControl cc,const QStyleOptionComplex *opt,QPainter *p, const QWidget *w) const override;

private:
    QMdiSubWindow *m_sub;
};

#endif // WORKWINDOWPROXYSTYLE_H
