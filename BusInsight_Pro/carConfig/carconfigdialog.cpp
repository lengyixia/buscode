#include "carconfigdialog.h"
#include "ui_carconfigdialog.h"

#include <QDebug>
#include <QVariant>
#include <QVBoxLayout>
#include <QLabel>
#include <QGroupBox>
#include <QSpinBox>
#include <QComboBox>
#include <QScrollArea>
#include <QDialogButtonBox>
#include <QSettings>
#include <QDomDocument>
#include <QFile>
#include <QtXlsx/QtXlsx>

//#include "xlsxdocument.h"

CarConfigDialog::CarConfigDialog(QString configName, QWidget *parent) :
    QDialog(parent),
    ui(new Ui::CarConfigDialog)
{
    ui->setupUi(this);

    /// @date: 2023.04.10 change by laiyh
    /// @brief:隐藏标题栏？图标
    setWindowFlags(windowFlags() & ~Qt::WindowContextHelpButtonHint);

    /// @date: 2023.04.23 change by laiyh
    /// @brief:设定固定的字体大小
    QFont font;
    font.setPixelSize(16);
    ui->scrollArea->setFont(font);
    ui->buttonBox->setFont(font);


//    parseFile(configName);
}

CarConfigDialog::~CarConfigDialog()
{
    delete ui;
}

