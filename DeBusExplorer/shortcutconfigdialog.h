#ifndef SHORTCUTCONFIGDIALOG_H
#define SHORTCUTCONFIGDIALOG_H

#include <QDialog>
#include <QMap>

class QToolButton;

namespace Ui {
class ShortCutConfigDialog;
}

class ShortCutConfigDialog : public QDialog
{
    Q_OBJECT

public:
    explicit ShortCutConfigDialog(QMap<QString, QToolButton*> btMap, QWidget *parent = nullptr);
    ~ShortCutConfigDialog();
    QStringList getSelectResults(bool &ok);

private:
    Ui::ShortCutConfigDialog *ui;
    void initTableWidgetItem();
    void addCheckBox(const QString &iconPath, const QString &text, bool isChecked, int x, int y);
    QMap<QString, QToolButton*> m_btMap;
};

#endif // SHORTCUTCONFIGDIALOG_H
