#ifndef APPMESSAGEBOX_H
#define APPMESSAGEBOX_H

#include <QDialog>
#include <QPair>

namespace Ui {
class AppMessageBox;
}

/// @date: 2024.05.18 change by mahg
/// @brief:返回值用名称判断在有语言加时可能会判断错误，改为值判断
enum ButtonValue{
    Ok=0,
    Yes=Ok,
    Save=Ok,
    No=1,
    Cacel=No,
    NoSave=2
};

typedef QPair<QString,ButtonValue> ButtonNameValue;
typedef QList<ButtonNameValue> ButtonNames;

/// @date: 2024.04.26 change by whm
/// @brief:自定义的提示对话框
class AppMessageBox : public QDialog
{
    Q_OBJECT
public:
    explicit AppMessageBox(const QString &title,const QString &content,const ButtonNames &btnNames,const QString &iconPath,QWidget *parent = nullptr);
    ~AppMessageBox();

    static ButtonValue information(QWidget *parent,const QString &title,const QString &content,const ButtonNames &btnNames=ButtonNames{{"Ok",ButtonValue::Ok}});
    static ButtonValue question(QWidget *parent,const QString &title,const QString &content,const ButtonNames &btnNames=ButtonNames{{"Yes",ButtonValue::Yes},{"No",ButtonValue::No}} );
    static ButtonValue warning(QWidget *parent,const QString &title,const QString &content,const ButtonNames &btnNames=ButtonNames{{"Ok",ButtonValue::Ok}});
    static ButtonValue critical(QWidget *parent,const QString &title,const QString &content,const ButtonNames &btnNames=ButtonNames{{"Ok",ButtonValue::Ok}});

private slots:
    void onBtnClicked();

private:
    Ui::AppMessageBox *ui;
    ButtonValue clickValue;

};

#endif // APPMESSAGEBOX_H