void CarConfigDialog::parseFile(const QString &fileName)
{

    if (fileName.isEmpty()) return;

    m_configData.clear();

    if (fileName.endsWith("ini")) {
        m_configData.clear();
        m_configFile = fileName;

        QSettings settings(m_configFile, QSettings::IniFormat);
        QStringList list = settings.childGroups();
        for (auto &group : list) {
            settings.beginGroup(group);

            CarConfigItem *item = new CarConfigItem;
            item->itemName = settings.value(iniItemName).toString();
            item->currentText = settings.value(iniCurrentIndex).toString();
            int size = settings.beginReadArray(iniArrayName);

            for (int i = 0; i < size; i++) {
                settings.setArrayIndex(i);
                item->ccp = group;
                item->itemValues.append(settings.value(iniValueName).toString());
                item->itemInfos.append(settings.value(iniInfoName).toString());
            }

            settings.endArray();

            settings.endGroup();

            m_configData.insert(item->ccp.toUInt(), item);
        }
    } else if (fileName.endsWith("xlsx") || fileName.endsWith("xls")) {
//        for (auto fileName : fileNames) {
            QXlsx::Document xlsx(fileName);
            // parse xlsx
            {
                // 1. read B column if no empty, it is a new type
                QXlsx::CellRange range = xlsx.dimension();
                int row = 2;
                int column = 5;
                enum Column {
                    CCP = 1,
                    Name = 2,
                    ItemValue = 4,
                    ItemInfo = 5
                };
                qDebug() << "last row:" << range.lastRow() << " " << range.lastColumn();
                quint32 lastVehicleCCP = 0;
                while (row <= range.lastRow() && column <= range.lastColumn()) {

                    qDebug() << "current row:" << row << " " << column;

                    QVariant vCCP = xlsx.read(row, CCP);
                    QVariant vName = xlsx.read(row, Name);
                    QVariant vItemValue = xlsx.read(row, ItemValue);
                    QVariant vItemInfo = xlsx.read(row, ItemInfo);
                    if (vCCP.toString().toInt(nullptr) > 999) {
                        row++;
                        continue;
                    }
                    if (!vName.toString().isEmpty()) {
                        CarConfigItem *item = new CarConfigItem;
                        item->ccp = vCCP.toString();
                        item->itemName = vName.toString();
                        item->itemValues.append(vItemValue.toString());
                        item->itemInfos.append(vItemInfo.toString());
                        item->currentText = vItemInfo.toString();
                        m_configData.insert(item->ccp.toUInt(), item);
                        lastVehicleCCP = item->ccp.toUInt();

                    } else {
                        CarConfigItem *item = m_configData[lastVehicleCCP];
                        if (item != nullptr) {
                            item->itemValues.append(vItemValue.toString());
                            item->itemInfos.append(vItemInfo.toString());
                        }
                    }
                    row++;
                }
            }
    } else if (fileName.endsWith("vsysvar")) {
        QDomDocument document;

        QFile file(fileName);
        if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
            return;
        } else {
            QByteArray text = file.readAll();
            QTextCodec::ConverterState state;
            QTextCodec *codec = QTextCodec::codecForName("UTF-8");
            QString strtext = codec->toUnicode( text.constData(), text.size(), &state);
            if (state.invalidChars > 0)
            {
                strtext = QTextCodec::codecForName( "GBK" )->toUnicode(text);
            }
            else
            {
                strtext = text;
            }

            if (!document.setContent(strtext)) {
                return;
            }
            file.close();
        }

        QDomElement root = document.documentElement();
        QDomNodeList list = root.elementsByTagName("variable");
        for (int i = 0; i < list.size(); i++) {
            QDomNode node = list.at(i);
            QString currentText = node.attributes().namedItem("startValue").nodeValue();
            QString ccpAndItemName = node.attributes().namedItem("name").nodeValue();
            if (!ccpAndItemName.startsWith("CC") && !ccpAndItemName.contains("_")) {
                continue;
            }

            ccpAndItemName = ccpAndItemName.mid(2);
            int indexofSlash = ccpAndItemName.indexOf(QChar('_'));

            CarConfigItem *item = new CarConfigItem;
            item->currentText = currentText;
            item->itemName = ccpAndItemName.mid(indexofSlash+1);
            item->ccp = ccpAndItemName.mid(0, indexofSlash);
            QDomNodeList nodes = node.toElement().elementsByTagName("valuetableentry");
            for (int j = 0;  j < nodes.size(); j++) {
                QDomNode n = nodes.at(j);
                QString curValue = n.attributes().namedItem("value").nodeValue();
                QString curInfo = n.attributes().namedItem("description").nodeValue();
                item->itemValues.append(curValue);
                item->itemInfos.append(curInfo);
            }
            m_configData.insert(item->ccp.toUInt(), item);
        }
    } else if (fileName.endsWith("carconfig")) {
        QDomDocument document;
        QFile file(fileName);
        if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
            return;
        } else {
            if (!document.setContent(&file)) {
                return;
            }
            file.close();
        }
        QDomElement root = document.documentElement();
        QDomNodeList list = root.elementsByTagName("variable");
        for (int i = 0; i < list.size(); i++) {
            QDomNode node = list.at(i);
            QString currentText = node.attributes().namedItem("default").nodeValue();
            QString ccpAndItemName = node.attributes().namedItem("name").nodeValue();
            if (!ccpAndItemName.startsWith("CC") && !ccpAndItemName.contains("_")) {
                continue;
            }
            ccpAndItemName = ccpAndItemName.mid(2);
            int indexofSlash = ccpAndItemName.indexOf(QChar('_'));

            CarConfigItem *item = new CarConfigItem;
            item->currentText = currentText;
            item->itemName = ccpAndItemName.mid(indexofSlash+1);
            item->ccp = ccpAndItemName.mid(0, indexofSlash);
            QDomNodeList nodes = node.toElement().elementsByTagName("valuetableentry");
            for (int j = 0;  j < nodes.size(); j++) {
                QDomNode n = nodes.at(j);
                QString curValue = n.attributes().namedItem("value").nodeValue();
                QString curInfo = n.attributes().namedItem("description").nodeValue();
                item->itemValues.append(curValue);
                item->itemInfos.append(curInfo);
            }
            m_configData.insert(item->ccp.toUInt(), item);
        }
    }
    generateUi();
}

