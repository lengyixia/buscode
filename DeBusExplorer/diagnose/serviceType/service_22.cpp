#include "Service_22.h"
#include "ui_service_22.h"
#include <QFileDialog>
#include <QMessageBox>

Service_22::Service_22(ModelItem *item, QWidget *parent)
   : ServiceBase(item,parent)
    , ui(new Ui::Service_22),m_readDIDModel(new QStandardItemModel(0, 3, this))
{
    ui->setupUi(this);

    QStringList header;
    header<<"index"<<"DID"<<"value";
    m_readDIDModel->setHorizontalHeaderLabels(header);
    //用户定义数据初始化
    connect(ui->launch,&QPushButton::clicked,this,&ServiceBase::launch);
    ui->serviceName->setText(item->Name);
    connect(ui->serviceName,&QLineEdit::editingFinished,this,&ServiceBase::setName);

    ui->isFunctionalRequest->setChecked(item->isFunctionalRequest);
    connect(ui->isFunctionalRequest,&QRadioButton::toggled,this,&ServiceBase::setIsFunctional);
    ui->tblViewDataIdentifierList0x22->setModel(m_readDIDModel);
    //添加配置显示
    int start=0;
    QStringList list;
    while(start<item->userDefineData.size())
    {
        list<<QString("0x%1").arg(QString(item->userDefineData.mid(start,2).toHex()));
        start+=2;
    }
    addItemsList(list);
    connect(m_readDIDModel,&QStandardItemModel::itemChanged,this,&Service_22::itemDataChanged);

}

Service_22::~Service_22()
{
    delete ui;
}



void Service_22::on_pb_AddDataIdentifier_RDByIdentifier_clicked()
{
    QList<QStandardItem *> standardItem;

    QStandardItem *index = new QStandardItem("");
    QStandardItem *id = new QStandardItem("");
    QStandardItem *value = new QStandardItem("");

    index->setEditable(false);
    index->setTextAlignment(Qt::AlignCenter);
    id->setTextAlignment(Qt::AlignCenter);
    value->setTextAlignment(Qt::AlignLeft | Qt::AlignVCenter);
    value->setEditable(false);

    standardItem.append(index);
    standardItem.append(id);
    standardItem.append(value);

    //this function will emit m_readDIDModel dataChanged, so need to call handleReadDid...
    m_readDIDModel->insertRow(m_readDIDModel->rowCount(), standardItem);

    updateReadDIDTableblViewIndex();
}

void Service_22::updateReadDIDTableblViewIndex()
{
    int rowCount = m_readDIDModel->rowCount();
    int index = 0;
    while (index < rowCount) {
        QStandardItem *item = m_readDIDModel->item(index, 0);
        item->setText(QString::number(index));
        index++;
    }
}

void Service_22::addItemsList(const QStringList & list)
{
    for(auto& str:list)
    {
        QList<QStandardItem *> standardItem;
        QStandardItem *index = new QStandardItem("");
        QStandardItem *id = new QStandardItem(str);
        QStandardItem *value = new QStandardItem("");

        index->setEditable(false);
        index->setTextAlignment(Qt::AlignCenter);
        id->setTextAlignment(Qt::AlignCenter);
        value->setTextAlignment(Qt::AlignLeft | Qt::AlignVCenter);
        value->setEditable(false);

        standardItem.append(index);
        standardItem.append(id);
        standardItem.append(value);

        //this function will emit m_readDIDModel dataChanged, so need to call handleReadDid...
        m_readDIDModel->insertRow(m_readDIDModel->rowCount(), standardItem);
    }
    updateReadDIDTableblViewIndex();
}

void Service_22::collectDataToStrData(QtCSV::StringData &data)
{
    QString id;
    QString value;
    QStringList row;
    for (int i = 0; i < m_readDIDModel->rowCount(); i++) {
        row.clear();
        id = m_readDIDModel->item(i, 1)->text();
        value = m_readDIDModel->item(i, 2)->text();
        row << id << value;
        data.addRow(row);
    }
}

void Service_22::recvDiagnoseData(const QByteArray &data)
{
    qDebug()<<"Recv DID Data:"<<data.toHex(' ');
    //要加载CDD后才能解析DID
}


void Service_22::on_pb_DeleteIdentifier_clicked()
{
    int curRow = ui->tblViewDataIdentifierList0x22->currentIndex().row();
    if (curRow != -1) {
        //this function will not call dataChanged, so call the m_readDIDModel dataChanged slot
        m_readDIDModel->removeRow(curRow);
    }
    //处理删除数据
    itemDataChanged();
    updateReadDIDTableblViewIndex();
}

void Service_22::on_pbReadDIDDeleteAll_clicked()
{
    m_readDIDModel->removeRows(0, m_readDIDModel->rowCount());
    //处理 数据变化
}


void Service_22::on_pbLoadDIDFromCsv_clicked()
{
    QStringList list;
    QString fileName = QFileDialog::getOpenFileName(this, tr("Open File"));
    if (fileName.isEmpty()) {
#if F_NO_DEBUG
        qDebug() << "load file failed";
#endif
        return;
    } else {
        QFile file(fileName);
        if (!file.open(QFile::ReadOnly | QFile::Text)) {
#if F_NO_DEBUG
            qDebug() << "open file failed!";
#endif
            return;
        } else {
            QTextStream in(&file);
            while (!in.atEnd()) {
                QString line = in.readLine();
                QString strId;
                if (line.contains('\"')) {
                    QStringList lineList = line.split(("\",\""));
                    strId = lineList.at(0).mid(1);
                    list<<strId;
                } else {
                    QStringList lineList = line.split((","));
                    strId = lineList.at(0);
                    list<<strId;
                }
            }
        }
        file.close();
    }
    addItemsList(list);
}


void Service_22::on_pbExportToCsv0x22_clicked()
{
    QString fileName = QFileDialog::getSaveFileName(this, tr("Save File"), QDir::currentPath(), tr("Files (*.csv)"));
    if (fileName.isEmpty()) {
        return;
    }

    QtCSV::StringData strData;
    QStringList strHeader;
    strHeader << "DID" << "Value";
    strData.addRow(strHeader);

    collectDataToStrData(strData);
    QtCSV::Notifier notifier;
    notifier.setMaxCount(50);

    //connect(&notifier, &QtCSV::Notifier::progressUpdated, this, &DiagnosticWindow::sigCurrentWriteProgress);
    if (QtCSV::Writer::write(fileName, strData, notifier) > 0) {
        QMessageBox::information(this, tr("Output Finished!"), tr("output:%1").arg(fileName));
    } else {
        QMessageBox::information(this, tr("Output Failed!"), QString("output:%1 Failed!").arg(fileName));
    }
}

void Service_22::itemDataChanged()
{
    QByteArray data;
    for(int i=0;i<m_readDIDModel->rowCount();i++)
    {
        auto item=m_readDIDModel->item(i,1);
        QString text=item->text();
        QByteArray arr=QByteArray::fromHex(text.toLatin1());
        if(arr.size()>2||arr.isEmpty())
            continue;
        if(arr.size()<2)
            arr.prepend(char(0x00));
        data.append(arr);

    }
    setUserDefineDataArray(data);
}

