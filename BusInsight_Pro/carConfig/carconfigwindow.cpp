#include "carconfigwindow.h"
#include "ui_carconfigwindow.h"
#include "appmessagebox.h"
#include "pulleyfilter.h"
#include "projectobject.h"
#include "devicelinkmanager.h"
#include "databasemanager.h"

#include <QDebug>
#include <QSettings>
#include <QtXlsx>
#include <QDomDocument>
#include <QFileDialog>
#include <QInputDialog>
#include <QComboBox>

#include "wizbus_flexray.h"
#include "wizbus_error.h"

static const QString carCfgPrmFrameName = "CemBackBoneFr06";
static const QList<QString> carConfigSignals { "VehCfgPrmBlkIDBytePosn1",
                                               "VehCfgPrmCCPBytePosn2",
                                               "VehCfgPrmCCPBytePosn3",
                                               "VehCfgPrmCCPBytePosn4",
                                               "VehCfgPrmCCPBytePosn5",
                                               "VehCfgPrmCCPBytePosn6",
                                               "VehCfgPrmCCPBytePosn7",
                                               "VehCfgPrmCCPBytePosn8",
                                               "VehCfgPrm_UB" };

static const QString carCfgPrmExtFrameName = "CemBackBoneFr23";
static const QList<QString> carConfigExtSignals{"VehCfgPrmExtBlkIDBytePosn1",
                                                "VehCfgPrmExtCCPBytePosn2",
                                                "VehCfgPrmExtCCPBytePosn3",
                                                "VehCfgPrmExtCCPBytePosn4",
                                                "VehCfgPrmExtCCPBytePosn5",
                                                "VehCfgPrmExtCCPBytePosn6",
                                                "VehCfgPrmExtCCPBytePosn7",
                                                "VehCfgPrmExtCCPBytePosn8",
                                                "VehCfgPrmExt_UB"};

CarConfigWindow::CarConfigWindow(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::CarConfigWindow)
    , m_lastDir("./")
{
    ui->setupUi(this);
    setWindowFlags(windowFlags() | Qt::Drawer);

    m_sendTimer = new QTimer(this);
    connect(m_sendTimer,&QTimer::timeout,this,&CarConfigWindow::onTimeOut);
    setSendStatus(false);

    connect(&AppSingleton<ProjectObject>::instance(),&ProjectObject::fxrNumChange,this,&CarConfigWindow::onFxrChnNumChange);
    onFxrChnNumChange(AppSingleton<ProjectObject>::instance().getChannelNum(Channel::FxrChannel));
}

CarConfigWindow::~CarConfigWindow()
{
    delete ui;
    sendStopCommand();
}

//根据文件的后缀来调用对应的解析函数
bool CarConfigWindow::parseFile(const QString &fileName)
{
    qDeleteAll(m_configData);
    m_configData.clear();
    m_isXlsxFile = false;

    QString suffix = QFileInfo(fileName).suffix();
    if(suffix=="ini") return parseIniFile(fileName);
    else if(suffix=="xlsx") return parseXlsxFile(fileName);
    else if(suffix=="vsysvar") return parseVsysvarFile(fileName);
    else if(suffix=="carconfig") return parseCarconfigFile(fileName);
    return false;
}

//从ini文件中读取car config参数
bool CarConfigWindow::parseIniFile(const QString &fileName)
{
    QSettings settings(fileName,QSettings::IniFormat);
    auto groups = settings.childGroups();
    for(const auto &group : groups)
    {
        CarConfigItem *item = new CarConfigItem;
        item->itemName = settings.value("itemName").toString();
        item->currentText = settings.value("currentIndex").toString();
        int size = settings.beginReadArray("Array");
        for(int i =0;i<size;++i)
        {
            settings.setArrayIndex(i);
            item->ccp = group;
            item->itemValues.append(settings.value("Value").toString());
            item->itemInfos.append(settings.value("Info").toString());
        }
        settings.endArray();
        settings.endGroup();
        m_configData.insert(item->ccp.toUInt(), item);
    }
    return true;
}

