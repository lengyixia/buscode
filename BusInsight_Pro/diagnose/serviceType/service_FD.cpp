#include "service_FD.h"
#include "ui_service_FD.h"
#include <QFileDialog>
#include "appmessagebox.h"

Service_FD::Service_FD(ModelItem* item,QWidget *parent)
    : ServiceBase(item,parent)
    , ui(new Ui::Service_FD)
    , m_process(new QProcess(this))
{
    ui->setupUi(this);

    DownloadContent *baseDownloadInfo = new DownloadContent;
    baseDownloadInfo->addressIdentifier = 0;
    baseDownloadInfo->dataFormatIdentifier = 0;
    baseDownloadInfo->memAddress = 0;
    baseDownloadInfo->memSize = 0;
    m_downloadInfo.append(baseDownloadInfo);

    for (int i = 0; i <= 0xFF; i++) {
        // function block download
        QString base1 = "0x"+ QString("%1:").arg(i, 2, 16, QLatin1Char('0')).toUpper();
        ui->cmbDataFormatIdentifier0xFD->addItem(base1);
        ui->cmbAddressAndLengthFormatIdentifier0xFD->addItem(base1);
    }
    //初始化
    connect(ui->launch,&QPushButton::clicked,this,&ServiceBase::launch);
    ui->serviceName->setText(item->Name);
    connect(ui->serviceName,&QLineEdit::editingFinished,this,&ServiceBase::setName);
}

Service_FD::~Service_FD()
{
    delete ui;  
}

QByteArray Service_FD::hexString2ByteArray(const QString &s)
{
    QString tmpStr = s;
    return QByteArray::fromHex(s.toLatin1());
}

void Service_FD::setFileName(const QString &fileName)
{
    m_fileName = fileName;
    parseFileToDownloadInfo(fileName);
    updateRawData();
}

int Service_FD::parseFileToDownloadInfo(const QString &fileName)
{
    clearDownloadList();
    if (fileName.endsWith("bin", Qt::CaseInsensitive)) {
        QByteArray &rawData = m_downloadInfo[0]->data;
        QFile file(fileName);
        if (!file.open(QIODevice::ReadOnly)) {
            return -1;
        }
        QDataStream stream(&file);
        rawData.resize(file.size());
        stream.readRawData(rawData.data(), file.size());
    } else if (fileName.endsWith("hex", Qt::CaseInsensitive)) {
        // input hex
        // output s19
        // then call this fun again
        //QString program = "C:\\Users\\cxl\\Documents\\build-hexfileDecoder-Desktop_Qt_5_10_1_MinGW_32bit-Release\\release\\srec_cat.exe";
        QString program = "srec_cat.exe";
        QFileInfo fileInfo(fileName);
        QFileInfo programInfo(program);
        if (!programInfo.exists()) {
            AppMessageBox::information(nullptr,tr("Tip"),tr("There are added signals that have been ignored."));
            return -1;
        }
        QString outputfileName = fileInfo.absolutePath() +"/"+ fileInfo.baseName() + ".s19";
        QStringList args;
        args.append(fileName);
        args.append("-intel");
        args.append("-output");
        args.append(outputfileName);
        args.append("-Motorola");
        args.append("-address-length=3");
        m_process->start(program, args);
        parseFileToDownloadInfo(outputfileName);
    } else if (fileName.endsWith("s19", Qt::CaseInsensitive)){
        m_pFullSrecordFile = new SrecFile();
        if (m_pFullSrecordFile->load(m_fileName) == -1) {
            delete m_pFullSrecordFile;
            return -1;
        }

        QByteArray block;
        quint32 startAddr = 0;
        int index = 0;
        while (m_pFullSrecordFile->getNextContinuousBlock(&startAddr, &block) != -1) {
            DownloadContent *tmpDownloadContent = nullptr;
            if (index == 0) {
                tmpDownloadContent = m_downloadInfo[0];
            } else {
                tmpDownloadContent = new DownloadContent;
                tmpDownloadContent->dataFormatIdentifier = dataFormatIdentifier();
                tmpDownloadContent->addressIdentifier = addressAndLengthFormatIdentifier();
            }

            tmpDownloadContent->memAddress = hexString2ByteArray(QString::number(startAddr, 16));
            tmpDownloadContent->memSize = hexString2ByteArray(QString::number(block.size(), 16));
            tmpDownloadContent->data.append(block);
            if (index != 0) {
                m_downloadInfo.push_back(tmpDownloadContent);
            }
            if (index == 0) {
                setMemoryAddress(tmpDownloadContent->memAddress);
                setMemorySize(tmpDownloadContent->memSize);
            }
            startAddr = startAddr + block.size();

            index++;
        }
        delete m_pFullSrecordFile;
    }
    m_totalSize = 0;
    for (int i = 0; i < m_downloadInfo.size(); i++) {
        m_totalSize += m_downloadInfo.at(i)->data.size();
    }
    updateRawData();
    return 0;
}