quint8 CarConfigDialog::getCCPConfigValue(quint32 ccp)
{
    CarConfigItem *item = m_configData[ccp];
    if (item == nullptr) return 0;
    bool ok = false;
    for(auto &elem : item->itemValues) {
        if(elem == item->currentText) {
            return elem.toUInt();
        }
    }
	return 0;
}

void CarConfigDialog::generateUi()
{
    if (ui->scrollArea->widget() != nullptr) {
        delete ui->scrollArea->widget();
        ui->scrollArea->setWidget(nullptr);
    }
//    QScrollArea *area = new QScrollArea(this);
    QWidget *widget = new QWidget();
    QVBoxLayout *areaLayout = new QVBoxLayout(this);
    for (auto iter = m_configData.begin(); iter != m_configData.end(); iter++) {
       QGroupBox *groupBox = new QGroupBox;
//       QVBoxLayout *vlayout = new QVBoxLayout;

       QString typeName = iter.value()->itemName;
//       QLabel *label = new QLabel(iter.value()->ccp + " - " + typeName);
       groupBox->setTitle(iter.value()->ccp + " - " + typeName);
       QHBoxLayout *hlayout = new QHBoxLayout;
       QComboBox *cmbValueBox = new QComboBox;
       cmbValueBox->addItems(iter.value()->itemValues);
       cmbValueBox->setMaximumWidth(60);

       QComboBox *cmbInfoBox = new QComboBox;
       cmbInfoBox->addItems(iter.value()->itemInfos);
       cmbInfoBox->setMaximumWidth(480);

       cmbValueBox->setCurrentText(iter.value()->currentText);
       cmbInfoBox->setCurrentIndex(cmbValueBox->currentIndex());

       cmbValueBox->setObjectName(iter.value()->ccp);

       connect<void(QComboBox::*)(int)>(cmbInfoBox, &QComboBox::currentIndexChanged, cmbValueBox, &QComboBox::setCurrentIndex);
       connect<void(QComboBox::*)(int)>(cmbValueBox, &QComboBox::currentIndexChanged, cmbInfoBox, &QComboBox::setCurrentIndex);
       connect<void(QComboBox::*)(int)>(cmbValueBox, &QComboBox::currentIndexChanged, this, &CarConfigDialog::updateConfigValue);
       hlayout->addWidget(cmbValueBox);
       hlayout->addWidget(cmbInfoBox);

//       vlayout->addWidget(label);
//       vlayout->addItem(hlayout);

       groupBox->setLayout(hlayout);
       groupBox->adjustSize();
       areaLayout->addWidget(groupBox);
    }

    widget->setLayout(areaLayout);
    ui->scrollArea->setWidget(widget);
}

void CarConfigDialog::updateConfigValue(int value)
{
    Q_UNUSED(value);
    QComboBox *cmb = qobject_cast<QComboBox*>(sender());
    CarConfigItem *item = m_configData[cmb->objectName().toUInt()];
    if (item == nullptr) return;
    item->currentText = cmb->currentText();
}

void CarConfigDialog::on_buttonBox_accepted()
{
//    QSettings settings(m_configFile, QSettings::IniFormat);
//    if (!settings.isWritable()) return;
//    for (auto iter = m_configData.begin(); iter != m_configData.end(); iter++) {
//        if (iter.value() == nullptr) {
//            continue;
//        }
//        QString groupName = iter.value()->ccp;
//        settings.beginGroup(groupName);
//        settings.setValue(iniCurrentIndex, iter.value()->currentText);
//        settings.setValue(iniItemName, iter.value()->itemName);
//        settings.beginWriteArray(iniArrayName);
//        for (int i = 0; i < iter.value()->itemValues.size(); i++) {
//            QString value = iter.value()->itemValues.at(i);
//            QString info = iter.value()->itemInfos.at(i);
//            settings.setArrayIndex(i);
//            settings.setValue(iniValueName, value);
//            settings.setValue(iniInfoName, info);
//        }
//        settings.endArray();
//        settings.endGroup();
//    }
    this->hide();
}
