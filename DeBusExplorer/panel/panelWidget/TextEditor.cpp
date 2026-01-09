#include "TextEditor.h"
#include "ui_TextEditor.h"
#include"lasaLog.h"
#include"globalconstants.h"
#include<QDir>
#include<QSettings>

int TextEditor::sm_widgetCount=-1;
TextEditor::TextEditor(QWidget *parent) :
    PanelWidgetBase(parent),
    ui(new Ui::TextEditor)
{
    ui->setupUi(this);
    ++sm_widgetCount;
    auto name=tr("TextEditor")+QString::number(sm_widgetCount);
    setModuleName(name);
    ui->textEdit->setObjectName(name);
    setText(name);
    ui->label->setStyleSheet("border:none;");
    ui->label->setWordWrap(true);
    setModuleType(ItemType::TextEditor,selectString,component::SendData);
    ui->textEdit->setStyleSheet("#"+ui->textEdit->objectName()+tr("{background-color:rgb(255,255,255);}"));
    ui->label->setCursor(Qt::ArrowCursor);
}

TextEditor::~TextEditor()
{
    delete ui;
}

void TextEditor::setText(const QString &text)
{
    PanelWidgetBase::setText(text);
    ui->label->setText(text);
}

void TextEditor::setTextColor(const QColor &color)
{
    /// @date: 2025.02.10 change by mahg
    /// @brief:见trackbar
    // PanelWidgetBase::setTextColor(color);
    // ui->textEdit->setStyleSheet("#"+ui->textEdit->objectName()+tr("{color:%1;border:none;background-color:rgb(255,255,255);}").arg(color2rgb(color)));
    // auto palette=ui->label->palette();
    // palette.setColor(QPalette::WindowText,color);
    // ui->label->setPalette(palette);
    // update();
    //改为
    PanelWidgetBase::setTextColor(color);
    ui->textEdit->setStyleSheet("#"+ui->textEdit->objectName()+tr("{color:%1;border:none;background-color:rgb(255,255,255);}").arg(color2rgb(color)));
    ui->label->setStyleSheet(tr("color:%1;").arg(color2rgb(color)));

}

void TextEditor::setTextFont(const QFont &font)
{
    ui->label->setFont(font);
    PanelWidgetBase::setTextFont(font);
}

void TextEditor::loadCfg(const PAttriArray &attri)
{
    PanelWidgetBase::loadCfg(attri);
    ui->textEdit->setText(attri->getAttriValue("content").toString());
    setWordWrap(attri->getAttriValue("displayMode").toBool());
    auto font=ui->textEdit->font();
    font.setPointSize(attri->getAttriValue("contentFontPointSize").toInt());
    font.setBold(attri->getAttriValue("contentFontBold").toBool());
    font.setFamily(attri->getAttriValue("contentFontFamily").toString());
    ui->textEdit->setFont(font);
}

void TextEditor::saveCfg(PAttriArray &attri)
{
    PanelWidgetBase::saveCfg(attri);
    attri->setAttribute("content",ui->textEdit->toPlainText());
    attri->setAttribute("displayMode",m_displayMode);
    attri->setAttribute("contentFontPointSize",ui->textEdit->font().pointSize());
    attri->setAttribute("contentFontBold",ui->textEdit->font().bold());
    attri->setAttribute("contentFontFamily",ui->textEdit->font().family());
}

void TextEditor::copyControl(PanelWidgetBase *control)
{
    this->setWordWrap(dynamic_cast<TextEditor*>(control)->getWordWrap());
    this->m_sig = control->getSigInfo();
    if(!this->m_sig.m_sigName.isEmpty())
    {
        this->updateAppearanceBySignal(this->m_sig);
    }
    this->setText(dynamic_cast<TextEditor*>(control)->getText());
    this->setTextColor(dynamic_cast<TextEditor*>(control)->getTextColor());
    this->setContentTextFont(dynamic_cast<TextEditor*>(control)->getContentTextFont());
    this->setTextFont(dynamic_cast<TextEditor*>(control)->getTextFont());
    this->setBackgroundColor(dynamic_cast<TextEditor*>(control)->getBackgroundColor());
    PanelWidgetBase::copyControl(control);
}

