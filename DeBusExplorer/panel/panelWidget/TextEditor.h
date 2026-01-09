#pragma once
#include"PanelWidgetBase.h"
#include <QWidget>

namespace Ui {
class TextEditor;
}

class TextEditor : public PanelWidgetBase
{
    Q_OBJECT
    Q_PROPERTY(bool WordWrap READ getWordWrap WRITE setWordWrap)
    Q_PROPERTY(bool AddMode READ getAddMode WRITE setAddMode)
    Q_PROPERTY(QFont ContentTextFont READ getContentTextFont  WRITE setContentTextFont)
    Q_PROPERTY(QFont TextFont  WRITE setTextFont READ getTextFont)

public:
    explicit TextEditor(QWidget *parent = nullptr);
    ~TextEditor();
    void setText(const QString &text) override;
    void setTextColor(const QColor &color) override;
    void setTextFont(const QFont &font) override;
    bool getWordWrap() const{return m_displayMode;}
    virtual void loadCfg(const PAttriArray &attri) override;
    virtual void saveCfg(PAttriArray& attri) override;
//    virtual void setvalue(const SigValueInfo &signal)override{}
//    virtual void setRunningMode(bool mode)override{};
    virtual void copyControl(PanelWidgetBase* control) override;
    QFont getContentTextFont() const;
    void saveCustomComponentPara(const QString &customComponentName, const QString &parentModuleName) override;
    void loadCustomComponentPara(const QString &customComponentName, const QString &parentModuleName) override;

    bool getAddMode() const;

public slots:
    void setWordWrap(const bool displayMode);
    void setAddMode(const bool addMode);
    void setContentTextFont(QFont textFont);

private:
    Ui::TextEditor *ui;
    static int sm_widgetCount;
    bool m_displayMode{true};//default word wrape
    bool m_addMode;
    QColor m_backgroundColor=QColor(Qt::black);
    QFont m_textFont;

    void addPropToEditor( PanelPropertyEditorDialog *editor) override;
    virtual void customInstallFilter(bool install) override;
    virtual void decreaseModuleCount(const int &subtrahend) override;
    virtual void updateAppearanceBySysVar() override;

protected:
    bool eventFilter(QObject* watched,QEvent* event) override;
private slots:
    void on_textEdit_textChanged();
};

