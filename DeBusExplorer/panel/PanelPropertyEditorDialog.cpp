#include "PanelPropertyEditorDialog.h"
#include "ui_PanelPropertyEditorDialog.h"
#include "dbdisplaydialog.h"
#include "panelsiganaldisplaydialog.h"
#include"lasaLog.h"
#include"GlobalDefine.h"
#include"radiobutton.h"
#include"imageitem.h"
#include<QTableWidgetItem>
#include<QPushButton>
#include<QColorDialog>
#include<QComboBox>
#include<QSpinBox>
#include<QFileDialog>
#include<QPixmap>
#include<QFontDialog>
#include<QLabel>
#include<QToolButton>
#include<QLineEdit>
#include<QCheckBox>

PanelPropertyEditorDialog::PanelPropertyEditorDialog(QWidget *module) :
    QDialog(),
    ui(new Ui::PanelPropertyEditorDialog)
{
    ui->setupUi(this);
    mp_module=module;
    setAttribute(Qt::WA_DeleteOnClose);
    setWindowFlags(Qt::WindowCloseButtonHint);
    setWindowFlags(windowFlags()|Qt::Widget);
    ui->tableWidget->horizontalHeader()->setSectionResizeMode(QHeaderView::ResizeToContents);
    ui->tableWidget->horizontalHeader()->setStretchLastSection(true);
    QTimer::singleShot(10,[&](){});
    setFocusPolicy(Qt::StrongFocus);

}

PanelPropertyEditorDialog::~PanelPropertyEditorDialog()
{
    delete ui;
}

void PanelPropertyEditorDialog::resizeToContent()
{
    ui->tableWidget->resizeRowsToContents();
    ui->tableWidget->resizeColumnsToContents();
    resize(ui->tableWidget->size());
}

void PanelPropertyEditorDialog::editBool(const QString &propName, const QString &displayValue, const bool &value,const QString &trueStr,const QString &falseStr)
{
    ui->tableWidget->insertRow(ui->tableWidget->rowCount());
    //第一列
    auto propItem=new QTableWidgetItem(displayValue);
    propItem->setData(Qt::UserRole,propName);
    propItem->setFlags(propItem->flags() & ~Qt::ItemIsSelectable & ~Qt::ItemIsEditable);
    propItem->setBackground(QBrush(QColor(230, 230, 230)));
    ui->tableWidget->setItem(ui->tableWidget->rowCount()-1,0,propItem);

    //第二列
    auto layout=new QHBoxLayout;
    layout->setMargin(0);
    layout->setSpacing(0);

    //    auto familyText=new QLabel;
    //    familyText->setSizePolicy(QSizePolicy(QSizePolicy::Expanding,QSizePolicy::Preferred));
    //    layout->addWidget(familyText);

    auto item=new QCheckBox(ui->tableWidget);
    item->setChecked(value);
    item->setSizePolicy(QSizePolicy(QSizePolicy::Preferred,QSizePolicy::Preferred));
    connect(item,&QCheckBox::stateChanged,[=](bool newValue)
    {
        auto tmp=propName;
        mp_module->setProperty(propItem->data(Qt::UserRole).toString().remove(' ').toLatin1().data(),newValue);
    });
    layout->addWidget(item);
    auto familyText0=new QLabel;
    familyText0->setSizePolicy(QSizePolicy(QSizePolicy::Expanding,QSizePolicy::Preferred));
    layout->addWidget(familyText0);
    layout->setStretch(0,1);
    layout->setStretch(1,0);
    layout->setStretch(2,1);
    auto cellWidget=new QWidget;
    cellWidget->setLayout(layout);
    cellWidget->setContentsMargins(4,0,0,0);
    ui->tableWidget->setCellWidget(ui->tableWidget->rowCount()-1,1,cellWidget);
}

