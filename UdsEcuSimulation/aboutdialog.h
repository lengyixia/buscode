#ifndef ABOUTDIALOG_H
#define ABOUTDIALOG_H

#include <QObject>
#include <QDialog>

class AboutDialog : public QDialog
{
public:
    AboutDialog(QWidget *parent);
    bool event(QEvent *event);
};

#endif // ABOUTDIALOG_H
