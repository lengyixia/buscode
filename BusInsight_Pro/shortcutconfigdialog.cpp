#include "shortcutconfigdialog.h"
#include "ui_shortcutconfigdialog.h"

#include <QToolButton>
#include <QCheckBox>

ShortCutConfigDialog::ShortCutConfigDialog(QMap<QString, QToolButton*> btMap, QWidget *parent) :
    QDialog(parent),
    ui(new Ui::ShortCutConfigDialog),
    m_btMap(btMap)
{
    ui->setupUi(this);
    setWindowTitle("Short Cut Config");
    setWindowFlag(Qt::WindowContextHelpButtonHint, false);
    initTableWidgetItem();
}

ShortCutConfigDialog::~ShortCutConfigDialog()
{
    delete ui;
}

QStringList ShortCutConfigDialog::getSelectResults(bool &ok)
{
    QStringList results;
    if(exec() != QDialog::Accepted)
    {
        ok = false;
        return results;
    }
    ok = true;
    for(int i = 0; i < ui->gridLayout->count(); i++)
    {
        QLayoutItem* item = ui->gridLayout->itemAt(i);
        if (!item) continue;
        QCheckBox* checkbox = qobject_cast<QCheckBox*>(item->widget());
        if(!checkbox)
            continue;
        if(checkbox->isChecked())
            results.append(checkbox->text());
    }
    return results;
}

void ShortCutConfigDialog::initTableWidgetItem()
{
    // 修复资源路径、控件重复添加、索引错误
    addCheckBox(":/resource/mainwindow/chnmapping.png", "Channel Mapping", m_btMap.contains("Channel Mapping") ? true : false, 0, 0);
    addCheckBox(":/resource/mainwindow/database.png", "Load DataBase", m_btMap.contains("Load DataBase") ? true : false, 0, 1);
    addCheckBox(":/resource/mainwindow/ecu.png", "ECU Node", m_btMap.contains("ECU Node") ? true : false, 0, 2);
    addCheckBox(":/resource/mainwindow/sendMsgWin.png", "Send Message", m_btMap.contains("Send Message") ? true : false, 0, 3);

    addCheckBox(":/resource/mainwindow/panelWin.png", "Panel", m_btMap.contains("Panel") ? true : false, 1, 0);
    addCheckBox(":/resource/mainwindow/replayWin.png", "Replay", m_btMap.contains("Replay") ? true : false, 1, 1);
    addCheckBox(":/resource/mainwindow/traceWin.png", "Trace", m_btMap.contains("Trace") ? true : false, 1, 2);
    addCheckBox(":/resource/mainwindow/graphicWin.png", "Graphics", m_btMap.contains("Graphics") ? true : false, 1, 3);

    addCheckBox(":/resource/mainwindow/statisticWin.png", "Statistics", m_btMap.contains("Statistics") ? true : false, 2, 0);
    addCheckBox(":/resource/mainwindow/logWin.png", "Logging", m_btMap.contains("Logging") ? true : false, 2, 1);
    addCheckBox(":/resource/mainwindow/hwsetting.png", "Hardware Setting", m_btMap.contains("Hardware Setting") ? true : false, 2, 2);
    addCheckBox(":/resource/mainwindow/newIcon/diagnose.svg", "Diagnostics", m_btMap.contains("Diagnostics") ? true : false, 2, 3);

    addCheckBox(":/resource/mainwindow/convert.png", "Log To CSV Convertor", m_btMap.contains("Log To CSV Convertor") ? true : false, 3, 0);
    addCheckBox(":/resource/mainwindow/uds ECU.svg", "UDS ECU Simulation", m_btMap.contains("UDS ECU Simulation") ? true : false, 3, 1);
    addCheckBox(":/resource/mainwindow/SOMEIP.svg", "SomeIp Setting", m_btMap.contains("SomeIp Setting") ? true : false, 3, 2);
}

void ShortCutConfigDialog::addCheckBox(const QString &iconPath, const QString &text, bool isChecked, int x, int y)
{
    QCheckBox *checkBox = new QCheckBox(text);
    checkBox->setChecked(isChecked);
    checkBox->setIcon(QIcon(iconPath));  // 修复路径
    ui->gridLayout->addWidget(checkBox, x, y);
}