void PanelPropertyEditorDialog::editInt(const QString &propName,
                                        const QString &displayValue,
                                        const int &value,
                                        const int &singleStep,
                                        const int &minimum,
                                        const int &maximum)
{
    ui->tableWidget->insertRow(ui->tableWidget->rowCount());
    //第一列
    auto propItem=new QTableWidgetItem(displayValue);
    propItem->setData(Qt::UserRole,propName);
    propItem->setFlags(propItem->flags() & ~Qt::ItemIsSelectable & ~Qt::ItemIsEditable);
    propItem->setBackground(QBrush(QColor(230, 230, 230)));
    ui->tableWidget->setItem(ui->tableWidget->rowCount()-1,0,propItem);

    //第二列
    if(propName==tr("Number Setting"))
    {
        auto spinBox=new QSpinBox(ui->tableWidget);
        spinBox->setMaximum(maximum);
        spinBox->setMinimum(minimum);
        spinBox->setSingleStep(singleStep);
        spinBox->setValue(value);
        connect(spinBox,QOverload<int>::of(&QSpinBox::valueChanged),[=](int boxValue)
        {
            RadioButton* bt=qobject_cast<RadioButton*>(mp_module.data()) ;
            auto tmp=propName;
            mp_module->setProperty(propItem->data(Qt::UserRole).toString().remove(' ').toLatin1().data(),boxValue);

            int changed=bt->getNumChange();

            if(changed>0)
            {
                auto addBt=bt->getAddedBt();
                for(auto& bs:addBt)
                {
                    int row = ui->tableWidget->rowCount();
                    ui->tableWidget->insertRow(row);

                    // 第一列：添加RadioButton

                    auto *radioButton = new QTableWidgetItem( bs->text());
                    radioButton->setFlags(propItem->flags() & ~Qt::ItemIsSelectable & ~Qt::ItemIsEditable);
                    radioButton->setBackground(QBrush(QColor(230, 230, 230)));
                    ui->tableWidget->setItem(row, 0, radioButton);

                    // 第二列：添加LineEdit用于输入
                    QLineEdit *lineEdit = new QLineEdit(ui->tableWidget);
                    ui->tableWidget->setCellWidget(row, 1, lineEdit);

                    connect(lineEdit, &QLineEdit::textChanged, [=](const QString &text)
                    {
                        bs->setProperty("value",text);
                    });
                }
            }
            if(changed<0)
            {
                while(changed++<0)
                {
                    ui->tableWidget->removeRow(ui->tableWidget->rowCount()-1);
                }

            }
        });
        ui->tableWidget->setCellWidget(ui->tableWidget->rowCount()-1,1,spinBox);
    }
    else
    {
        auto spinBox=new QSpinBox(ui->tableWidget);
        spinBox->setMaximum(maximum);
        spinBox->setMinimum(minimum);
        spinBox->setSingleStep(singleStep);
        spinBox->setValue(value);
        connect(spinBox,QOverload<int>::of(&QSpinBox::valueChanged),[=](int boxValue)
        {
            auto tmp=propName;
            mp_module->setProperty(propItem->data(Qt::UserRole).toString().remove(' ').toLatin1().data(),boxValue);
        });
        ui->tableWidget->setCellWidget(ui->tableWidget->rowCount()-1,1,spinBox);
    }
}





//void PanelPropertyEditorDialog::editLineEdit(const QString &propName,const QString &displayValue, const int &value)
//{
//    ui->tableWidget->insertRow(ui->tableWidget->rowCount());
//    //第一列
//    auto propItem=new QTableWidgetItem(displayValue);
//    propItem->setData(Qt::UserRole,propName);
//    propItem->setFlags(propItem->flags() & ~Qt::ItemIsSelectable & ~Qt::ItemIsEditable);
//    propItem->setBackground(QBrush(QColor(230, 230, 230)));
//    ui->tableWidget->setItem(ui->tableWidget->rowCount()-1,0,propItem);
//    //第二列
//    auto lineEdit = new QLineEdit(ui->tableWidget);
//    lineEdit->setText(QString::number(value));
//    QString namevalue=propName;
//    QStringList parts = namevalue.split(QRegExp("\\s+"), Qt::SkipEmptyParts);
//    int lastNumber=parts.last().toInt();
//    connect(lineEdit, &QLineEdit::textChanged, [=](const QString &text)
//    {
//        RadioButton* bt=qobject_cast<RadioButton*>(mp_module.data()) ;
//        if (lastNumber==0)
//            bt->setRValue(1,text);
//        else
//            bt->setRValue(lastNumber,text);
//    });
//    ui->tableWidget->setCellWidget(ui->tableWidget->rowCount()-1,1,lineEdit);
//}

//void PanelPropertyEditorDialog::editLineEdit2(const QString &propName,
//                                              const QString &displayValue,
//                                              const QString &value)
//{
//    ui->tableWidget->insertRow(ui->tableWidget->rowCount());
//    //第一列
//    auto propItem=new QTableWidgetItem(displayValue);
//    propItem->setData(Qt::UserRole,propName);
//    propItem->setFlags(propItem->flags() & ~Qt::ItemIsSelectable & ~Qt::ItemIsEditable);
//    propItem->setBackground(QBrush(QColor(230, 230, 230)));
//    ui->tableWidget->setItem(ui->tableWidget->rowCount()-1,0,propItem);
//    //第二列
//    auto lineEdit = new QLineEdit(ui->tableWidget);
//    lineEdit->setText(value);
//    QString namevalue=propName;
//    QStringList parts = namevalue.split(QRegExp("\\s+"), Qt::SkipEmptyParts);
//    int lastNumber=parts.last().toInt();
//    connect(lineEdit, &QLineEdit::textChanged, [=](const QString &text)
//    {
//        RadioButton* bt=qobject_cast<RadioButton*>(mp_module.data()) ;
//        if (lastNumber==0)
//            bt->m_radioButtons[0]->setText(text);
//        else
//            bt->m_radioButtons[lastNumber-1]->setText(text);
//    });
//    ui->tableWidget->setCellWidget(ui->tableWidget->rowCount()-1,1,lineEdit);
//}

