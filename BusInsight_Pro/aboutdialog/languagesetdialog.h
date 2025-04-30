#ifndef LANGUAGESETDIALOG_H
#define LANGUAGESETDIALOG_H

#include <QDialog>

namespace Ui {
class LanguageSetDialog;
}

enum LANGUAGE{
    Eng = 0,
    Ch = 1 ,
};

class LanguageSetDialog : public QDialog
{
    Q_OBJECT

public:
    explicit LanguageSetDialog(bool siChinese,QWidget *parent = nullptr);
    ~LanguageSetDialog();
    LANGUAGE getSelectedLanguage()const;


private:
    Ui::LanguageSetDialog *ui;
};

#endif // LANGUAGESETDIALOG_H
