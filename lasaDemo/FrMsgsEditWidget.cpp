#include "FrMsgsEditWidget.h"
#include "ui_FrMsgsEditWidget.h"
#include"FrTableHorizontalHeader.h"
FrMsgsEditWidget::FrMsgsEditWidget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::FrMsgsEditWidget)
{
    ui->setupUi(this);
    setWindowTitle(tr("FlexRay消息编辑界面"));
    auto item{new FrTableHorizontalHeader};
    ui->widget_frMsgsContaier->layout()->addWidget(item);
     dynamic_cast<QVBoxLayout*>(ui->widget_frMsgsContaier->layout())->addSpacerItem(&m_contaierV);
}

FrMsgsEditWidget::~FrMsgsEditWidget()
{
    delete ui;
}

void FrMsgsEditWidget::on_pushButton_addFrMsg_clicked()
{
    dynamic_cast<QVBoxLayout*>(ui->widget_frMsgsContaier->layout())->removeItem(&m_contaierV);
    auto item{new FrMsgEditor{m_chNames}};
    //connect(this,&Widget::sigChNamesChanged,item,&MsgEditorItem::onChNameChanged);
    ui->widget_frMsgsContaier->layout()->addWidget(item);
    //m_msgEditorsList.append(item);
    dynamic_cast<QVBoxLayout*>(ui->widget_frMsgsContaier->layout())->addSpacerItem(&m_contaierV);
}