void PanelPropertyEditorDialog::editPath(const QString &propName, const QString &displayValue,const QString &value)
{
    ui->tableWidget->insertRow(ui->tableWidget->rowCount());
    //第一列
    auto propItem=new QTableWidgetItem(displayValue);
    propItem->setData(Qt::UserRole,propName);
    propItem->setFlags(propItem->flags() & ~Qt::ItemIsSelectable & ~Qt::ItemIsEditable);
    propItem->setBackground(QBrush(QColor(230, 230, 230)));
    ui->tableWidget->setItem(ui->tableWidget->rowCount()-1,0,propItem);
    //第二列
    auto layout = new QHBoxLayout;
    layout->setMargin(0);
    layout->setSpacing(0);

    // 创建一个QLabel来显示图片路径
    QString picturename;
    if(value=="")
    {
        picturename=tr("No image selected");
    }
    else
        picturename=value;
    auto imagePathLabel = new QLabel(picturename);
    imagePathLabel->setSizePolicy(QSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred));
    layout->addWidget(imagePathLabel);

    // 创建一个QPushButton来触发文件选择
    auto selectImageButton = new QToolButton(ui->tableWidget);
    selectImageButton->setText("..."); // 或者使用setIcon()来设置一个图标
    auto font=selectImageButton->font();
    font.setPointSize(font.pointSize()*2);
    selectImageButton->setFont(font);
    selectImageButton->setSizePolicy(QSizePolicy(QSizePolicy::Minimum, QSizePolicy::Preferred));
    connect(selectImageButton, &QToolButton::clicked, [=]()
    {
        QString filePath = QFileDialog::getOpenFileName(nullptr, tr("Select Image"), "", tr("Image Files (*.png *.jpg *.jpeg *.bmp)"));
        if (!filePath.isEmpty())
        {
            QFileInfo fileInfo(filePath);
            QString fileName = fileInfo.fileName();
            imagePathLabel->setText(fileName);
            ImageItem* it=qobject_cast<ImageItem*>(mp_module.data());
            it->setMap(propName,filePath);
        }
    });

    selectImageButton->setSizePolicy(QSizePolicy(QSizePolicy::Minimum, QSizePolicy::Preferred));
    layout->addWidget(selectImageButton);

    // 设置stretch因子，让图片路径标签占据更多空间
    layout->setStretch(0, 1); // 让imagePathLabel（索引0）占据更多空间

    // 创建一个QWidget作为容器，并设置布局
    auto cellWidget = new QWidget;
    cellWidget->setLayout(layout);

    // 将QWidget设置为表格的单元格内容
    ui->tableWidget->setCellWidget(ui->tableWidget->rowCount()-1, 1, cellWidget);
}

void PanelPropertyEditorDialog::editCheck(const QString &propName,const QString &displayValue, const QStringList &map,const QString &value)
{
    ui->tableWidget->insertRow(ui->tableWidget->rowCount());
    //第一列
    auto propItem=new QTableWidgetItem(displayValue);
    propItem->setData(Qt::UserRole,propName);
    propItem->setFlags(propItem->flags() & ~Qt::ItemIsSelectable & ~Qt::ItemIsEditable);
    propItem->setBackground(QBrush(QColor(230, 230, 230)));
    ui->tableWidget->setItem(ui->tableWidget->rowCount()-1,0,propItem);

    //第二列
    auto checkvalue=new QComboBox(ui->tableWidget);
    for(int i=0;i<map.size();i++)
    {
        QString item=map.at(i);
        if(item.contains(']'))
        {
            int endIndex = item.indexOf(']');
            // 提取数字部分（包括'['但不包括']'）
            QString numberPart = item.mid(1, endIndex - 1);
            checkvalue->addItem(map.at(i),numberPart.toInt());
        }
        else
        {
            checkvalue->addItem(item,item.toInt());
        }
    }
    checkvalue->setCurrentText(value);
    connect(checkvalue, QOverload<int>::of(&QComboBox::currentIndexChanged), [=](int curIndex)
    {
        int userDataValue = checkvalue->itemData(curIndex).toInt();
        mp_module->setProperty(propItem->data(Qt::UserRole).toString().remove(' ').toLatin1().data(),userDataValue);
    });
    ui->tableWidget->setCellWidget(ui->tableWidget->rowCount()-1,1,checkvalue);
}

