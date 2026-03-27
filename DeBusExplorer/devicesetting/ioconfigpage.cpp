#include "ioconfigpage.h"
#include "ui_ioconfigpage.h"

#include <QLabel>
#include <QSpacerItem>
#include <QHBoxLayout>

IOConfigPage::IOConfigPage(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::IOConfigPage)
{
    ui->setupUi(this);

}

IOConfigPage::~IOConfigPage()
{
    delete ui;
}

void IOConfigPage::setPortNum(int num, const QRgb &checkRgb, const QRgb &uncheckRgb, const QString &checkStr, const QString &uncheckStr)
{
    int row = 1, col = 0;
    ui->gridLayout->addWidget(new QLabel("Index", this), 0, 0);
    while (num > 8) {
        ui->gridLayout->addWidget(new QLabel(QString("D%1 - D%2").arg((row - 1) * 8).arg((row) * 8 - 1)), row, col++);
        ui->gridLayout->addItem(new QSpacerItem(72, 36), row, col++);
        for (int i = 0; i < 8; i++)
        {
            QToolButton *button = makeToolbutton(checkRgb, uncheckRgb);
            ui->gridLayout->addWidget(button, row, col++);
            m_buttonList.push_back(button);
        }
        ui->gridLayout->addItem(new QSpacerItem(0, 0, QSizePolicy::Expanding), row, col++);
        row ++;
        num -= 8;
        col = 0;
    }
    if (num > 0)
    {
        ui->gridLayout->addWidget(new QLabel(QString("D%1 - D%2").arg((row - 1) * 8).arg((row - 1) * 8 + num)), row, col++);
        ui->gridLayout->addItem(new QSpacerItem(72, 36), row, col++);
        for (int i = 0; i < num; i++)
        {
            QToolButton *button = makeToolbutton(checkRgb, uncheckRgb);
            ui->gridLayout->addWidget(button, row, col++);
            m_buttonList.push_back(button);
        }
        ui->gridLayout->addItem(new QSpacerItem(0, 0, QSizePolicy::Expanding), row, 9);
    }

    QHBoxLayout *hboxLayout1 = new QHBoxLayout();
    hboxLayout1->addWidget(new QLabel(checkStr));
    hboxLayout1->addWidget(makeTooltipButton(checkRgb));
    hboxLayout1->addSpacerItem(new QSpacerItem(72, 36));

    QHBoxLayout *hboxLayout2 = new QHBoxLayout();
    hboxLayout2->addWidget(new QLabel(uncheckStr));
    hboxLayout2->addWidget(makeTooltipButton(uncheckRgb));
    hboxLayout2->addSpacerItem(new QSpacerItem(72, 36));

    ui->gridLayout->addLayout(hboxLayout1, 1, 10);
    ui->gridLayout->addLayout(hboxLayout2, 2, 10);
}

QToolButton *IOConfigPage::makeToolbutton(const QRgb &checkRgb, const QRgb &uncheckRgb)
{
    QString uncheckColor = QString("#%1").arg(uncheckRgb, 6, 16, QChar('0')).toUpper();
    QString checkColor = QString("#%1").arg(checkRgb, 6, 16, QChar('0')).toUpper();
    QToolButton *button = new QToolButton(this);
    const QString styleSheet = QString("QToolButton { \
                                            border: none; \
                                            outline: none; \
                                            background: none; \
                                        } \
                                        QToolButton:!checked { \
                                            background-color: %1; \
                                        } \
                                        QToolButton:!checked:pressed { \
                                            background-color: %1; \
                                        } \
                                        QToolButton:checked { \
                                            background-color: %2; \
                                        } \
                                        QToolButton:checked:pressed { \
                                            background-color: %2; \
                                        } \
                                        ").arg(uncheckColor,checkColor);
    button->setStyleSheet(styleSheet);
    button->setFixedSize(36, 36);
    button->setCheckable(true);
    button->setChecked(false);
    return button;
}

QToolButton *IOConfigPage::makeTooltipButton(const QRgb &rgb)
{
    QString rgbColor = QString("#%1").arg(rgb, 6, 16, QChar('0')).toUpper();
    const QString styleSheet = QString("QToolButton { \
                                            border: none; \
                                            outline: none; \
                                            background: %1; \
                                        } \
                                        ").arg(rgbColor);
    QToolButton *button = new QToolButton(this);
    button->setStyleSheet(styleSheet);
    button->setCheckable(false);
    button->setFixedSize(36, 36);
    return button;
}

QList<bool> IOConfigPage::getButtonState()
{
    QList<bool> stateList;
    for (int i = 0; i < m_buttonList.size(); i++)
    {
        stateList.push_back(m_buttonList[i]->isChecked());
    }
    return stateList;
}

void IOConfigPage::setButtonState(const QList<quint8> &buttonStates)
{
    if (buttonStates.size() != m_buttonList.size())
        return;
    for (int i = 0; i < m_buttonList.size(); i++)
    {
        m_buttonList[i]->setChecked((bool)buttonStates[i]? Qt::Checked : Qt::Unchecked);
    }
}