QFont TextEditor::getContentTextFont() const
{
    return m_textFont;
}

void TextEditor::saveCustomComponentPara(const QString &customComponentName, const QString &parentModuleName)
{
    PanelWidgetBase::saveCustomComponentPara(customComponentName, parentModuleName);
    const QString fileName = QDir::homePath() + Constants::APP_CONFIG_PATH+Constants::CONFIG_FILENAME;
    QSettings settings{fileName,QSettings::IniFormat};
    if (!parentModuleName.isEmpty())
    {
        settings.beginGroup(parentModuleName);
    }
    settings.beginGroup(customComponentName);
    settings.setValue("displayMode",m_displayMode);
    settings.setValue("contentFontPointSize",ui->textEdit->font().pointSize());
    settings.setValue("contentFontBold",ui->textEdit->font().bold());
    settings.setValue("contentFontFamily",ui->textEdit->font().family());
    settings.setValue("content",ui->textEdit->toPlainText());
    settings.endGroup();
    if (!parentModuleName.isEmpty())
    {
        settings.endGroup();
    }
}

void TextEditor::loadCustomComponentPara(const QString &customComponentName, const QString &parentModuleName)
{
    const QString fileName = QDir::homePath() + Constants::APP_CONFIG_PATH+Constants::CONFIG_FILENAME;
    QSettings settings{fileName,QSettings::IniFormat};
    if (!parentModuleName.isEmpty())
    {
        settings.beginGroup(parentModuleName);
    }
    auto componentList{settings.value("panelComponentList").toStringList()};
    if(!componentList.contains(customComponentName))
    {
        return;
    }
    settings.beginGroup(customComponentName);
    //基本参数
    setWordWrap(settings.value("displayMode").toBool());
    auto font=ui->textEdit->font();
    font.setPointSize(settings.value("contentFontPointSize").toInt());
    font.setBold(settings.value("contentFontBold").toBool());
    font.setFamily(settings.value("contentFontFamily").toString());
    ui->textEdit->setPlainText(settings.value("content").toString());
    ui->textEdit->setFont(font);
    settings.endGroup();
    if (!parentModuleName.isEmpty())
    {
        settings.endGroup();
    }
    PanelWidgetBase::loadCustomComponentPara(customComponentName, parentModuleName);
}

void TextEditor::setWordWrap(const bool displayMode)
{
    if(displayMode)
    {
        ui->textEdit->setLineWrapMode(QTextEdit::WidgetWidth);
    }
    else
    {
        ui->textEdit->setLineWrapMode(QTextEdit::NoWrap);
    }
    m_displayMode = displayMode;
}

void TextEditor::setAddMode(const bool addMode)
{
    m_addMode = addMode;

}

void TextEditor::setContentTextFont(QFont textFont)
{
    ui->textEdit->setFont(textFont);
    m_textFont = textFont;
}

void TextEditor::addPropToEditor(PanelPropertyEditorDialog *editor)
{
    PanelWidgetBase::addPropToEditor(editor);
    editor->insertSplitLine(tr("Module Setting"));
    editor->editBool("WordWrap",tr("Word Wrap"),m_displayMode,tr("Line Wrap"),tr("No Wrap"));
    editor->editFont("ContentTextFont",tr("Content Text Font"),ui->textEdit->font());
}

void TextEditor::customInstallFilter(bool install)
{
    Q_UNUSED(install);
}

void TextEditor::decreaseModuleCount(const int &subtrahend)
{
    sm_widgetCount-=subtrahend;
}

void TextEditor::updateAppearanceBySysVar()
{
    //setText(m_sysVar->m_name);
    ui->textEdit->setText(m_sysVar->value().toString());
}

bool TextEditor::eventFilter(QObject *watched, QEvent *event)
{
    PanelWidgetBase::event(event);
    return false;
}

void TextEditor::on_textEdit_textChanged()
{
    if(!m_isRunningMode)
    {
        return;
    }
    if(nullptr!=m_sysVar)
    {
        m_sysVar->setValue(ui->textEdit->toPlainText());
    }
}

bool TextEditor::getAddMode() const
{
    return m_addMode;
}