void PanelPropertyEditorDialog::editMap(const QString &propName,const QString &displayValue,QMap<QString, double> &map)
{
    //第一列
    auto propItem=new QTableWidgetItem(displayValue);
    propItem->setData(Qt::UserRole,propName);
    propItem->setFlags(propItem->flags() & ~Qt::ItemIsSelectable & ~Qt::ItemIsEditable);
    propItem->setBackground(QBrush(QColor(230, 230, 230)));
    ui->tableWidget->setItem(ui->tableWidget->rowCount()-1,0,propItem);
    //第二列
    auto layout=new QHBoxLayout;
    layout->setMargin(0);
    layout->setSpacing(0);

    auto comBox{new QComboBox};
    for(auto i{map.cbegin()};i!=map.cend();++i)
    {
        comBox->addItem(i.key(),i.value());
    }
    comBox->setSizePolicy(QSizePolicy(QSizePolicy::Expanding,QSizePolicy::Preferred));
    layout->addWidget(comBox);

    auto colorButton=new QToolButton(ui->tableWidget);
    colorButton->setIcon(QIcon{":/resource/images/mainwindow/newWorkSpace_.svg"});
    colorButton->setSizePolicy(QSizePolicy(QSizePolicy::Minimum,QSizePolicy::Preferred));
    layout->addWidget(colorButton);
    layout->setStretch(0,1);
    layout->setStretch(1,0);
    auto cellWidget=new QWidget;
    cellWidget->setLayout(layout);
    ui->tableWidget->setCellWidget(ui->tableWidget->rowCount()-1,1,cellWidget);
}

void PanelPropertyEditorDialog::editDouble(const QString &propName,const QString &displayValue, const double &value, const double &singleStep, const double &minimum, const double &maximum)
{
    ui->tableWidget->insertRow(ui->tableWidget->rowCount());
    //第一列
    auto propItem=new QTableWidgetItem(displayValue);
    propItem->setData(Qt::UserRole,propName);
    propItem->setFlags(propItem->flags() & ~Qt::ItemIsSelectable & ~Qt::ItemIsEditable);
    propItem->setBackground(QBrush(QColor(230, 230, 230)));
    ui->tableWidget->setItem(ui->tableWidget->rowCount()-1,0,propItem);

    //第二列
    auto spinBox=new QDoubleSpinBox(ui->tableWidget);
    spinBox->setMaximum(maximum);
    spinBox->setMinimum(minimum);
    spinBox->setSingleStep(singleStep);
    spinBox->setValue(value);
    connect(spinBox,QOverload<double>::of(&QDoubleSpinBox::valueChanged),[=](double boxValue)
    {
        auto tmp=propName;
        mp_module->setProperty(propItem->data(Qt::UserRole).toString().remove(' ').toLatin1().data(),boxValue);
    });
    ui->tableWidget->setCellWidget(ui->tableWidget->rowCount()-1,1,spinBox);
}