void Service_FD::clearDownloadList()
{
    m_downloadInfo[0]->memAddress.clear();
    m_downloadInfo[0]->memSize.clear();
    m_downloadInfo[0]->data.clear();
    for (int i = 1; i < m_downloadInfo.size(); i++) {
        DownloadContent *p = m_downloadInfo.at(i);
        delete p;
    }
    if (m_downloadInfo.size() > 1) {
        m_downloadInfo.remove(1, m_downloadInfo.size()-1);
    }
}

void Service_FD::setMemoryAddress(const QByteArray &memoryAddress)
{
    quint8 memAddressLength = m_addressAndLengthFormatIdentifier & 0x0F;
    m_downloadInfo[0]->memAddress = memoryAddress.rightJustified(memAddressLength, 0, true);
    updateRawData();
}

void Service_FD::setMemorySize(const QByteArray &memorySize)
{
    quint8 memAddrSizeLength = (m_addressAndLengthFormatIdentifier >> 4) & 0x0F;
    m_downloadInfo[0]->memSize = memorySize.rightJustified(memAddrSizeLength, 0, true);
    updateRawData();
}

void Service_FD::setAddressAndLengthFormatIdentifier(const quint8 &addressAndLengthFormatIdentifier)
{
    for (int i = 0; i < m_downloadInfo.size(); i++) {
        m_downloadInfo[i]->addressIdentifier = addressAndLengthFormatIdentifier;
    }
    updateRawData();
}

void Service_FD::setDataFormatIdentifier(const quint8 &dataFormatIdentifier)
{
    for (int i = 0; i < m_downloadInfo.size(); i++) {
        m_downloadInfo[i]->dataFormatIdentifier = dataFormatIdentifier;
    }
    updateRawData();
}

void Service_FD::updateRawData()
{
    QByteArray m_rawData;

    m_rawData.append(dataFormatIdentifier());
    m_rawData.append(addressAndLengthFormatIdentifier());
    m_rawData.append(memoryAddress());
    m_rawData.append(memorySize());
    m_rawData.append(m_fileName.toLatin1());

    setUserDefineDataArray(m_rawData);
}

void Service_FD::on_pbLoadFirmware0xFD_clicked()
{
    QString fileName = QFileDialog::getOpenFileName(this,
                                                    tr("Open Firmware"),
                                                    m_downloadfuncBlockFilePath,
                                                    tr("Firmware (*.hex *.bin *.s19)"));
    if (fileName.isEmpty()) {
        return;
    }

    QFileInfo fileInfo(fileName);
    m_downloadfuncBlockFilePath = fileInfo.path();
    ui->leBinFileFullName0xFD->setText(fileName);
    setFileName(fileName);
}

void Service_FD::on_cmbDataFormatIdentifier0xFD_currentIndexChanged(int index)
{
    setDataFormatIdentifier(index);
}

void Service_FD::on_cmbAddressAndLengthFormatIdentifier0xFD_currentIndexChanged(int index)
{
    setAddressAndLengthFormatIdentifier(index);
}

void Service_FD::on_leMemoryAddress0xFD_editingFinished()
{
    QString memAddrStr = ui->leMemoryAddress0xFD->text();
    if (memAddrStr.isEmpty()) {
        return;
    }

    if (memAddrStr.startsWith("0x")) {
        memAddrStr = memAddrStr.right(memAddrStr.size() - 2);
    }

    QByteArray memAddrBa = hexString2ByteArray(memAddrStr);

    setMemoryAddress(memAddrBa);
}

void Service_FD::on_leMemorySize0xFD_editingFinished()
{
    QString memSizeStr = ui->leMemorySize0xFD->text();
    if (memSizeStr.isEmpty()) {
        return;
    }

    if (memSizeStr.startsWith("0x")) {
        memSizeStr = memSizeStr.right(memSizeStr.size() - 2);
    }

    QByteArray memSizeBa = hexString2ByteArray(memSizeStr);

    setMemorySize(memSizeBa);
}