//从xlsx文件中读取car config参数
bool CarConfigWindow::parseXlsxFile(const QString &fileName)
{
    m_isXlsxFile = true;
    QXlsx::Document xlsx(fileName);
    QXlsx::Worksheet *sheet = xlsx.currentWorksheet();
    // 获取工作表的所有合并单元格
    QList<QXlsx::CellRange> mergedCells = sheet->mergedCells();

    // 遍历每个合并单元格
    // 遍历每个单元格
    for (int row = 1; row <= sheet->dimension().lastRow(); ++row)
    {
        QVariant mergedValueFirstColumn = sheet->read(row, 1);
        QList<QXlsx::CellRange> mergedCellsInSecondColumn;
        foreach (QXlsx::CellRange mergedRange, mergedCells)
        {
            if (mergedRange.firstRow() == row && mergedRange.firstColumn() == 2)
            {
                mergedCellsInSecondColumn.append(mergedRange);
            }
        }

        // 判断第一列的值有效且第二列的值存在时才进行打印
        if (mergedValueFirstColumn.isValid() && !mergedCellsInSecondColumn.isEmpty())
        {
            CarConfigItem *item = new CarConfigItem;

            item->ccp = mergedValueFirstColumn.toString();
            qInfo() << "Value in first column for row" << row << ":" << mergedValueFirstColumn;

            foreach (QXlsx::CellRange mergedRange, mergedCellsInSecondColumn)
            {
                QVariant mergedValueSecondColumn = sheet->read(mergedRange.firstRow(), mergedRange.firstColumn());
                item->itemName = mergedValueSecondColumn.toString();

                int leng = mergedRange.lastRow() - mergedRange.firstRow();
                for(int i = 0;i < leng + 1;i++)
                {
                    QVariant value = sheet->read(mergedRange.firstRow() + i,4);
                    qInfo() << "Value :" << value;
                    item->itemValues.append(value.toString());
                    QVariant value_2 = sheet->read(mergedRange.firstRow() + i,5);
                    qInfo() << "Value :" << value_2;
                    item->itemInfos.append(value_2.toString());
                }
                qDebug() << "Value in second column for row" << row << ":" << mergedValueSecondColumn;
            }
            m_configData.insert(item->ccp.toUInt(), item);
        }
    }
    qDebug() << "mergedCells.size():" << mergedCells.size();
    if(mergedCells.size() < 500) //进行简单区分，后续可能会有问题
    {
        AppMessageBox::information(this, tr("Tip"),tr("Please load the configuration table file '.xlsx'."));
        return false;
    }
    AppMessageBox::information(this,tr("Tip"),tr("Please continue loading the solution result file '.xlsx'."));
    if(!calXlsxFileResult())
    {
        return false;
    }
    return true;
}

//xlsx需要加载两次不同的文件，加载完成后才能取得对应参数
//这函数是处理第二次加载xlsx的加载
bool CarConfigWindow::calXlsxFileResult()
{
    QString cfgName = QFileDialog::getOpenFileName(this,
                                                   QString("Open Excel File"),
                                                   m_lastDir,
                                                   tr("Excel Files (*.xlsx)"));
    if (cfgName.isEmpty()) return false;
    m_lastDir = QFileInfo(cfgName).absolutePath();

    if (cfgName.endsWith("xlsx"))
    {
        QXlsx::Document xlsx(cfgName);


            QXlsx::Worksheet *sheet = xlsx.currentWorksheet();
            qInfo() << "row :" << sheet->dimension().lastRow();
            for(int i = 0;i < 11;i++){
                QVariant st1 = sheet->read(2,6+i);
                QString kind = st1.toString();

                QList<QVariant> list;
                quint32 index;
                QMap<quint32,QString> second;
                for (int row = 4; row <= sheet->dimension().lastRow(); ++row)
                {
                    QVariant indx = sheet->read(row,1);
                    index = indx.toUInt();

                    QVariant st = sheet->read(row, 6+i);
                    second.insert(index,st.toString());

                    //qInfo()<<"map :index : Value" << index << st.toString();
                }
                m_configKind.insert(kind,second);
                //qInfo() << "list :" << kind;
                //qInfo() << "====================";
            }

            QStringList items;
            for(const QString& kind : m_configKind.keys()) {
                items.append(kind);
            }

            if(items.size() < 3)
            {
                AppMessageBox::information(this,"提示","请加载正确的结算结果文件.xlsx");
                return false;
            }

            bool ok;
            QString selectedKind = QInputDialog::getItem(this, "Select ", "Choose a Vehicle Model:", items, 0, false, &ok,Qt::Drawer);
            if (!ok) return false; // 用户取消选择

            //updata config
            QMap<quint32, QString> updata;
            if (m_configKind.contains(selectedKind)) {
                updata = m_configKind.value(selectedKind);
                // 进一步处理 updata
                for(auto it = updata.begin();it != updata.end();it++){
                    quint32 index = it.key();
                    CarConfigItem *configItem = m_configData.value(index);
                    if(configItem){
                        configItem->currentText = it.value();
                    }else {
                        CarConfigItem *item_new = new CarConfigItem;
                        item_new->ccp = QString::number(index);
                        item_new->currentText = it.value();
                        m_configData.insert(item_new->ccp.toUInt(),item_new);
                    }
                }
            } else {
                qInfo() << "can not find.";
            }

    }
    return true;
}