void PanelPropertyEditorDialog::editStr(const QString &propName,
                                        const QString &displayValue,
                                        const QString &value,
                                        bool displayOnly)
{
    ui->tableWidget->insertRow(ui->tableWidget->rowCount());
    //第一列
    auto propItem=new QTableWidgetItem(displayValue);
    propItem->setData(Qt::UserRole,propName);
    propItem->setFlags(propItem->flags() & ~Qt::ItemIsSelectable & ~Qt::ItemIsEditable);
    propItem->setBackground(QBrush(QColor(230, 230, 230)));
    ui->tableWidget->setItem(ui->tableWidget->rowCount()-1,0,propItem);
    //第二列
    if(propName==tr("Image"))
    {
        auto layout = new QHBoxLayout;
        layout->setMargin(0);
        layout->setSpacing(0);

        QString picturename;
        if(value=="")
        {
            picturename=tr("No image selected");
        }
        else
            picturename=value;
        auto imagePathLabel = new QLabel(picturename);
        imagePathLabel->setSizePolicy(QSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred));
        layout->addWidget(imagePathLabel);

        // 创建一个QPushButton来触发文件选择
        auto selectImageButton = new QToolButton(ui->tableWidget);
        selectImageButton->setText("..."); // 或者使用setIcon()来设置一个图标
        auto font=selectImageButton->font();
        font.setPointSize(font.pointSize()*2);
        selectImageButton->setFont(font);
        selectImageButton->setSizePolicy(QSizePolicy(QSizePolicy::Minimum, QSizePolicy::Preferred));
        connect(selectImageButton, &QToolButton::clicked, [=]() {
            QString filePath = QFileDialog::getOpenFileName(nullptr, tr("Select Image"), "", tr("Image Files (*.png *.jpg *.jpeg *.bmp)"));
            if (!filePath.isEmpty()) {
                QFileInfo fileInfo(filePath);
                QString fileName = fileInfo.fileName();
                imagePathLabel->setText(fileName);
                auto tmp=propName;
                mp_module->setProperty(tmp.remove(' ').toLatin1().data(),filePath);
            }
        });
        selectImageButton->setSizePolicy(QSizePolicy(QSizePolicy::Minimum, QSizePolicy::Preferred));
        layout->addWidget(selectImageButton);

        // 设置stretch因子，让图片路径标签占据更多空间
        layout->setStretch(0, 1); // 让imagePathLabel（索引0）占据更多空间

        // 创建一个QWidget作为容器，并设置布局
        auto cellWidget = new QWidget;
        cellWidget->setLayout(layout);

        // 将QWidget设置为表格的单元格内容
        ui->tableWidget->setCellWidget(ui->tableWidget->rowCount()-1, 1, cellWidget);
    }
    //    else if(propName==tr("Transparency"))
    //    {

    //        // 初始化QSlider并设置其范围和值变化时的响应
    //        auto transparencySlider = new QSlider(Qt::Horizontal, ui->tableWidget);
    //        transparencySlider->setMinimum(0); // 0% 透明度
    //        transparencySlider->setMaximum(100); // 100% 透明度（即完全不透明）
    //        transparencySlider->setValue(100); // 默认完全不透明
    //        connect(transparencySlider, &QSlider::valueChanged, [=](int value)
    //        {
    //            double opacity = static_cast<double>(value) / 100.0; // 将百分比转换为0.0-1.0的范围
    //            auto tmp=propName;
    //            mp_module->setProperty(tmp.remove(' ').toLatin1().data(), opacity);

    //        });
    //        ui->tableWidget->setCellWidget(ui->tableWidget->rowCount()-1,1,transparencySlider);
    //    }
    else if(propName==tr("CurrentTime"))
    {
        auto timeButton=new QPushButton(tr("display"),ui->tableWidget);
        connect(timeButton,&QPushButton::clicked,[this,propName]()
        {
            auto tmp=propName;
            mp_module->setProperty(tmp.remove(' ').toLatin1().data(),1);
        });

        ui->tableWidget->setCellWidget(ui->tableWidget->rowCount()-1,1,timeButton);

    }
    else if(propName==tr("Timer"))
    {
        auto timerButton=new QPushButton(tr("Start/Stop"),ui->tableWidget);
        connect(timerButton,&QPushButton::clicked,[=]()
        {
            auto tmp=propName;
            mp_module->setProperty(tmp.remove(' ').toLatin1().data(),1);
        });

        ui->tableWidget->setCellWidget(ui->tableWidget->rowCount()-1,1,timerButton);
    }
    else if(propName==tr("Mode group"))
    {
        auto modegroup=new QComboBox(ui->tableWidget);
        modegroup->addItem("CurrentTime", 1);
        modegroup->addItem("Timer", 2);
        modegroup->addItem("Timing",3);
        QString propertyName = propItem->data(Qt::UserRole).toString().remove(' ').toLatin1().data();
        int currentValue = mp_module->property(propertyName.toStdString().c_str()).toInt();
        modegroup->setCurrentIndex(currentValue - 1); // 索引从0开始，数据从1开始
        ui->tableWidget->setCellWidget(ui->tableWidget->rowCount() - 1, 1, modegroup);
        connect(modegroup, QOverload<int>::of(&QComboBox::currentIndexChanged), [=](int curIndex)
        {
            mp_module->setProperty(propertyName.toStdString().c_str(), curIndex + 1);
            if (curIndex == 2) { // Timing被选中
                int rowCount = ui->tableWidget->rowCount();
                // 假设我们想在最后一行之前插入新行
                // 但首先检查这些行是否已经存在
                bool startRowExists = false;
                bool endRowExists = false;
                for (int i = 0; i < rowCount; ++i) {
                    if (ui->tableWidget->item(i, 0) && ui->tableWidget->item(i, 0)->text() == tr("延迟开始")) {
                        startRowExists = true;
                    }
                    if (ui->tableWidget->item(i, 0) && ui->tableWidget->item(i, 0)->text() == tr("延迟结束")) {
                        endRowExists = true;
                    }
                }
                // 如果这些行不存在，则添加它们
                if (!startRowExists) {
                    ui->tableWidget->insertRow(rowCount); // 在最后一行之前插入
                    QTableWidgetItem *startLabel = new QTableWidgetItem(tr("延迟开始"));
                    ui->tableWidget->setItem(rowCount - 2, 0, startLabel);
                    QLineEdit *startTimeEdit = new QLineEdit(ui->tableWidget);
                    ui->tableWidget->setCellWidget(rowCount - 2, 1, startTimeEdit);
                }
                if (!endRowExists) {
                    ui->tableWidget->insertRow(rowCount); // 现在是在新的最后一行插入
                    QTableWidgetItem *endLabel = new QTableWidgetItem(tr("延迟结束"));
                    ui->tableWidget->setItem(rowCount - 1, 0, endLabel);
                    QLineEdit *endTimeEdit = new QLineEdit(ui->tableWidget);
                    ui->tableWidget->setCellWidget(rowCount - 1, 1, endTimeEdit);
                }
            }
        });
    }
    else
    {
        auto valueItem=new QTableWidgetItem(value);
        if(displayOnly)
        {
            valueItem->setFlags(valueItem->flags() & ~Qt::ItemIsSelectable & ~Qt::ItemIsEditable);
            valueItem->setBackground(QBrush(QColor(230, 230, 230)));
        }
        ui->tableWidget->setItem(ui->tableWidget->rowCount()-1,1,valueItem);
    }
}

