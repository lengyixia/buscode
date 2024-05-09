#include "workwindowproxystyle.h"
#include <QMdiSubWindow>
#include <QStyleFactory>
#include <QStyleOptionTitleBar>

WorkWindowProxyStyle::WorkWindowProxyStyle(QMdiSubWindow *sub)
    : QProxyStyle(QStyleFactory::create("Fusion"))
    , m_sub(sub)
{

}

void WorkWindowProxyStyle::drawComplexControl(QStyle::ComplexControl cc, const QStyleOptionComplex *opt, QPainter *p, const QWidget *w) const
{
    if(cc == QStyle::CC_TitleBar)
    {
        const QStyleOptionTitleBar* styleOpt = qstyleoption_cast<const QStyleOptionTitleBar*>(opt);
        QStyleOptionTitleBar editOpt = *styleOpt;
        QPixmap ico = QPixmap(3,3);
        ico.fill(QColor("transparent"));
        editOpt.icon = QIcon(ico);
        //窗口激活中
        editOpt.palette.setBrush(QPalette::Active,QPalette::Highlight,QBrush(QColor("#FFCC66")));//newColor

        //按钮背景颜色
        editOpt.palette.setBrush(QPalette::Active,QPalette::Button,QBrush(QColor("#FFFFFF")));

        editOpt.palette.setBrush(QPalette::Active,QPalette::Base,QBrush(QColor("transparent")));

        editOpt.titleBarFlags.setFlag(Qt::FramelessWindowHint,true);
        editOpt.text = m_sub->windowTitle();


        return QProxyStyle::drawComplexControl(cc,&editOpt,p,w);
    }
    return QProxyStyle::drawComplexControl(cc,opt,p,w);
}
