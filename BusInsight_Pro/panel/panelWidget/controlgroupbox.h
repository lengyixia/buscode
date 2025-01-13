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
    Q_PROPERTY(QColor BackgroundColor READ getBackGroundColor WRITE setBackGroundColor)
    Q_PROPERTY(QFont TextFont  READ getTextFont WRITE setTextFont)

public:
    explicit ControlGroupBox(QWidget *parent = nullptr);
    ~ControlGroupBox();

    QColor getTextColor() const;
    QColor getBackGroundColor() const;
    QFont getTextFont() const;
    QLayout* getControlLayout();

public slots:
    void setText(const QString &text) override;
    void setTextColor(const QColor &color) override;
    void setTextFont(const QFont& textFont);
    void setBackGroundColor(const QColor& bkgColor);

    void addItemToGroupBox(PanelWidgetBase *prePanelWidBase, PanelWidgetBase *panelWidBase);


private:
    void addPropToEditor(PanelPropertyEditorDialog *editor) override;
private:
    Ui::ControlGroupBox *ui;

    // 放置控件的区域
    QWidget* p_CenterWidget;
    QGridLayout* p_CenterWidgetLayout;
    // 默认为垂直布局
    // GroupBox编号
    static int m_GroupBoxNumber;
    QFont m_TitleFont;
    QColor m_BkgColor;
    // 存储区域内的所有控件
    QList<PanelWidgetBase*> m_ControlList;
    // 默认GroupBox1列
    int m_Column = 1;
};

#endif // CONTROLGROUPBOX_H