void PanelPropertyEditorDialog::editColor(const QString &propName,
                                          const QString &displayValue,
                                          const QColor originalValue,
                                          const QString &colorName,
                                          bool displayOnly)
{
    ui->tableWidget->insertRow(ui->tableWidget->rowCount());
    //第一列
    auto propItem=new QTableWidgetItem(displayValue);
    propItem->setData(Qt::UserRole,propName);
    propItem->setFlags(propItem->flags() & ~Qt::ItemIsSelectable & ~Qt::ItemIsEditable);
    propItem->setBackground(QBrush(QColor(230, 230, 230)));
    ui->tableWidget->setItem(ui->tableWidget->rowCount()-1,0,propItem);
    //第二列
    if(displayOnly)
    {
        auto valueItem=new QTableWidgetItem(colorName);
        valueItem->setFlags(valueItem->flags() & ~Qt::ItemIsEditable); // 设置为不可编辑
        QPixmap pixmap(16, 16); // 创建一个16x16的像素图
        pixmap.fill(originalValue); // 填充颜色
        QIcon icon(pixmap);
        valueItem->setIcon(icon);
        ui->tableWidget->setItem(ui->tableWidget->rowCount()-1,1,valueItem);
    }
    else
    {
        auto layout=new QHBoxLayout;
        layout->setMargin(0);
        layout->setSpacing(0);
        auto signalText=new QLabel;
        QPixmap pixmap(16, 16); // 创建一个16x16的像素图
        pixmap.fill(originalValue); // 填充颜色
        signalText->setPixmap(pixmap);
        signalText->setAlignment(Qt::AlignLeft|Qt::AlignVCenter);
        signalText->setSizePolicy(QSizePolicy(QSizePolicy::Expanding,QSizePolicy::Preferred));
        layout->addWidget(signalText);
        auto colorButton=new QToolButton;
        m_selectedColor=originalValue;
        colorButton->setText(tr("..."));
        auto font=colorButton->font();
        font.setPointSize(font.pointSize()*2);
        colorButton->setFont(font);
        colorButton->setSizePolicy(QSizePolicy(QSizePolicy::Minimum,QSizePolicy::Preferred));
        layout->addWidget(colorButton);
        layout->setStretch(0,1);
        layout->setStretch(1,0);
        auto cellWidget=new QWidget;
        cellWidget->setLayout(layout);
        cellWidget->setContentsMargins(4,0,0,0);
        connect(colorButton,&QPushButton::clicked,[&,signalText,propItem,propName]()
        {
            QColor m_selectedColor;
            m_selectedColor.setAlpha(255);
            QColorDialog m_colorDialog;
            m_colorDialog.setCurrentColor(m_selectedColor);
            m_colorDialog.setOption(QColorDialog::ShowAlphaChannel);
            m_colorDialog.setWindowFlags(m_colorDialog.windowFlags()|Qt::WindowStaysOnTopHint);
            m_colorDialog.setWindowTitle(propName);
            m_colorDialog.move(pos().x()+width()-m_colorDialog.width()+60,pos().y());

            if(m_colorDialog.exec()==QDialog::Accepted)
            {
                m_selectedColor=m_colorDialog.selectedColor();
                QPixmap pixmap(16, 16); // 创建一个16x16的像素图
                pixmap.fill(m_selectedColor); // 填充颜色
                signalText->setPixmap(pixmap);

                QString propertyName = propItem->data(Qt::UserRole).toString();
                emit colorChanged(propertyName, m_selectedColor);

                mp_module->setProperty(propertyName.remove(' ').toLatin1().data(),m_selectedColor);
            }
        });
        ui->tableWidget->setCellWidget(ui->tableWidget->rowCount()-1,1,cellWidget);
    }
}

//void PanelPropertyEditorDialog::editFont(const QString &propName, const QString &displayValue, const QFont &originalValue, const QString &colorName, bool displayOnly)
//{

//}

void PanelPropertyEditorDialog::editEnum(const QString &propName,
                                         const QString &displayValue,
                                         const QString curValue,
                                         const QMap<QString,int> valueMap)
{
    ui->tableWidget->insertRow(ui->tableWidget->rowCount());
    //第一列
    auto propItem=new QTableWidgetItem(displayValue);
    propItem->setData(Qt::UserRole,propName);
    propItem->setFlags(propItem->flags() & ~Qt::ItemIsSelectable & ~Qt::ItemIsEditable);
    propItem->setBackground(QBrush(QColor(230, 230, 230)));
    ui->tableWidget->setItem(ui->tableWidget->rowCount()-1, 0, propItem);

    //第二列
    auto comboBox=new QComboBox(ui->tableWidget);
    foreach(auto item,valueMap.keys())
    {
        comboBox->addItem(item,valueMap.value(item));
    }
    //comboBox->addItems(displayValueList);
    ui->tableWidget->setCellWidget(ui->tableWidget->rowCount()-1,1,comboBox);
    comboBox->setCurrentText(curValue);
    connect(comboBox,QOverload<int>::of(&QComboBox::currentIndexChanged),[=](int curIndex)
    {
        mp_module->setProperty(propItem->data(Qt::UserRole).toString().remove(' ').toLatin1().data(),
                               comboBox->itemData(curIndex).toInt());

        //增加特殊刷新（jyq）
        if(propName == tr("Timer Mode"))
            emit refresh();
    });
}

