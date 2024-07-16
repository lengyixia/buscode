#pragma once
#include"PanelWidgetBase.h"
#include <QWidget>

namespace Ui {
class TextEditor;
}

class TextEditor : public PanelWidgetBase
{
    Q_OBJECT
    Q_PROPERTY(QColor BackgroundColor WRITE setBackgroundColor)
    Q_PROPERTY(bool DisplayMode READ getDisplayMode WRITE setDisplayMode)
    Q_PROPERTY(bool AddMode WRITE setAddMode)

public:
    explicit TextEditor(QWidget *parent = nullptr);
    ~TextEditor();
    void setText(const QString &text) override;
    void setTextColor(const QColor &color) override;
    bool getDisplayMode() const{return m_displayMode;}
//    virtual void loadCfg(const PAttriArray &attri) override;
//    virtual void saveCfg(PAttriArray& attri) override;
//    virtual void setvalue(const SigValueInfo &signal)override{}
//    virtual void setRunningMode(bool mode)override{};

public slots:
    void setDisplayMode(const bool displayMode);
    void setAddMode(const bool addMode);
    void setBackgroundColor(const QColor &backgroundColor);

private:
    Ui::TextEditor *ui;
    static int sm_widgetCount;
    bool m_displayMode;
    bool m_addMode;
    QColor m_backgroundColor=QColor(Qt::black);
    void addPropToEditor( PanelPropertyEditorDialog *editor) override;
    //virtual void updateAppearanceBySignal(const signalInfo &signal)override{};
    virtual void customInstallFilter(bool install) override;

protected:
    bool eventFilter(QObject* watched,QEvent* event) override;
};