//从vsysvar文件中读取car config参数
bool CarConfigWindow::parseVsysvarFile(const QString &fileName)
{
    QDomDocument document;
    QFile file(fileName);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        return false;
    } else {
        QByteArray text = file.readAll();
        QTextCodec::ConverterState state;
        QTextCodec *codec = QTextCodec::codecForName("UTF-8");
        QString strtext = codec->toUnicode( text.constData(), text.size(), &state);
        if (state.invalidChars > 0) {
            strtext = QTextCodec::codecForName( "GBK" )->toUnicode(text);
        }
        else {
            strtext = text;
        }

        if (!document.setContent(strtext)) {
            return false;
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
    return true;
}

//从carconfig文件中读取car config参数
bool CarConfigWindow::parseCarconfigFile(const QString &fileName)
{
    QDomDocument document;
    QFile file(fileName);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        return false;
    } else {
        if (!document.setContent(&file)) {
            return false;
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
    return true;
}

//根据解析文件得到的car config数据来创建car confige的配置控件
void CarConfigWindow::createConfigControls()
{
    QVBoxLayout *areaLayout = new QVBoxLayout(ui->scrollArea->widget());
    for (auto iter = m_configData.begin(); iter != m_configData.end(); iter++) {
        QGroupBox *groupBox = new QGroupBox;
        QString typeName = iter.value()->itemName;

        /// @date: 2023.12.11 change by jyq
        /// @brief:如果读取配置表与结算结果不符，则不创建ui
        if(typeName == "") continue;

        groupBox->setTitle(iter.value()->ccp + " - " + typeName);
        QHBoxLayout *hlayout = new QHBoxLayout;

        QComboBox *cmbValueBox = new QComboBox;
        cmbValueBox->addItems(iter.value()->itemValues);
        cmbValueBox->setFixedWidth(100);
        QComboBox *cmbInfoBox = new QComboBox;

        //取消鼠标滚轮
        PulleyFilter *filter = new PulleyFilter(cmbInfoBox);
        filter->setObject(cmbInfoBox);
        cmbInfoBox->installEventFilter(filter);

        cmbInfoBox->addItems(iter.value()->itemInfos);
        cmbInfoBox->setFixedWidth(500);

        cmbValueBox->setCurrentText(iter.value()->currentText);
        cmbInfoBox->setCurrentIndex(cmbValueBox->currentIndex());

        cmbValueBox->setObjectName(iter.value()->ccp);

        connect<void(QComboBox::*)(int)>(cmbInfoBox, &QComboBox::currentIndexChanged, cmbValueBox, &QComboBox::setCurrentIndex);
        connect<void(QComboBox::*)(int)>(cmbValueBox, &QComboBox::currentIndexChanged, cmbInfoBox, &QComboBox::setCurrentIndex);
        connect<void(QComboBox::*)(int)>(cmbValueBox, &QComboBox::currentIndexChanged, this, &CarConfigWindow::updateConfigValue);
        hlayout->addWidget(cmbValueBox);
        hlayout->addWidget(cmbInfoBox);
        hlayout->addItem(new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum));

        groupBox->setLayout(hlayout);
        groupBox->adjustSize();
        areaLayout->addWidget(groupBox);

    }
    ui->scrollArea->widget()->setLayout(areaLayout);
}

//销毁所有的car confige的配置控件
void CarConfigWindow::destoryConfigControls()
{
    if(ui->scrollArea->widget()->layout())
    {
        QLayout *layout = ui->scrollArea->widget()->layout();
        QLayoutItem *child;
        while ((child = layout->takeAt(0)) != nullptr)
        {
            delete child->widget();
            delete child;
        }
        delete layout;
    }
}

//设置CarConfig的运行状态
void CarConfigWindow::setSendStatus(bool running)
{
    ui->startBtn->setVisible(!running);
    ui->stopBtn->setVisible(running);

    ui->loadBtn->setEnabled(!running);
    ui->chnComboBox->setEnabled(!running);
    ui->intervalSpinBox->setEnabled(!running);
    ui->scrollArea->setEnabled(!running);

    if(running)
    {
        m_sendTimer->start(ui->intervalSpinBox->value());
    }
    else
    {
        m_sendTimer->stop();
        sendStopCommand();
    }
}

//通过ccp计算出对应的value
quint8 CarConfigWindow::getCCPConfigValue(quint32 ccp)
{
    if(!m_configData.contains(ccp)) return 0;
    CarConfigItem *item = m_configData[ccp];
    //carconfig:解析.excel文件时用16进制填写
    if(m_isXlsxFile)
    {
        for(auto &elem : item->itemValues) {
            if(elem == item->currentText) {
                bool ok;
                return elem.toUInt(&ok,16);
            }
        }
    }
    else
    {
        for(auto &elem : item->itemValues) {
            if(elem == item->currentText) {
                return elem.toUInt();
            }
        }
    }
    return 0;
}

//carconfig的数据需要一直更新CemBackBoneFr06和CemBackBoneFr23信号的两个值
//这个通过skd修改完数据后再通知skd继续发送
void CarConfigWindow::updateFrMsgSignal(const QString &frameName, const QList<QString> sigNames, const QVector<double> sigPhyValue)
{
    const QString vChnName = ui->chnComboBox->currentText();
    const QString rChnName = AppSingleton<DeviceLinkManager>::instance().getRealName(vChnName);
    if(rChnName.isEmpty()) return;
    auto *network = AppSingleton<DataBaseManager>::instance().getFibexNetwork(vChnName);
    if(!network) return;

    int ret = 0;
    for(int i =0;i<sigNames.size();++i)
    {
        ret = wbChangeFrSignalPhyValue(rChnName.toLatin1().data(),
                                       frameName.toLatin1().data(),
                                       sigNames[i].toLatin1().data(),
                                       sigPhyValue[i]);
        if(ret!=SUCCESS) qDebug() << ret;
    }
    ret = wbStartSendFrFrame(rChnName.toLatin1().data(),frameName.toLatin1().data(),0x04);
    if(ret!=SUCCESS) qDebug() << ret << rChnName << frameName;
}

//通知sdk停止发送carconfig数据
void CarConfigWindow::sendStopCommand()
{
    const QString vChnName = ui->chnComboBox->currentText();
    const QString rChnName = AppSingleton<DeviceLinkManager>::instance().getRealName(vChnName);
    if(rChnName.isEmpty()) return;
    int ret = 0;
    ret = wbStopSendFrFrame(rChnName.toLatin1(),carCfgPrmFrameName.toLatin1().data());
    if(ret!=SUCCESS) qDebug() << ret;
    ret = wbStopSendFrFrame(rChnName.toLatin1(),carCfgPrmExtFrameName.toLatin1().data());
    if(ret!=SUCCESS) qDebug() << ret;
}

//修改页面中可选Channel的数量
void CarConfigWindow::onFxrChnNumChange(int num)
{
    int curIdx = ui->chnComboBox->currentIndex();
    int newIdx = 0;
    if(curIdx<num) newIdx = qMax(0,curIdx);
    else on_stopBtn_clicked();

    ui->chnComboBox->clear();
    for(int i =0;i<num;++i)
    {
        QString vName = QString("FlexRay-%1").arg(i+1);
        ui->chnComboBox->addItem(vName);
    }
    ui->chnComboBox->setCurrentIndex(newIdx);
}

//根据用户修改carconfig控件的选项来修改carconfig参数
void CarConfigWindow::updateConfigValue()
{
    QComboBox *cmb = qobject_cast<QComboBox*>(sender());
    CarConfigItem *item = m_configData[cmb->objectName().toUInt()];
    if (item == nullptr) return;
    item->currentText = cmb->currentText();
}

//根据用户设置的Update Interval来定时更新CemBackBoneFr06和CemBackBoneFr23信号的值
void CarConfigWindow::onTimeOut()
{
    //frame06
    QVector<double> sendArray1(9,0.0);
    sendArray1[0] = m_blkId;
    sendArray1[8] = 1;
    for(int i=1;i<=7;++i)
    {
        quint32 bytePos = i + 1;
        quint32 ccp = bytePos + (m_blkId * 7 - 6) - 2;
        quint8 value = getCCPConfigValue(ccp);
        sendArray1[i] = value;
    }
    updateFrMsgSignal(carCfgPrmFrameName, carConfigSignals, sendArray1);

    //frame23
    QVector<double> sendArray2(9,0.0);
    sendArray2[0] = m_blkId;
    sendArray2[8] = 1;
    for(int i=1;i<=7;++i)
    {
        quint32 bytePos = i + 1;
        quint32 ccp = bytePos + 504 + (m_blkId * 7 - 6) - 2;
        quint8 value = getCCPConfigValue(ccp);
        sendArray2[i] = value;
    }
    updateFrMsgSignal(carCfgPrmExtFrameName, carConfigExtSignals, sendArray2);

    //update
    if(++m_blkId >= 0x49) m_blkId = 1;
}

//弹出对话框，供用户选择carconfig文件
void CarConfigWindow::on_loadBtn_clicked()
{
    const QString fileName = QFileDialog::getOpenFileName(this,
                                                          "Choose Config File",
                                                          m_lastDir,
                                                          "Car Cofnig File (*.carconfig *.vsysvar *.xlsx);;All Files (*.*)");
    if(fileName.isEmpty()) return;
    m_lastDir = QFileInfo(fileName).absolutePath();
    ui->pathLineEdit->setText(fileName);

    destoryConfigControls();
    bool ret = parseFile(fileName);
    if(ret)
    {
        createConfigControls();
    }
    ui->startBtn->setEnabled(ret);
}

//停止发送、清空路径、并删除所有carconfig的控件
void CarConfigWindow::on_clearBtn_clicked()
{
    on_stopBtn_clicked();
    ui->pathLineEdit->clear();
    ui->startBtn->setEnabled(false);
    destoryConfigControls();
}

//运行carconfig功能
void CarConfigWindow::on_startBtn_clicked()
{
    const QString vChnName = ui->chnComboBox->currentText();
    if(vChnName.isEmpty())
    {
        AppMessageBox::information(this,tr("Start Failed"),tr("Bus interface name cannot be empty."));
        return;
    }

    auto &dbObj = AppSingleton<DataBaseManager>::instance();
    if(dbObj.getDataBaseLoadState(Channel(Channel::FxrChannel,vChnName))!=Loaded)
    {
        AppMessageBox::information(this,tr("Start Failed"),tr("Please load the database before using this feature."));
        return;
    }

    m_blkId = 1;
    setSendStatus(true);
}

//停止发送
void CarConfigWindow::on_stopBtn_clicked()
{
    setSendStatus(false);
}

//隐藏界面
void CarConfigWindow::on_closeBtn_clicked()
{
    hide();
}
