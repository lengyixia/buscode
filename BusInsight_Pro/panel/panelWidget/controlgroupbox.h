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
    Q_PROPERTY(int LeftMargin  READ getLeftMargin WRITE setLeftMargin)
    Q_PROPERTY(int RightMargin  READ getRightMargin WRITE setRightMargin)
    Q_PROPERTY(int TopMargin  READ getTopMargin WRITE setTopMargin)
    Q_PROPERTY(int BottomMargin  READ getBottomMargin WRITE setBottomMargin)
    Q_PROPERTY(int TopMargin  READ getTopMargin WRITE setTopMargin)
    Q_PROPERTY(int HorizontalSpacing  READ getHorizontalSpacing WRITE setHorizontalSpacing)
    Q_PROPERTY(int VerticalSpacing  READ getVerticalSpacing WRITE setVerticalSpacing)


public:
    explicit ControlGroupBox(QWidget *parent = nullptr);
    ~ControlGroupBox();

    QColor getTextColor() const;
    QColor getBackGroundColor() const;
    QFont getTextFont() const;
    int getLeftMargin() const;
    int getRightMargin() const;
    int getTopMargin() const;
    int getBottomMargin() const;
    int getHorizontalSpacing() const;
    int getVerticalSpacing() const;

public slots:
    void setText(const QString &text) override;
    void setTextColor(const QColor &color) override;
    void setTextFont(const QFont& textFont);
    void setBackGroundColor(const QColor& bkgColor);
    void setLeftMargin(int leftMargin);
    void setRightMargin(int rightMargin);
    void setTopMargin(int topMargin);
    void setBottomMargin(int bottomMargin);
    void setHorizontalSpacing(int horizonSpacing);
    void setVerticalSpacing(int verticalSpacing);



private:
    void addPropToEditor(PanelPropertyEditorDialog *editor) override;
private:
    Ui::ControlGroupBox *ui;

    // 放置控件的区域
    // 默认为垂直布局
    // GroupBox编号
    static int m_GroupBoxNumber;
    QFont m_TitleFont;
    QColor m_BkgColor = QColor(Qt::white);
    // 存储区域内的所有控件
    QList<QList<PanelWidgetBase*>> m_ControlList;
    // 默认GroupBox1列
    int m_Column = 1;


};

#endif // CONTROLGROUPBOX_H
