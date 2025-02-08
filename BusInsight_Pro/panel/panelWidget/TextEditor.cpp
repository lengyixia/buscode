#include "TextEditor.h"
#include "ui_TextEditor.h"
#include"lasaLog.h"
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
    setModuleType(ItemType::TextEditor,signalType::noSiganl,component::Display);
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
    PanelWidgetBase::setTextColor(color);
    ui->textEdit->setStyleSheet("#"+ui->textEdit->objectName()+tr("{color:%1;border:none;background-color:rgb(255,255,255);}").arg(color2rgb(color)));
    auto palette=ui->label->palette();
    palette.setColor(QPalette::WindowText,color);
    ui->label->setPalette(palette);
    update();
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
    font.setPointSize(attri->getAttriValue("textFontPointSize").toInt());
    font.setBold(attri->getAttriValue("textFontBold").toBool());
    font.setFamily(attri->getAttriValue("textFontFamily").toString());
    ui->textEdit->setFont(font);
}

void TextEditor::saveCfg(PAttriArray &attri)
{
    PanelWidgetBase::saveCfg(attri);
    attri->setAttribute("content",ui->textEdit->toPlainText());
    attri->setAttribute("displayMode",m_displayMode);
    attri->setAttribute("textFontPointSize",ui->textEdit->font().pointSize());
    attri->setAttribute("textFontBold",ui->textEdit->font().bold());
    attri->setAttribute("textFontFamily",ui->textEdit->font().family());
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
    this->setTextFont(dynamic_cast<TextEditor*>(control)->getTextFont());
    this->setBackgroundColor(dynamic_cast<TextEditor*>(control)->getBackgroundColor());
    PanelWidgetBase::copyControl(control);
}

QFont TextEditor::getTextFont() const
{
    return m_textFont;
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
    //qDebug()<<"displayMode:"<<displayMode;
}

void TextEditor::setAddMode(const bool addMode)
{
    m_addMode = addMode;

}

//void TextEditor::setBackgroundColor(const QColor &backgroundColor)
//{
//    m_backgroundColor = backgroundColor;
//    //ui->label->setStyleSheet("#"+getModuleName()+"{background-color:"+color2rgb(backgroundColor)+";}");
//}

void TextEditor::setContentTextFont(QFont textFont)
{
    ui->textEdit->setFont(textFont);
    m_textFont = textFont;
    sabug<<m_textFont;
}

void TextEditor::addPropToEditor(PanelPropertyEditorDialog *editor)
{
    PanelWidgetBase::addPropToEditor(editor);
    editor->insertSplitLine(tr("Module Setting"));
    // editor->editColor(tr("Background Color"),m_backgroundColor);
    editor->editBool("WordWrap",tr("Word Wrap"),true,tr("Line Wrap"),tr("No Wrap"));
    editor->editFont("ContentTextFont",tr("Content Text Font"),ui->textEdit->font());
    // editor->editBool(tr("Add Mode"),true,tr("Append"),tr("Truncate"));
}

void TextEditor::customInstallFilter(bool install)
{
    Q_UNUSED(install);
    //    if(install)
    //    {
    //        ui->textEdit->installEventFilter(this);
    //    }
    //    else
    //    {
    //        ui->textEdit->removeEventFilter(this);
    //    }
}

void TextEditor::decreaseModuleCount(const int &subtrahend)
{
    sm_widgetCount-=subtrahend;
}

bool TextEditor::eventFilter(QObject *watched, QEvent *event)
{
    PanelWidgetBase::event(event);
    return false;
}
