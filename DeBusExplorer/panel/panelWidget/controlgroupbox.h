#ifndef CONTROLGROUPBOX_H
#define CONTROLGROUPBOX_H

#include "PanelWidgetBase.h"

#include <QWidget>
#include <QGridLayout>
#include <QList>

namespace Ui {
class ControlGroupBox;
}

class ControlGroupBox : public PanelWidgetBase
{
    Q_OBJECT
    Q_PROPERTY(QColor InnerBackgroundColor READ getBackGroundColor WRITE setBackGroundColor)
    Q_PROPERTY(int LayoutType READ getGroupboxLayoutType WRITE setGroupboxLayoutType MEMBER m_groupboxLayoutType)
    Q_PROPERTY(int LayoutMargin READ getLayoutMargin WRITE setLayoutMargin MEMBER m_layoutMargin)

public:
    explicit ControlGroupBox(QWidget *parent = nullptr);
    ~ControlGroupBox();

    QColor getTextColor() const;
    QColor getBackGroundColor() const;
    void setCenterWidgetSize(const QSize& sz);
    void loadCfg(const PAttriArray &attri) override;
    void saveCfg(PAttriArray &attri) override;
    void saveCustomComponentPara(const QString &customComponentName, const QString &parentModuleName) override;
    void loadCustomComponentPara(const QString &customComponentName, const QString &parentModuleName) override;
    void getPanelList(QList<PanelWidgetBase*>& list);
    void getPanelLoc(QList<QPoint>& list);
    void setControlPanelList(QList<QFrame*> panelList);
    void setControlPanelLoc(QList<QPoint> locList);
    virtual void copyControl(PanelWidgetBase* control) override;
    void initControlGroupBox();
    QSize getSizeDifference();
    QPoint getBorderDifference();
    void setWidgetSize(QSize size);
    QRect getWidgetRect();
    void clearAlignmentLine();
    void addAlignmentLine(const QPoint& startPoint,const QPoint& endPoint);
    void setGroupboxLayoutType(int type) override;
    void addModule(const QPoint& pos, PanelWidgetBase *control);
    void addModules(QList<PanelWidgetBase*> controls);
    void removeModule(PanelWidgetBase *control);
    void removeAllModule();


public slots:
    void setText(const QString &text) override;
    void setTextColor(const QColor &color) override;
    void setTextFont(const QFont& textFont) override;
    void setBackGroundColor(const QColor& bkgColor);
    int getLayoutMargin();
    void setLayoutMargin(int margin);

private:
    void addPropToEditor(PanelPropertyEditorDialog *editor) override;
    void clearLayout(QLayout* layout, bool keepWidgets = false);
    QList<QWidget*> getWidgetsFromLayout(QLayout* layout);


private:
    QStringList typeList{"No Layout", "VboxLayout", "HboxLayout"};
    Ui::ControlGroupBox *ui;

    // 放置控件的区域
    // 默认为垂直布局
    QHBoxLayout *p_hboxLayout;
    QVBoxLayout *p_vboxLayout;
    // GroupBox编号
    static int m_GroupBoxNumber;
    QFont m_TitleFont;
    QColor m_BkgColor{240,240,240};
    // 默认GroupBox3列
    int m_Column = 3;
    //alignment line related
    bool m_drawVerticalAlignmentLine{false};
    bool m_drawHorizontalAlignmentLine{false};
    QPair<QPoint,QPoint> m_horizontalAlignmentLine{{0,0},{0,0}};
    QPair<QPoint,QPoint> m_verticalAlignmentLine{{0,0},{0,0}};
    // 项目导入时使用
    QStringList m_ChildList;
    int m_layoutMargin = 0;

protected:
    void paintEvent(QPaintEvent *event) override;


};

#endif // CONTROLGROUPBOX_H
