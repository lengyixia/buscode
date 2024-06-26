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

void PanelPropertyEditorDialog::addInt(const QString &propName, const int &value)
{
    ui->tableWidget->insertRow(ui->tableWidget->rowCount());
    auto propItem=new QTableWidgetItem(propName);
    propItem->setData(Qt::UserRole,propName);
    propItem->setFlags(propItem->flags() & ~Qt::ItemIsSelectable & ~Qt::ItemIsEditable);
    propItem->setBackground(QBrush(QColor(230, 230, 230)));
    auto spinBox=new QSpinBox(ui->tableWidget);
    if(propName==tr("Decimal Place"))
    {
        spinBox->setMaximum(6);
    }
    else
    {
        spinBox->setMaximum(16777215);
        spinBox->setSingleStep(10);
    }
    
    spinBox->setValue(value);
    connect(spinBox,QOverload<int>::of(&QSpinBox::valueChanged),[=](int boxValue)
    {
        auto tmp=propName;
        mp_module->setProperty(tmp.remove(' ').toLatin1().data(),boxValue);
    });
    ui->tableWidget->setItem(ui->tableWidget->rowCount()-1,0,propItem);
    ui->tableWidget->setCellWidget(ui->tableWidget->rowCount()-1,1,spinBox);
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

void PanelPropertyEditorDialog::addStr(const QString &propName, const QString &value)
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
    else
    {
        auto valueItem=new QTableWidgetItem(value);
        if(propName==tr("Module Name"))
        {
            valueItem->setFlags(valueItem->flags() & ~Qt::ItemIsSelectable & ~Qt::ItemIsEditable);
            valueItem->setBackground(QBrush(QColor(230, 230, 230)));
        }
        // 连接 itemChanged 信号到槽函数
//        connect(ui->tableWidget, &QTableWidget::itemChanged, this, [this](QTableWidgetItem *item) {
//            if (item->column() == 1) { // 值在第二列
//                int row = item->row();
//                QTableWidgetItem *propNameItem = ui->tableWidget->item(row, 0);
//                if (propNameItem) {
//                    QString propName = propNameItem->text();
//                    propertyMap[propName] = item->text();
//                }
//            }
//        });
//        // 初始时，也设置 propertyMap
//        propertyMap[propName] = value;
//        ui->tableWidget->setItem(ui->tableWidget->rowCount()-1,1,valueItem);
    }
}

