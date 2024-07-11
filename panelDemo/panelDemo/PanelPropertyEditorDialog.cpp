#include "PanelPropertyEditorDialog.h"
#include "ui_PanelPropertyEditorDialog.h"
#include"lasaLog.h"
#include<QTableWidgetItem>
#include<QPushButton>
#include<QColorDialog>
#include<QComboBox>
#include<QSpinBox>
#include<QFileDialog>
#include<QPixmap>
#include<QTimer>
#include<QLineEdit>
#include<QRadioButton>
#include "radiobutton.h"
//bool timerIsRunning = false;
//bool timercountIsRunning=false;
PanelPropertyEditorDialog::PanelPropertyEditorDialog(QWidget *module) :
    QDialog(),
    ui(new Ui::PanelPropertyEditorDialog)
{
    ui->setupUi(this);
    mp_module=module;
    setWindowFlags(Qt::WindowCloseButtonHint);
    ui->tableWidget->horizontalHeader()->setStretchLastSection(true);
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

void PanelPropertyEditorDialog::editInt(const QString &propName, const int &value,const int &singleStep, const int &minimum, const int &maximum)
{
    ui->tableWidget->insertRow(ui->tableWidget->rowCount());
    //第一列
    auto propItem=new QTableWidgetItem(propName);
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
            auto tmp=propName;
            mp_module->setProperty(propItem->data(Qt::UserRole).toString().remove(' ').toLatin1().data(),boxValue);

                int currentRowCount = ui->tableWidget->rowCount();
                int minRowCount = 11;
                if (currentRowCount > minRowCount + boxValue)
                {
                        for (int i = 0; i < currentRowCount - (minRowCount + boxValue); ++i) {
                            ui->tableWidget->removeRow(currentRowCount - 1);
                            --currentRowCount;
                        }
                 }
                 else if (currentRowCount < minRowCount + boxValue)
                   {// 根据新的boxValue添加新行
                   for (int i = currentRowCount; i < minRowCount + boxValue; ++i)
                   {
                       int row = ui->tableWidget->rowCount();
                       ui->tableWidget->insertRow(row);

                       // 第一列：添加RadioButton

                       auto *radioButton = new QTableWidgetItem(QString("RadioButton %1").arg(i-minRowCount + 1));
                       radioButton->setFlags(propItem->flags() & ~Qt::ItemIsSelectable & ~Qt::ItemIsEditable);
                       radioButton->setBackground(QBrush(QColor(230, 230, 230)));
                       ui->tableWidget->setItem(row, 0, radioButton);

                       // 第二列：添加LineEdit用于输入
                       QLineEdit *lineEdit = new QLineEdit(ui->tableWidget);
                       ui->tableWidget->setCellWidget(row, 1, lineEdit);

                       connect(lineEdit, &QLineEdit::textChanged, [=](const QString &text)
                       {
                          RadioButton* bt=qobject_cast<RadioButton*>(mp_module.data()) ;
                          bt->setRValue(row-minRowCount+1,text);
                       });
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

void PanelPropertyEditorDialog::editLineEdit(const QString &propName, const QString &value)
{
    ui->tableWidget->insertRow(ui->tableWidget->rowCount());
    //第一列
    auto propItem=new QTableWidgetItem(propName);
    propItem->setData(Qt::UserRole,propName);
    propItem->setFlags(propItem->flags() & ~Qt::ItemIsSelectable & ~Qt::ItemIsEditable);
    propItem->setBackground(QBrush(QColor(230, 230, 230)));
    ui->tableWidget->setItem(ui->tableWidget->rowCount()-1,0,propItem);
    //第二列
    auto lineEdit = new QLineEdit(ui->tableWidget);
    lineEdit->setText(value);
    int row = ui->tableWidget->rowCount();
    int minRowCount = 11;
    connect(lineEdit, &QLineEdit::textChanged, [=](const QString &text)
    {
       RadioButton* bt=qobject_cast<RadioButton*>(mp_module.data()) ;
       bt->setRValue(row-minRowCount,text);
    });
    ui->tableWidget->setCellWidget(ui->tableWidget->rowCount()-1,1,lineEdit);

}

void PanelPropertyEditorDialog::editStr(const QString &propName, const QString &value,bool displayOnly)
{
    ui->tableWidget->insertRow(ui->tableWidget->rowCount());
    //第一列
    auto propItem=new QTableWidgetItem(propName);
    propItem->setData(Qt::UserRole,propName);
    propItem->setFlags(propItem->flags() & ~Qt::ItemIsSelectable & ~Qt::ItemIsEditable);
    propItem->setBackground(QBrush(QColor(230, 230, 230)));
    ui->tableWidget->setItem(ui->tableWidget->rowCount()-1,0,propItem);
    //第二列
    if(propName==tr("Signal"))
    {
        auto colorButton=new QPushButton(tr("Chose"),ui->tableWidget);
        connect(colorButton,&QPushButton::clicked,[=]()
        {
            auto colorDialog=new QColorDialog(value);
            colorDialog->setWindowTitle(propName);
            colorDialog->move(QCursor::pos());
            colorDialog->exec();
            auto promColor=colorDialog->selectedColor();
            auto tmp=propName;
            mp_module->setProperty(tmp.remove(' ').toLatin1().data(),promColor);
        });
        ui->tableWidget->setCellWidget(ui->tableWidget->rowCount()-1,1,colorButton);
    }
    else if(propName==tr("Image"))
    {
        auto pictureButton=new QPushButton(tr("path"),ui->tableWidget);
        connect(pictureButton,&QPushButton::clicked,[=]()
        {

          QString imagePath = QFileDialog::getOpenFileName(this,"Open Image File",QDir::currentPath(),"Images (*.png *.xpm *.jpg)");
          auto tmp=propName;
          mp_module->setProperty(tmp.remove(' ').toLatin1().data(),imagePath);

        });
        ui->tableWidget->setCellWidget(ui->tableWidget->rowCount()-1,1,pictureButton);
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
//    else if(propName==tr("CurrentTime"))
//    {
//        auto timeButton=new QPushButton(tr("display"),ui->tableWidget);
//        connect(timeButton,&QPushButton::clicked,[this,propName]()
//        {
//            auto tmp=propName;
//            mp_module->setProperty(tmp.remove(' ').toLatin1().data(),1);
//        });

//        ui->tableWidget->setCellWidget(ui->tableWidget->rowCount()-1,1,timeButton);

//    }
//    else if(propName==tr("Timer"))
//    {
//        auto timerButton=new QPushButton(tr("Start/Stop"),ui->tableWidget);
//        connect(timerButton,&QPushButton::clicked,[=]()
//        {
//            auto tmp=propName;
//            mp_module->setProperty(tmp.remove(' ').toLatin1().data(),1);
//        });

//        ui->tableWidget->setCellWidget(ui->tableWidget->rowCount()-1,1,timerButton);
//    }
    else if(propName==tr("Display Only"))
    {
        auto comboBox=new QComboBox(ui->tableWidget);
        comboBox->addItem("false", 1);
        comboBox->addItem("true", 0);
        QString propertyName = propItem->data(Qt::UserRole).toString().remove(' ').toLatin1().data();
        bool currentValue = mp_module->property(propertyName.toStdString().c_str()).toBool();
        // 根据当前值设置QComboBox的当前索引
        int currentIndex = currentValue ? 1 : 0; // "true" 对应索引 0, "false" 对应索引 1
        comboBox->setCurrentIndex(currentIndex);
        connect(comboBox,QOverload<int>::of(&QComboBox::currentIndexChanged),[=](int curIndex)
        {
            mp_module->setProperty(propItem->data(Qt::UserRole).toString().remove(' ').toLatin1().data(),
                                   comboBox->itemData(curIndex).toInt());
        });
        ui->tableWidget->setCellWidget(ui->tableWidget->rowCount()-1,1,comboBox);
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

void PanelPropertyEditorDialog::editColor(const QString &propName, const QColor originalValue,const QString &colorName,bool displayOnly)
{
    ui->tableWidget->insertRow(ui->tableWidget->rowCount());
    //第一列
    auto propItem=new QTableWidgetItem(propName);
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
        auto colorButton=new QPushButton(tr("Chose"),ui->tableWidget);
        connect(colorButton,&QPushButton::clicked,[=]()
        {
            auto colorDialog=new QColorDialog(originalValue);
            colorDialog->setWindowTitle(propName);
            colorDialog->move(QCursor::pos());
            colorDialog->exec();
            auto promColor=colorDialog->selectedColor();
            auto tmp=propName;
            mp_module->setProperty(propItem->data(Qt::UserRole).toString().remove(' ').toLatin1().data(),promColor);
        });
        ui->tableWidget->setCellWidget(ui->tableWidget->rowCount()-1,1,colorButton);
    }
}

void PanelPropertyEditorDialog::editEnum(const QString &propName, const QString curValue,const QMap<QString,int> valueMap)
{
    ui->tableWidget->insertRow(ui->tableWidget->rowCount());
    //第一列
    auto propItem=new QTableWidgetItem(propName);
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
    });
}



void PanelPropertyEditorDialog::insertSplitLine(const QString &lineName)
{
    ui->tableWidget->insertRow(ui->tableWidget->rowCount());
    QTableWidgetItem *item = new QTableWidgetItem(lineName);
    item->setBackground(QBrush(QColor(211, 211, 211))); // 浅灰色 (RGB: 211, 211, 211)
    // 设置为不可选中、不可编辑、不可启用
    item->setFlags(item->flags() & ~Qt::ItemIsSelectable & ~Qt::ItemIsEditable & ~Qt::ItemIsEnabled);
    // 设置这个单元格到第一列
    ui->tableWidget->setItem(ui->tableWidget->rowCount()-1, 0, item);
    // 合并这一行的所有列单元格
    ui->tableWidget->setSpan(ui->tableWidget->rowCount()-1, 0, 1, ui->tableWidget->columnCount());
}

void PanelPropertyEditorDialog::on_tableWidget_itemChanged(QTableWidgetItem *item)
{
    if(item->column()!=1)
        return;
    auto propName=ui->tableWidget->item(item->row(),0)->data(Qt::UserRole).toString().remove(' ');
    auto value=item->text();
    mp_module->setProperty(propName.toLatin1().data(),value);
}

void PanelPropertyEditorDialog::onItemDoubleClicked(int row, int column)
{
    if ((row == 7 || row == 8) && column == 1) // 确保只在值单元格双击时弹出对话框
    {
        QTableWidgetItem *valueItem = ui->tableWidget->item(row, column);
        
        QColor value;
        auto colorDialog=new QColorDialog(value);
        colorDialog->move(QCursor::pos());
        colorDialog->exec();
        auto promColor=colorDialog->selectedColor();
        
        QPixmap pixmap(16, 16); // 创建一个16x16的像素图
        pixmap.fill(promColor); // 填充颜色
        QIcon icon(pixmap);
        valueItem->setIcon(icon);
    }
}

