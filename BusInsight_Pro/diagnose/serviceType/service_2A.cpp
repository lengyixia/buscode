#include "Service_2A.h"
#include "ui_service_2A.h"

Service_2A::Service_2A(ModelItem *item, QWidget *parent)
    : ServiceBase(item,parent)
    , ui(new Ui::Service_2A),Service2aModel(new QStandardItemModel(0, 2, this))
{
    ui->setupUi(this);
    ui->cmbTransmissionMode0x2A->setCurrentIndex(item->serviceData.at(0)-1);
    //初始化用户自定义数据，待添加
    QStringList header;
    header<<"index"<<"ID";
    ui->cbStopSending0x2A->hide();

    Service2aModel->setHorizontalHeaderLabels(header);
    ui->tblPeriodicIdentifier0x2A->setModel(Service2aModel);
    connect(Service2aModel,&QStandardItemModel::itemChanged,this,&Service_2A::itemDataChanged);

    connect(ui->launch,&QPushButton::clicked,this,&ServiceBase::launch);
    ui->serviceName->setText(item->Name);
    connect(ui->serviceName,&QLineEdit::editingFinished,this,&ServiceBase::setName);

    ui->isFunctionalRequest->setChecked(item->isFunctionalRequest);
    connect(ui->isFunctionalRequest,&QRadioButton::toggled,this,&ServiceBase::setIsFunctional);

    QStringList list;
    for(int i=0;i<item->userDefineData.size();i++)
    {
        QString str=QString::number(item->userDefineData.at(i),16);
        list<<str;
    }
    addItemsList(list);
}

Service_2A::~Service_2A()
{
    delete ui;
}




void Service_2A::on_cmbTransmissionMode0x2A_currentIndexChanged(int index)
{
    QByteArray data;
    data.append(index+1);
    setServiceData(data);
}


void Service_2A::on_pbAddPeriodicIdentifier0x2A_clicked()
{
    QList<QStandardItem *> standardItem;

    QStandardItem *index = new QStandardItem("");
    QStandardItem *id = new QStandardItem("");

    index->setEditable(false);
    index->setTextAlignment(Qt::AlignCenter);
    id->setTextAlignment(Qt::AlignCenter);


    standardItem.append(index);
    standardItem.append(id);

    //this function will emit m_readDIDModel dataChanged, so need to call handleReadDid...
    Service2aModel->insertRow(Service2aModel->rowCount(), standardItem);

    updateTableIndex();
}


void Service_2A::on_pbDelPeriodicIdentifier0x2A_clicked()
{
    int curRow = ui->tblPeriodicIdentifier0x2A->currentIndex().row();
    if (curRow != -1) {
        //this function will not call dataChanged, so call the m_readDIDModel dataChanged slot
        Service2aModel->removeRow(curRow);
    }
    //处理删除数据
    itemDataChanged();

    updateTableIndex();
}

void Service_2A::itemDataChanged()
{
    QByteArray data;
    for(int i=0;i<Service2aModel->rowCount();i++)
    {
        auto item=Service2aModel->item(i,1);
        QString text=item->text();
        QByteArray arr=QByteArray::fromHex(text.toLatin1());
        if(arr.isEmpty())
            continue;
        data.append(arr.at(0));

    }
    setUserDefineDataArray(data);
}

void Service_2A::updateTableIndex()
{
    int rowCount = Service2aModel->rowCount();
    int index = 0;
    while (index < rowCount) {
        QStandardItem *item = Service2aModel->item(index, 0);
        item->setText(QString::number(index));
        index++;
    }
}

void Service_2A::addItemsList(const QStringList & list)
{
    for(auto& str:list)
    {
        QList<QStandardItem *> standardItem;
        QStandardItem *index = new QStandardItem("");
        QStandardItem *id = new QStandardItem(str);

        index->setEditable(false);
        index->setTextAlignment(Qt::AlignCenter);
        id->setTextAlignment(Qt::AlignCenter);

        standardItem.append(index);
        standardItem.append(id);

        //this function will emit m_readDIDModel dataChanged, so need to call handleReadDid...
        Service2aModel->insertRow(Service2aModel->rowCount(), standardItem);
    }
    updateTableIndex();
}

