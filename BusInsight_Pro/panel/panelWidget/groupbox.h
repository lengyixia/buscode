#ifndef GROUPBOX_H
#define GROUPBOX_H

#include "panelsignalform.h"
#include "PanelWidgetBase.h"

#include <QWidget>
#include <QVBoxLayout>

namespace Ui {
class GroupBox;
}

class GroupBox : public PanelWidgetBase
{
    Q_OBJECT
    Q_PROPERTY(QColor BackgroundColor READ getBackgroundColor WRITE setBackgroundColor)
    Q_PROPERTY(QFont TextFont  READ getTextFont WRITE setTextFont)

public:
    explicit GroupBox(QWidget *parent = nullptr);
    ~GroupBox();

    QColor getTextColor() const;
    QColor getBackgroundColor() const;
    QFont getTextFont() const;

    virtual void updateAppearanceBySignal(const signalInfo &signal) override;
    void addItem(PanelSignalForm* psf);
    void removeAllItems();

public slots:
    void setBackgroundColor(QColor BackgroundColor)
    {
        m_BackgroundColor = BackgroundColor;
    }
    void setText(const QString &text) override;
    void setTextColor(const QColor &color) override;
    void setTextFont(QFont TextFont)
    {
        m_TextFont = TextFont;
    }

    void addItemToGroupBox();
private:
    Ui::GroupBox *ui;
    QWidget* scrollAreaWidget;
    QVBoxLayout* scrollAreaLayout;
    static int sm_widgetCount;
    QColor m_backgroundColor=QColor(Qt::black);
    void addPropToEditor( PanelPropertyEditorDialog *editor) override;
    QColor m_BackgroundColor;
    QFont m_TextFont;
    QList<signalInfo> m_signalGroup;

    virtual void customInstallFilter(bool install) override;
    virtual void decreaseModuleCount(const int &subtrahend) override;
protected:
    bool eventFilter(QObject* watched,QEvent* event) override;
};

#endif // GROUPBOX_H