void PanelPropertyEditorDialog::editColorEnum(const QString &propName, const QString &displayValue,const QColor &color, const QString curValue, const QStringList &valueList)
{
    ui->tableWidget->insertRow(ui->tableWidget->rowCount());
    //第一列
    auto propItem=new QTableWidgetItem(displayValue);
    propItem->setData(Qt::UserRole,propName);
    propItem->setFlags(propItem->flags() & ~Qt::ItemIsSelectable & ~Qt::ItemIsEditable);
    propItem->setBackground(QBrush(QColor(230, 230, 230)));
    QPixmap pixmap(16, 16); // 创建一个16x16的像素图
    pixmap.fill(color); // 填充颜色
    QIcon icon(pixmap);
    propItem->setIcon(icon);
    ui->tableWidget->setItem(ui->tableWidget->rowCount()-1, 0, propItem);

    //第二列
    auto comboBox=new QComboBox(ui->tableWidget);
    comboBox->addItems(valueList);
    //    comboBox->setCurrentText(curValue);
    comboBox->setCurrentIndex(curValue.toInt());
    ui->tableWidget->setCellWidget(ui->tableWidget->rowCount()-1,1,comboBox);
    connect(comboBox,QOverload<int>::of(&QComboBox::currentIndexChanged),[=](int curIndex)
    {
        mp_module->setProperty(propItem->data(Qt::UserRole).toString().remove(' ').toLatin1().data(),
                               curIndex);
    });
}

void PanelPropertyEditorDialog::showStrList(const QString &propName, const QString &displayValue,const QString curValue, const QStringList &valueList)
{
    ui->tableWidget->insertRow(ui->tableWidget->rowCount());
    //第一列
    auto propItem=new QTableWidgetItem(displayValue);
    propItem->setData(Qt::UserRole,propName);
    propItem->setFlags(propItem->flags() & ~Qt::ItemIsSelectable & ~Qt::ItemIsEditable);
    propItem->setBackground(QBrush(QColor(230, 230, 230)));
    ui->tableWidget->setItem(ui->tableWidget->rowCount()-1, 0, propItem);
    //第二列
    auto comboBox=new QComboBox(ui->tableWidget);
    comboBox->addItems(valueList);
    comboBox->setCurrentText(curValue);
    ui->tableWidget->setCellWidget(ui->tableWidget->rowCount()-1,1,comboBox);
}

void PanelPropertyEditorDialog::editStrList(const QString &propName, const QString &displayName, const QString curValue, const QStringList &valueList)
{
    ui->tableWidget->insertRow(ui->tableWidget->rowCount());
    auto propItem=new QTableWidgetItem(displayName);
    propItem->setData(Qt::UserRole,propName);
    propItem->setFlags(propItem->flags() & ~Qt::ItemIsSelectable & ~Qt::ItemIsEditable);
    propItem->setBackground(QBrush(QColor(230, 230, 230)));
    ui->tableWidget->setItem(ui->tableWidget->rowCount()-1, 0, propItem);
    auto comboBox=new QComboBox(ui->tableWidget);
    comboBox->addItems(valueList);
    comboBox->setCurrentText(curValue);
    ui->tableWidget->setCellWidget(ui->tableWidget->rowCount()-1,1,comboBox);
    connect(comboBox,QOverload<int>::of(&QComboBox::currentIndexChanged),[=](int curIndex)
    {
        mp_module->setProperty(propItem->data(Qt::UserRole).toString().remove(' ').toLatin1().data(),
                               curIndex);
    });
}

void PanelPropertyEditorDialog::insertSplitLine(const QString &lineName)
{
    ui->tableWidget->insertRow(ui->tableWidget->rowCount());
    QTableWidgetItem *item = new QTableWidgetItem(lineName);
    item->setBackground(QBrush(DYColor));
    item->setForeground(QBrush(Qt::white));
    // 设置为不可选中、不可编辑、不可启用
    item->setFlags(item->flags()&
                   ~Qt::ItemIsSelectable&
                   ~Qt::ItemIsEditable&
                   ~Qt::ItemIsEnabled);
    // 设置这个单元格到第一列
    ui->tableWidget->setItem(ui->tableWidget->rowCount()-1, 0, item);
    auto font=item->font();
    auto pointSize=font.pointSize()+3;
    font.setPointSize(pointSize);
    font.setBold(true);
    item->setFont(font);
    // 合并这一行的所有列单元格
    ui->tableWidget->setSpan(ui->tableWidget->rowCount()-1, 0, 1, ui->tableWidget->columnCount());
}

