#include "hexeditdialog.h"
#include "ui_hexeditdialog.h"
#include "hexitemmodel.h"

#include <QMessageBox>
#include <QDebug>

static const QString g_style = \
    "QTableView {\
        padding: 2px;\
        background-color: rgb(220, 220, 220);\
    }\
    QHeaderView::section {\
        border: 1px solid;\
        border-top-color: rgb(255, 255, 255);\
        border-bottom-color: rgb(128, 128, 128);\
        border-left-color: rgb(255, 255, 255);\
        border-right-color: rgb(128, 128, 128);\
    }\
    QTableView::item {\
        color: black;\
        border: 1px solid;\
        border-top-color: rgb(255, 255, 255);\
        border-bottom-color: rgb(128, 128, 128);\
        border-left-color: rgb(255, 255, 255);\
        border-right-color: rgb(128, 128, 128);\
        background-color: rgb(220, 220, 220);\
    }";

HexEditDialog::HexEditDialog(QByteArray *byteSource,ChannelType type,bool isFd,QWidget *parent) :
    QDialog(parent),
    ui(new Ui::HexEditDialog),
    m_isFd(isFd),
    m_type(type)
{
    ui->setupUi(this);
    this->setStyleSheet(g_style);

    /// @date: 2023.04.24 change by laiyh
    /// @brief:设定固定的字体大小
    QFont font;
    font.setPixelSize(15);
    font.setBold(false);
    ui->lblLeft->setFont(font);
    ui->lblRight->setFont(font);
    ui->tableView->setFont(font);

    //QByteArray ba = QByteArrayLiteral("\x11\x22\x33\x44\x55\x66\x77\x88\x99");
    m_hexItemModel = new HexItemModel(byteSource, this);
    ui->lineEdit->blockSignals(true);
    fillLineEdit(byteSource);
    ui->lineEdit->blockSignals(false);
    //如果是flexray的话，会用到这个信号
    connect(m_hexItemModel,&HexItemModel::dataChanged,this,&HexEditDialog::dataChanged);
    connect(m_hexItemModel,&HexItemModel::dataChanged,[=](){
        fillLineEdit(m_hexItemModel->getByteArraySource());
    });
    ui->tableView->setModel(m_hexItemModel);
    connect(this,&HexEditDialog::modelSourceArrayChanged,m_hexItemModel,&HexItemModel::modelSourceArrayChanged);
    ui->lineEdit->setFocusPolicy(Qt::ClickFocus);
    HexDelegate *delegate = new(std::nothrow) HexDelegate(8, this);
    if (delegate != nullptr) {
        delegate->setHexModel(m_hexItemModel);
        ui->tableView->setItemDelegate(delegate);
    }

    for (int i = 0; i < 8; i++) {
        ui->tableView->setColumnWidth(i, 32);
    }
}

HexEditDialog::~HexEditDialog()
{
    delete ui;
}

void HexEditDialog::fillHexDataTable(const QString &data)
{
    QString tmpData=data.trimmed();
    // 首先判断字符串中是否含有空格
    bool hasEs{tmpData.contains(' ')?true:false};
    bool hasDot{tmpData.contains(',')?true:false};
    if(hasEs&&hasDot) //不允许又有空格又有逗号
    {
        QMessageBox::warning(this,tr("Waring"),tr("The input message format is incorrect."));
        return;
    }
    QByteArray byteArray;
    if(!(hasEs||hasDot)) //不含有空格和逗号
    {
        if(tmpData.startsWith("0x")||tmpData.startsWith("0X")){
            tmpData=tmpData.right(tmpData.size()-2);
        }
        if(tmpData.size()%2)
            tmpData.prepend("0");
        //两两一组
        for(size_t i=0,j=tmpData.size();i<j;i+=2){
            bool ok;
            auto num=tmpData.midRef(i,2).toUInt(&ok,16);
            if(!ok)
            {
                QMessageBox::warning(this,tr("Waring"),tr("The input message format is incorrect."));
                return;
            }
            byteArray.append(num);
        }
    }
    else if(hasEs) //含有空格
    {
        auto list=tmpData.split(QRegExp("\\s+"));
        for(auto& str:list)
        {
            bool ok;
            int num=str.toUInt(&ok,16);
            if(!ok){
                QMessageBox::warning(this,tr("Waring"),tr("The input message format is incorrect."));
                return;
            }
            byteArray.append(num);
        }
    }
    else{ //含有逗号
        auto list=tmpData.split(",",QString::SkipEmptyParts);
        for(auto& str:list)
        {
            bool ok;
            int num=str.toUInt(&ok,16);
            if(!ok){
                QMessageBox::warning(this,tr("Waring"),tr("The input message format is incorrect."));
                return;
            }
            byteArray.append(num);
        }
    }
    switch (m_type)
    {
    case ChannelType::CAN:
    {
        if(!m_isFd)
        {
            if(byteArray.size()>8)
            {
                QMessageBox::warning(this,tr("Waring"),tr("The input message format is incorrect."));
                return;
            }
        }
        else
        {
            if(!checkFdLength(byteArray.size()))
            {
                QMessageBox::warning(this,tr("Waring"),tr("The input message format is incorrect."));
                return;
            }
        }
        break;
    }
    case ChannelType::LIN:
    {
        if(byteArray.size()>8)
        {
            QMessageBox::warning(this,tr("Waring"),tr("The input message format is incorrect."));
            return;
        }
        break;
    }
    case ChannelType::FLEXRAY:
    {
        if(byteArray.size()>254 || ((byteArray.size()%2)!=0))
        {
            QMessageBox::warning(this,tr("Waring"),tr("The input message format is incorrect."));
            return;
        }
        break;
    }
    default:
        break;
    }
    QByteArray* hexArraySource{m_hexItemModel->getByteArraySource()};
    hexArraySource->clear();
    hexArraySource->append(byteArray);
    emit modelSourceArrayChanged();
    configColumnWidth();
}