void PanelPropertyEditorDialog::editStr(const QString &propName, const QString &value,bool displayOnly)
{
    // 检查是否已经存在具有 propName 的行
//    for (int row = 0; row < ui->tableWidget->rowCount(); ++row)
//    {
//        QTableWidgetItem *item = ui->tableWidget->item(row, 0);
//        if (item && item->text() == propName)
//        {
//            // 如果找到匹配的行，则更新其值
//            ui->tableWidget->item(row, 1)->setText(value);
//            // 更新完成后退出循环
//            return;
//        }
//    }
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
    else if(propName==tr("Transparency"))
    {

        // 初始化QSlider并设置其范围和值变化时的响应
        auto transparencySlider = new QSlider(Qt::Horizontal, ui->tableWidget);
        transparencySlider->setMinimum(0); // 0% 透明度
        transparencySlider->setMaximum(100); // 100% 透明度（即完全不透明）
        transparencySlider->setValue(100); // 默认完全不透明
        connect(transparencySlider, &QSlider::valueChanged, [=](int value)
        {
            double opacity = static_cast<double>(value) / 100.0; // 将百分比转换为0.0-1.0的范围
            auto tmp=propName;
            mp_module->setProperty(tmp.remove(' ').toLatin1().data(), opacity);

        });
        ui->tableWidget->setCellWidget(ui->tableWidget->rowCount()-1,1,transparencySlider);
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

void PanelPropertyEditorDialog::addColor(const QString &propName, const QColor value)
{
    ui->tableWidget->insertRow(ui->tableWidget->rowCount());
    //第一列
    auto propItem=new QTableWidgetItem(propName);
    propItem->setData(Qt::UserRole,propName);
    propItem->setFlags(propItem->flags() & ~Qt::ItemIsSelectable & ~Qt::ItemIsEditable);
    propItem->setBackground(QBrush(QColor(230, 230, 230)));
    ui->tableWidget->setItem(ui->tableWidget->rowCount()-1,0,propItem);
    //第二列
    auto colorButton=new QPushButton(tr("Chose"),ui->tableWidget);
    connect(colorButton,&QPushButton::clicked,[=]()
    {
        auto colorDialog=new QColorDialog(value);
        colorDialog->setWindowTitle(propName);
        colorDialog->move(QCursor::pos());
        colorDialog->exec();
        auto promColor=colorDialog->selectedColor();
        auto tmp=propName;
        mp_module->setProperty(propItem->data(Qt::UserRole).toString().remove(' ').toLatin1().data(),promColor);
    });
    ui->tableWidget->setCellWidget(ui->tableWidget->rowCount()-1,1,colorButton);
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

void PanelPropertyEditorDialog::addEnum(const QString &propName, const int value)
{
    ui->tableWidget->insertRow(ui->tableWidget->rowCount());
    auto propItem=new QTableWidgetItem(propName);
    propItem->setData(Qt::UserRole,propName);
    propItem->setFlags(propItem->flags() & ~Qt::ItemIsSelectable & ~Qt::ItemIsEditable);
    propItem->setBackground(QBrush(QColor(230, 230, 230)));
    ui->tableWidget->setItem(ui->tableWidget->rowCount()-1, 0, propItem);
    
    //ProgressBar
    if(propName=="Value Pos")
    {
        auto comboBox=new QComboBox(ui->tableWidget);
        comboBox->addItems(QStringList()<<tr("Outside")<<tr("Inside"));
        if(value==(int)Qt::AlignRight)
        {
            comboBox->setCurrentIndex(0);
        }
        else if(value==132)
        {
            comboBox->setCurrentIndex(1);
        }
        connect(comboBox,QOverload<int>::of(&QComboBox::currentIndexChanged),[=](int curIndex)
        {
            auto tmp=propName;
            Qt::Alignment pos=Qt::AlignRight;
            if(curIndex==0)
            {
                pos=Qt::AlignRight;
            }
            else if(curIndex==1)
            {
                pos=Qt::AlignHCenter;
            }
            mp_module->setProperty(propItem->data(Qt::UserRole).toString().remove(' ').toLatin1().data(),(int)pos);
        });
        ui->tableWidget->setItem(ui->tableWidget->rowCount()-1,0,propItem);
        ui->tableWidget->setCellWidget(ui->tableWidget->rowCount()-1,1,comboBox);
    }
    else if(propName=="Orientation")
    {
        auto comboBox=new QComboBox(ui->tableWidget);
        comboBox->addItems(QStringList()<<tr("Vertical")<<tr("Horizontal"));
        comboBox->setCurrentIndex(value);
        connect(comboBox,QOverload<int>::of(&QComboBox::currentIndexChanged),[=](int curIndex)
        {
            auto tmp=propName;
            Qt::Orientation orientation=Qt::Horizontal;
            if(curIndex==0)
            {
                orientation=Qt::Vertical;
            }
            else if(curIndex==1)
            {
                orientation=Qt::Horizontal;
            }
            mp_module->setProperty(tmp.remove(' ').toLatin1().data(),(int)orientation);
        });
        ui->tableWidget->setItem(ui->tableWidget->rowCount()-1,0,propItem);
        ui->tableWidget->setCellWidget(ui->tableWidget->rowCount()-1,1,comboBox);
    }
    //Ledbutton
    else if (propName == "grayLine")
    {
        QString text;
        switch ((int)value) {
        case (int)LineType::Appearance: text = "Appearance"; break;
        case (int)LineType::General: text = "General"; break;
        case (int)LineType::Settings: text = "Settings"; break;
        case (int)LineType::Symbol: text = "Symbol"; break;
        case (int)LineType::BasicSettings: text = "BasicSettings"; break;
        case (int)LineType::Gear: text = "Gear"; break;
        default: text = "unknow"; break;
        }
        QTableWidgetItem *item = new QTableWidgetItem(text);
        item->setBackground(QBrush(QColor(211, 211, 211))); // 浅灰色 (RGB: 211, 211, 211)
        // 设置为不可选中、不可编辑、不可启用
        item->setFlags(item->flags() & ~Qt::ItemIsSelectable & ~Qt::ItemIsEditable & ~Qt::ItemIsEnabled);
        // 设置这个单元格到第一列
        ui->tableWidget->setItem(ui->tableWidget->rowCount()-1, 0, item);
        // 合并这一行的所有列单元格
        ui->tableWidget->setSpan(ui->tableWidget->rowCount()-1, 0, 1, ui->tableWidget->columnCount());
    }else if(propName == "colorText")
    {
        QString text = (value == 1) ? "Yellow" : "Gray";
        QString propName = (value == 1) ? "LED Color On" : "LED Color Off";
        
        // 创建属性名单元格
        auto propItem = new QTableWidgetItem(propName);
        propItem->setData(Qt::UserRole,propName);
        
        // 创建带有图标的值单元格
        auto valueItem = new QTableWidgetItem(text);
        valueItem->setFlags(valueItem->flags() & ~Qt::ItemIsEditable); // 设置为不可编辑
        QPixmap pixmap(16, 16); // 创建一个16x16的像素图
        QColor color = (value == 1) ? QColor(255, 255, 0) : QColor(128, 128, 128); // 黄色或灰色
        pixmap.fill(color); // 填充颜色
        QIcon icon(pixmap);
        valueItem->setIcon(icon);
        
        // 将单元格添加到表格中
        ui->tableWidget->setItem(ui->tableWidget->rowCount()-1, 1, valueItem);
    }
}

void PanelPropertyEditorDialog::editEnum(const QString &propName, const QString curValue, const QStringList &displayValueList)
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
    comboBox->addItems(displayValueList);
    ui->tableWidget->setCellWidget(ui->tableWidget->rowCount()-1,1,comboBox);
    comboBox->setCurrentText(curValue);
    connect(comboBox,QOverload<int>::of(&QComboBox::currentIndexChanged),[=](int curIndex)
    {
        mp_module->setProperty(propItem->data(Qt::UserRole).toString().remove(' ').toLatin1().data(),(int)curIndex);
    });
    //    //Ledbutton
    //    else if (propName == "grayLine")
    //    {
    //        QString text;
    //        switch ((int)curValue) {
    //        case (int)LineType::Appearance: text = "Appearance"; break;
    //        case (int)LineType::General: text = "General"; break;
    //        case (int)LineType::Settings: text = "Settings"; break;
    //        case (int)LineType::Symbol: text = "Symbol"; break;
    //        case (int)LineType::BasicSettings: text = "BasicSettings"; break;
    //        default: text = "unknow"; break;
    //        }
    //        QTableWidgetItem *item = new QTableWidgetItem(text);
    //        item->setBackground(QBrush(QColor(211, 211, 211))); // 浅灰色 (RGB: 211, 211, 211)
    //        // 设置为不可选中、不可编辑、不可启用
    //        item->setFlags(item->flags() & ~Qt::ItemIsSelectable & ~Qt::ItemIsEditable & ~Qt::ItemIsEnabled);
    //        // 设置这个单元格到第一列
    //        ui->tableWidget->setItem(ui->tableWidget->rowCount()-1, 0, item);
    //        // 合并这一行的所有列单元格
    //        ui->tableWidget->setSpan(ui->tableWidget->rowCount()-1, 0, 1, ui->tableWidget->columnCount());
    //    }else if(propName == "colorText")
    //    {
    //        QString text = (curValue == 1) ? "Yellow" : "Gray";
    //        QString propName = (curValue == 1) ? "LED Color On" : "LED Color Off";
    
    //        // 创建属性名单元格
    //        auto propItem = new QTableWidgetItem(propName);
    //        propItem->setData(Qt::UserRole,propName);
    
    //        // 创建带有图标的值单元格
    //        auto valueItem = new QTableWidgetItem(text);
    //        valueItem->setFlags(valueItem->flags() & ~Qt::ItemIsEditable); // 设置为不可编辑
    //        QPixmap pixmap(16, 16); // 创建一个16x16的像素图
    //        QColor color = (curValue == 1) ? QColor(255, 255, 0) : QColor(128, 128, 128); // 黄色或灰色
    //        pixmap.fill(color); // 填充颜色
    //        QIcon icon(pixmap);
    //        valueItem->setIcon(icon);
    
    //        // 将单元格添加到表格中
    //        ui->tableWidget->setItem(ui->tableWidget->rowCount()-1, 1, valueItem);
    //    }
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

