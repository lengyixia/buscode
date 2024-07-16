#ifndef SPINBOX_H
#define SPINBOX_H

#include "PanelWidgetBase.h"

#include <QWidget>

namespace Ui {
class SpinBox;
}

class SpinBox : public PanelWidgetBase
{
    Q_OBJECT
    Q_PROPERTY(int SingleStep READ getSingleStep WRITE setSingleStep)
    Q_PROPERTY(int MaximumValue READ getMaximumValue WRITE setMaximumValue)
    Q_PROPERTY(int MinimumValue READ getMininumValue WRITE setMininumValue)

public:
    explicit SpinBox(QWidget *parent = nullptr);
    ~SpinBox();

    void setText(const QString &text) override;
    void setTextColor(const QColor &color) override;
    QColor getTextColor() const;
    QColor getBackgroundColor() const;
    QFont getTextFont() const;

    int getSingleStep() const
    {
        return m_SingleStep;
    }

    int getMaximumValue() const
    {
        return m_Maximum;
    }

    int getMininumValue() const
    {
        return m_Minimum;
    }

    void saveCfg(PAttriArray &attri) override;
    void loadCfg(const PAttriArray &attri) override;
public slots:
    void setSingleStep(int SingleStep);

    void setMaximumValue(int Maximum);

    void setMininumValue(int Minimum);

private slots:
    void on_spinBox_textChanged(const QString &arg1);

private:
    Ui::SpinBox *ui;
    static int sm_widgetCount;
    virtual void updateAppearanceBySignal(const signalInfo &signal) override;
    void addPropToEditor( PanelPropertyEditorDialog *editor) override;
    virtual void customInstallFilter(bool install) override;

    int m_singelStep = 1;
    int m_Maximum = 1;
    int m_Minimum = 0;

    QColor m_backgroundColor=QColor(Qt::black);
    int m_SingleStep = 1;

    int m_currentValue = 0;
protected:
    bool eventFilter(QObject* watched,QEvent* event) override;
};

#endif // SPINBOX_H
