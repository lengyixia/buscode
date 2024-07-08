#include "TextEditor.h"
#include "ui_TextEditor.h"

int TextEditor::sm_widgetCount=-1;
TextEditor::TextEditor(QWidget *parent) :
    PanelWidgetBase(parent),
    ui(new Ui::TextEditor)
{
    ui->setupUi(this);
    ++sm_widgetCount;
    auto name=tr("TextEditor")+QString::number(sm_widgetCount);
    setModuleName(name);
    setText(name);
    setModuleType(ItemType::TextEditor,signalType::noSiganl);
}

TextEditor::~TextEditor()
{
    delete ui;
}

void TextEditor::setText(const QString &text)
{
    //ui->groupBox->setTitle(text);
    PanelWidgetBase::setText(text);
}

void TextEditor::setTextColor(const QColor &color)
{
//    PanelWidgetBase::setTextColor(color);
//    auto palette=ui->groupBox->palette();
//    palette.setColor(QPalette::WindowText,color);
//    ui->groupBox->setPalette(palette);
    ui->textEdit->setTextColor(color);
    //ui->textEdit->repaint();

}

void TextEditor::setDisplayMode(const bool displayMode)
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
    qDebug()<<"addMode:"<<addMode;
    //ui->textEdit->setEnabled(addMode);

}

void TextEditor::setBackgroundColor(const QColor &backgroundColor)
{
   // ui->textEdit->setTextBackgroundColor(backgroundColor);
    m_backgroundColor = backgroundColor;

}

void TextEditor::addPropToEditor(PanelPropertyEditorDialog *editor)
{
    PanelWidgetBase::addPropToEditor(editor);
    // editor->editColor(tr("Background Color"),m_backgroundColor);
    editor->editBool(tr("Display Mode"),true,tr("Line Wrap"),tr("No Wrap"));
    editor->editBool(tr("Add Mode"),true,tr("Append"),tr("Truncate"));
}
