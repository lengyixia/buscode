#include "messagesettings.h"
#include "ui_messagesettings.h"
#include "configframemodel.h"
#include "editframedialog.h"
#include <QTimer>
#include "Debus_IOController.h"
#include "iodeviceinfo.h"
#include "configsignal.h"
#include "Debus_Types.h"

MessageSettings::MessageSettings(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::MessageSettings)
{
    ui->setupUi(this);
    setWindowFlags(windowFlags() & ~Qt::WindowContextHelpButtonHint);
    setWindowTitle("Message Settings");
    queryDeviceInfo();
    initModel();
}

MessageSettings::~MessageSettings()
{
    delete ui;
}

void MessageSettings::initModel()
{
    p_model = new ConfigFrameModel(m_frameList);
    ui->tableView->setModel(p_model);
    ui->tableView->horizontalHeader()->setSectionResizeMode(QHeaderView::ResizeMode::Stretch);
}

void MessageSettings::queryDeviceInfo()
{
    // 获取配置到设备中的消息
    QList<IOMsgConfig> configs;
    IODeviceInfo::getInstance().getMsgInMsgTable(configs);

    // 获取配置到设备中的信号
    QList<IOSigConfig> signalConfigs;
    IODeviceInfo::getInstance().getSignalInSigTable(signalConfigs);

    // 获取消息与信号的映射信息
    QList<IOSignalInMsg> signalMappings;
    IODeviceInfo::getInstance().getMsgSignalMapping(signalMappings);

    // 获取信号与IO的映射关系
    QList<IOSignalConnector> signalConnectors;
    IODeviceInfo::getInstance().getIOPortSignalMapping(signalConnectors);

    for (const auto &signalMapping: signalMappings)
    {
        p_model->appendNewRow(m_frameList.size());
        auto objframe = m_frameList.last();
        const auto &sourceFrame = configs[signalMapping.msgIndex];
        objframe->setMaxDlc(sourceFrame.msgInfo.dataLen);
        objframe->setFrameId(sourceFrame.msgInfo.msgId);
        objframe->setIsUseBrs(sourceFrame.msgInfo.option);
        objframe->setFrameName(sourceFrame.msgInfo.msgName);
        objframe->setIsUseCanFD(sourceFrame.msgInfo.option);
        objframe->setFrameLength(sourceFrame.msgInfo.dataLen);
        for (int i = 0; i < signalMapping.sigNum; i++)
        {
            auto &sigInfo = signalMapping.SigInfo[i];
            auto &sourceSignal = signalConfigs[sigInfo.sigindex];
            auto &signalIOMapping = signalConnectors[sigInfo.sigindex];
            ConfigSignal *configSignal = new ConfigSignal;
            configSignal->setFactor(sourceSignal.sigInfo.factor);
            configSignal->setOffset(sourceSignal.sigInfo.offset);
            configSignal->setIOType(signalIOMapping.ioType);
            configSignal->setEndPosition(signalIOMapping.endIoIndex);
            configSignal->setStartPosition(signalIOMapping.startIoIndex);
            configSignal->setStartbit(sourceSignal.sigInfo.startBit);
            configSignal->setInitValue(sourceSignal.sigInfo.initValue);
            configSignal->setValueType(sourceSignal.sigInfo.valueType);
            configSignal->setSignalName(sourceSignal.sigInfo.signalName);
            configSignal->setIsBigEndian(sourceSignal.sigInfo.byteOrder);
            configSignal->setSignalLength(sourceSignal.sigInfo.sigLen);
            objframe->appendConfigSignal(configSignal);
        }
    }
}

void MessageSettings::on_tb_addMessage_clicked()
{
    dynamic_cast<ConfigFrameModel*>(ui->tableView->model())->appendNewRow(m_frameList.size());
}

void MessageSettings::on_tb_deleteMessage_clicked()
{
    auto index = ui->tableView->currentIndex();
    int row = index.row();
    p_model->removeFrame(row);
    ui->tableView->update();
}

void MessageSettings::on_tableView_doubleClicked(const QModelIndex &index)
{
    if (!index.isValid())
        return;
    int row = index.row();
    if (row > (m_frameList.size() - 1))
        return;
    auto frame = m_frameList[row];
    EditFrameDialog dialog(frame);
    dialog.getFrameInfo();
}

void MessageSettings::on_pb_apply_clicked()
{
    int message_index = 0;
    int signal_index = 0;
    // 将消息添加至消息表，同时将信号添加至信号表中
    QList<IOMsgConfig> msgConfigs;
    for (const auto &frame: m_frameList)
    {
        IOMsgConfig msgConfig;
        msgConfig.index = message_index;
        msgConfig.msgInfo.msgId = frame->getFrameId();
        msgConfig.msgInfo.dataLen = frame->getFrameLength();
        std::string frameName = frame->getFrameName().toStdString();
        // 此处可能出现异常
        memcpy(msgConfig.msgInfo.msgName, frameName.data(), frameName.size());

        // 将信号添加至信号表中
        const auto &signalConfigs = frame->getContainedSignals();
        QList<IOSigConfig> signalInfo;
        for (const auto &signalConfig: signalConfigs)
        {
            IOSigConfig sigInfo;
            sigInfo.index = signal_index;
            sigInfo.sigInfo.factor = signalConfig->getFactor();
            sigInfo.sigInfo.offset = signalConfig->getOffset();
            sigInfo.sigInfo.sigLen = signalConfig->getSignalLength();
            sigInfo.sigInfo.startBit = signalConfig->getStartbit();
            sigInfo.sigInfo.byteOrder = signalConfig->getIsBigEndian();
            sigInfo.sigInfo.initValue = signalConfig->getInitValue();
            sigInfo.sigInfo.valueType = signalConfig->getValueType();
            std::string signalName = signalConfig->getSignalName().toStdString();
            // 此处可能出现异常
            memcpy(sigInfo.sigInfo.signalName, signalName.data(), signalName.size());
            signalInfo.append(sigInfo);
        }
        IODeviceInfo::getInstance().setSignalToSigTable(signalInfo);
    }
    IODeviceInfo::getInstance().setMsgToMsgTable(msgConfigs);

    // 配置消息与信号的映射，以及信号与IO口映射
    message_index = 0;
    signal_index = 0;
    QList<IOSignalInMsg> signalMsgMappings;
    QList<IOSignalConnector> ioConnectors;
    for (const auto &frame: m_frameList)
    {
        const auto &signalConfigs = frame->getContainedSignals();
        IOSignalInMsg signalMsgMapping;
        signalMsgMapping.msgIndex = message_index++;
        signalMsgMapping.sigNum = signalConfigs.size();
        for (int i = 0; i < signalConfigs.size(); i++)
        {
            const auto &containedSignal = signalConfigs[i];
            IOSignalConnector ioConnector;
            ioConnector.ioType = containedSignal->getIOType();
            ioConnector.sigIndex = signal_index;
            ioConnector.endIoIndex = containedSignal->getEndPosition();
            ioConnector.startIoIndex = containedSignal->getStartPosition();
            ioConnectors.append(ioConnector);
            signalMsgMapping.SigInfo[i].sigindex = signal_index++;
            signalMsgMapping.SigInfo[i].startBit = signalConfigs[i]->getStartbit();
        }
        signalMsgMappings.push_back(signalMsgMapping);
    }
    IODeviceInfo::getInstance().setMsgSignalMapping(signalMsgMappings);
    IODeviceInfo::getInstance().setIOPortSignalMapping(ioConnectors);
}

void MessageSettings::on_pb_cancel_clicked()
{
    reject();
}