void PanelPropertyEditorDialog::editFont(const QString &propName, const QString &displayValue,const QFont &originalValue)
{
    ui->tableWidget->insertRow(ui->tableWidget->rowCount());
    //第一列
    auto propItem=new QTableWidgetItem(displayValue);
    propItem->setData(Qt::UserRole,propName);
    propItem->setFlags(propItem->flags() & ~Qt::ItemIsSelectable & ~Qt::ItemIsEditable);
    propItem->setBackground(QBrush(QColor(230, 230, 230)));
    ui->tableWidget->setItem(ui->tableWidget->rowCount()-1,0,propItem);
    auto layout=new QHBoxLayout;
    layout->setMargin(0);
    layout->setSpacing(0);

    auto familyText=new QLabel(originalValue.family());
    familyText->setSizePolicy(QSizePolicy(QSizePolicy::Expanding,QSizePolicy::Preferred));
    layout->addWidget(familyText);

    auto fontButton=new QToolButton(ui->tableWidget);
    connect(fontButton,&QToolButton::clicked,[=]()
    {
        QFontDialog fontDialog(originalValue);
        fontDialog.setWindowFlags(fontDialog.windowFlags()|Qt::WindowStaysOnTopHint);
        fontDialog.setWindowTitle(propName);
        fontDialog.move(pos().x()-(fontDialog.width()-width()),pos().y());
        if(fontDialog.exec()==QDialog::Accepted)
        {
            familyText->setText(fontDialog.selectedFont().family());
            mp_module->setProperty(propItem->data(Qt::UserRole).toString().remove(' ').toLatin1().data(),fontDialog.selectedFont());
        }
    });
    fontButton->setText(tr("..."));
    auto font=fontButton->font();
    font.setPointSize(font.pointSize()*2);
    fontButton->setFont(font);
    fontButton->setSizePolicy(QSizePolicy(QSizePolicy::Minimum,QSizePolicy::Preferred));
    layout->addWidget(fontButton);
    layout->setStretch(1,0);
    layout->setStretch(0,1);
    auto cellWidget=new QWidget;
    cellWidget->setLayout(layout);
    ui->tableWidget->setCellWidget(ui->tableWidget->rowCount()-1,1,cellWidget);
}

void PanelPropertyEditorDialog::editStrByChoose(const QString &propName,const QString &displayValue, const QString &value,const bool &isSignal,const bool &hideLabel)
{
    ui->tableWidget->insertRow(ui->tableWidget->rowCount());
    //第一列
    auto propItem=new QTableWidgetItem(displayValue);
    propItem->setData(Qt::UserRole,propName);
    propItem->setFlags(propItem->flags() & ~Qt::ItemIsSelectable & ~Qt::ItemIsEditable);
    propItem->setBackground(QBrush(QColor(230, 230, 230)));
    ui->tableWidget->setItem(ui->tableWidget->rowCount()-1,0,propItem);
    //第二列
    auto layout=new QHBoxLayout;
    layout->setMargin(0);
    layout->setSpacing(0);
    if(!hideLabel)
    {
        auto signalText=new QLabel(value);
        signalText->setSizePolicy(QSizePolicy(QSizePolicy::Expanding,QSizePolicy::Preferred));
        layout->addWidget(signalText);
    }
    auto colorButton=new QToolButton(ui->tableWidget);
    colorButton->setText(tr("..."));
    auto font=colorButton->font();
    font.setPointSize(font.pointSize()*2);
    colorButton->setFont(font);
    colorButton->setSizePolicy(QSizePolicy(QSizePolicy::Minimum,QSizePolicy::Preferred));
    layout->addWidget(colorButton);
    layout->setStretch(0,1);
    layout->setStretch(1,0);
    auto cellWidget=new QWidget;
    cellWidget->setLayout(layout);
    if(propName=="Signal Group" || propName=="Symbol"/*|| propName=="Play Signal"|| propName=="Next Signal"|| propName=="Volume Signal"*/)
    {
        connect(colorButton,&QToolButton::clicked,[=]()
        {
            emit openPanelSiganelSelect();
        });
    }
    else
    {
        connect(colorButton,&QToolButton::clicked,[=]()
        {
            auto tmp=propName;
            mp_module->setProperty(tmp.remove(' ').toLatin1().data(),1);
        });
    }

    ui->tableWidget->setCellWidget(ui->tableWidget->rowCount()-1,1,cellWidget);
}

void PanelPropertyEditorDialog::clearContent()
{
    while (ui->tableWidget->rowCount()>0)
    {
        ui->tableWidget->removeRow(ui->tableWidget->rowCount()-1);
    }
}

void PanelPropertyEditorDialog::closeEvent(QCloseEvent *event)
{
    emit closed();
    return QDialog::closeEvent(event);
}

int PanelPropertyEditorDialog::getTableRowCount() const
{
    return ui->tableWidget->rowCount();
}

void PanelPropertyEditorDialog::on_tableWidget_itemChanged(QTableWidgetItem *item)
{
    if(item->column()!=1)
        return;
    auto propName=ui->tableWidget->item(item->row(),0)->data(Qt::UserRole).toString().remove(' ');
    auto value=item->text();
    mp_module->setProperty(propName.toLatin1().data(),value);
}


