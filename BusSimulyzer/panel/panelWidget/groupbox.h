#ifndef GROUPBOX_H
#define GROUPBOX_H
#include <QWidget>
#include <QVBoxLayout>
#include "panelsignalform.h"
#include "PanelWidgetBase.h"
#include "lasaLog.h"

namespace Ui {
class GroupBox;
}

class GroupBox : public PanelWidgetBase
{
    Q_OBJECT

public:
    explicit GroupBox(QWidget *parent = nullptr);
    ~GroupBox();

    QColor getTextColor() const;
    QFont getTextFont() const;
    void setTextFont(const QFont &font) override;

    virtual void updateAppearanceBySignal(const signalInfo &signal) override;

    /// @date: 2024.08.23 change by jyq
    /// @brief:将信号组中的每个组件信号连接到changevalue中
    /// 使得每个组件都可以改变信号值
    void addItem(PanelSignalForm* psf);

    /// @date: 2024.08.23 change by jyq
    /// @brief:选择新的信号组时，删除原先所有的信号组件
    void removeAllItems();
    virtual void copyControl(PanelWidgetBase* control) override;
    QMap<QString,QList<signalInfo>> getGroupBox();


public slots:
    void setText(const QString &text) override;
    void setTextColor(const QColor &color) override;

    /// @date: 2024.08.23 change by jyq
    /// @brief:在groupbox中添加信号组每一个小组件
    void addItemToGroupBox();
private:
    Ui::GroupBox *ui;
    QWidget* scrollAreaWidget;
    QVBoxLayout* scrollAreaLayout;
    static int sm_widgetCount;
    QColor m_backgroundColor=QColor(Qt::black);
    void addPropToEditor( PanelPropertyEditorDialog *editor) override;
    QColor m_BackgroundColor;
    QList<signalInfo> m_signalGroup;

    virtual void customInstallFilter(bool install) override;
    virtual void decreaseModuleCount(const int &subtrahend) override;
protected:
    bool eventFilter(QObject* watched,QEvent* event) override;
};

#endif // GROUPBOX_H