bool HexEditDialog::fillModelSourceByteArray(QString &sourceStr, QByteArray &souceByteArray)
{
    while(!sourceStr.isEmpty())
    {
        bool flag{true};
        if(sourceStr.size()>=2)
        {
            uint codeNum=sourceStr.left(2).toUInt(&flag,16);
            if(codeNum>0xff||!flag) return false;
            souceByteArray.append(codeNum);
            sourceStr=sourceStr.remove(0,2);
        }
        else
        {
            uint codeNum=sourceStr.left(sourceStr.size()).toUInt(&flag,16);
            if(codeNum>0xff||!flag) return false;
            souceByteArray.append(codeNum);
            sourceStr=sourceStr.remove(0,sourceStr.size());
        }
    }
    return true;
}

bool HexEditDialog::fillModelSourceByteArrayContainsDot(QString &sourceStr, QByteArray &souceByteArray)
{
    QStringList byteList{sourceStr.split(',')};
    for(auto &byteStr:byteList)
    {
        bool flag{true};
        auto xIndex{byteStr.indexOf('x')};
        if(xIndex==-1) return false;
        uint codeNum{byteStr.right(byteStr.size()-xIndex-1).toUInt(&flag,16)};
        if(codeNum>0xff||!flag) return false;
        souceByteArray.append(codeNum);
    }
    return true;
}

bool HexEditDialog::fillModelSourceByteArrayContainsSpace(QString &sourceStr, QByteArray &souceByteArray)
{
    QStringList byteList{sourceStr.split(' ')};
    for(auto &byteStr:byteList)
    {
        bool flag{true};
        auto xIndex{sourceStr.indexOf('x')};
        uint codeNum=0;
        if(xIndex!=-1)
        {
            codeNum=byteStr.right(sourceStr.size()-xIndex-1).toUInt(&flag,16);
        }
        else
        {
            codeNum=byteStr.toUInt(&flag,16);
        }
        if(codeNum>0xff||!flag) return false;
        souceByteArray.append(codeNum);
    }
    return true;
}

void HexEditDialog::configColumnWidth()
{
   for(int i=0;i<ui->tableView->model()->columnCount();i++)
   {
       ui->tableView->setColumnWidth(i, 32);
   }
}

bool HexEditDialog::checkFdLength(int length)
{
    switch (length)
    {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 12:
    case 16:
    case 20:
    case 24:
    case 32:
    case 48:
    case 64:
        return true;
    default:
        return false;
    }
}

void HexEditDialog::fillLineEdit(QByteArray *byteArray)
{
    QString hexStr{byteArray->toHex().toUpper()};
    QString result;
    for (int i = 0; i < hexStr.size(); i += 2)
    {
        result.append(hexStr.mid(i, 2));
        if (i + 2 < hexStr.size()) {
            result.append(' ');
        }
    }
    ui->lineEdit->setText(result);
}



void HexEditDialog::on_lineEdit_returnPressed()
{
    QString hexStr{ui->lineEdit->text()};
    if(ui->lineEdit->text()==0) return;
    fillHexDataTable(hexStr);
    emit modelSourceArraySizeChanged(m_hexItemModel->columnCount());
}
