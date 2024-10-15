#include "LdfFile.h"
#include "MyUtility.h"

#include <QFileInfo>
#include <QTextStream>
#include <QRegularExpression>
#include <QRegularExpressionMatch>

namespace ASAM {
namespace LDF {

File::File()
{
    m_pNetwork = new LdfNetwork();
}

File::~File()
{
    delete m_pNetwork;
}

bool File::load(const QString &fileName)
{
    QFile inFile(fileName);
    QString line;

    if (!inFile.open(QIODevice::ReadOnly | QIODevice::Text)) {
        return false;
    }

    m_fileName = fileName;
    QString baseName = QFileInfo(fileName).baseName();
    m_pNetwork->setName(baseName);

    QTextStream in(&inFile);

    while (!in.atEnd()) {
        line = in.readLine().simplified();
        if (line.startsWith("LIN_protocol_version", Qt::CaseInsensitive)) {
            parseLinProtocolVersion(line);
        } else if (line.startsWith("LIN_language_version",Qt::CaseInsensitive)) {
            parseLinLanguageVersion(line);
        } else if (line.startsWith("LIN_speed",Qt::CaseInsensitive)) {
            parseBaudrate(line);
        } else if(line.startsWith("Signal_groups",Qt::CaseInsensitive) ||
                  line.startsWith("Signal_encoding_types",Qt::CaseInsensitive) ||
                  line.startsWith("Nodes",Qt::CaseInsensitive) ||
                  line.startsWith("Signals",Qt::CaseInsensitive) ||
                  line.startsWith("Frames",Qt::CaseInsensitive) ||
                  line.startsWith("Schedule_tables",Qt::CaseInsensitive) ||
                  line.startsWith("Signal_representation",Qt::CaseInsensitive) ||
                  line.startsWith("Event_triggered_frames",Qt::CaseInsensitive) ||
                  line.startsWith("Node_attributes",Qt::CaseInsensitive)) {
            line = line.split("//").at(0);
            QStack<char> fieldStack;
            fieldStack.push('{');

            // get different difinition like Siganls, Frames...
            // may cuase problem, but currently almost all problem with format ignored
            // TODO(tang): refactor whole parsing logic to fit some rare condition, maybe add error type
            while (!fieldStack.isEmpty()) {
                QString tempLine = in.readLine().simplified();
                tempLine = tempLine.split("//").at(0);
                for (auto &singleChar : tempLine) {
                    if (singleChar == '{') {
                        fieldStack.push('{');
                    } else if (singleChar == '}')
                        fieldStack.pop();
                }
                line.append(tempLine);
            }

            if (line.startsWith("Signal_groups", Qt::CaseInsensitive)) {
                parseSignalGroups(line);
            } else if (line.startsWith("Signal_encoding_types", Qt::CaseInsensitive)) {
                parseSignalEncodingTypes(line);
            } else if (line.startsWith("Nodes", Qt::CaseInsensitive)) {
                parseNodes(line);
            } else if (line.startsWith("Signals", Qt::CaseInsensitive)) {
                parseSiganals(line);
            } else if (line.startsWith("Frames", Qt::CaseInsensitive)) {
                parseFrames(line);
            } else if (line.startsWith("Node_attributes", Qt::CaseInsensitive)) {
                // parseNodeAttributes(line);
            } else if (line.startsWith("Event_triggered_frames", Qt::CaseInsensitive)) {
                parseEventTriggeredFrames(line);
            } else if (line.startsWith("Schedule_tables", Qt::CaseInsensitive)) {
                parseScheduleTables(line);
            } else if (line.startsWith("Signal_representation", Qt::CaseInsensitive)) {
                parseSignalRepresentation(line);
            }
        }
    }
    inFile.close();
    return true;
}

void File::parseLinProtocolVersion(QString &text) {
    QRegularExpression regex;
    QRegularExpressionMatch match;
    regex.setPatternOptions(QRegularExpression::CaseInsensitiveOption);
    regex.setPattern("^LIN_protocol_version *= *\"(.*)\"\\s*;\\s*");
    match = regex.match(text);
    if (match.hasMatch()) {
        m_pNetwork->setProtocolVersion(match.captured(1));
    }
}

void File::parseLinLanguageVersion(QString &text) {
    QRegularExpression regex;
    QRegularExpressionMatch match;
    regex.setPatternOptions(QRegularExpression::CaseInsensitiveOption);
    regex.setPattern("^LIN_language_version *= *\"(.*)\"\\s*;\\s*");
    match = regex.match(text);
    if (match.hasMatch()) {
        m_pNetwork->setLanguageVersion(match.captured(1));
    }
}

void File::parseBaudrate(QString &text) {
    QRegularExpression regex;
    QRegularExpressionMatch match;
    regex.setPatternOptions(QRegularExpression::CaseInsensitiveOption);
    regex.setPattern("^Lin_speed *= *(.*?) *kbps *; *");
    match = regex.match(text);
    if (match.hasMatch()) {
        m_pNetwork->setBaudrate(match.captured(1).toDouble());
    }
}

void File::parseNodes(QString &line){
    QRegularExpression regex;
    QRegularExpressionMatch match;
    regex.setPatternOptions(QRegularExpression::CaseInsensitiveOption);
    regex.setPattern("^Nodes *{ *Master *: *(\\w+?) *, *(.+?) *ms *, *(.+?) *ms *.*; *Slaves *: *(.+?) *; *}");
    match = regex.match(line);
    if(match.hasMatch()){
        QString masterName = match.captured(1);
        double timeBase = match.captured(2).toDouble();
        double jitter = match.captured(3).toDouble();
        m_pNetwork->addNode(masterName, new LdfMasterNode(masterName, timeBase, jitter));

        QStringList slaver_list = match.captured(4).split(",", QString::SkipEmptyParts);

        for (auto slaveNodeName : slaver_list) {
            m_pNetwork->addNode(slaveNodeName.simplified(), new LdfSlaveNode(slaveNodeName.simplified()));
        }
    }
}

void File::parseSiganals(QString &line){
    QRegularExpression regex;
    QRegularExpressionMatch match;
    regex.setPatternOptions(QRegularExpression::CaseInsensitiveOption);
    /// @date: 2024.09.30 change by mahg修改
    /// @brief:此处正则表达式对初始值以数组形式出现的匹配错误
    /// 如 SWC_PartNumber_60_1: 32, {0,0,0,0}, SWC, VCU_Pro;
    /// LowBeamReq:               24, {0,0,0}, RLS, BCM;
    ///信号名称:LowBeamReq,size_bit=24,初始值={0,0,0},以数组形式呈现，发送节点=RLS，接收节点=BCM
    /// 这种情形会导致找不到信号列表的末尾，加上必须以}结尾的限定
//    regex.setPattern("^Signals *{ *(.*?) *}");
    regex.setPattern("^Signals *{ *(.*?) *}$");
    match = regex.match(line);

    if (!match.hasMatch()) {
        return;
    }

    QString subString = match.captured(1);
//    regex.setPattern("(\\w*) *: *(\\d+) *, *([\\dxA-F]+|\\{.+\\}) *, *(.*?) *; *");
    regex.setPattern("(\\w*) *: *(\\d+) *, *([\\dxA-F]+|{(.+)}) *, *(.*?) *; *");
    while(subString.length() > 0)
    {
        //1: signal name
        //2: signal size
        //3: initial value (scale or array)
        //4: array initial value(if exist)
        //5: publisher node and subscribe node

        match = regex.match(subString);
        if(match.hasMatch()){
            QString signalName = match.captured(1);
            quint8 bitLength = match.captured(2).toUInt();
            LdfSignalValueType valueType = LdfSignalValueType::eArrayValue;
            QVector<qint16> initValue;
            if (match.captured(4).isEmpty()) {
                initValue.push_back(qint16(string2IntByStream(match.captured(3).simplified())));
                valueType = LdfSignalValueType::eScalarValue;
            } else {
                QStringList arrayInitValue = match.captured(4).split(",", QString::SkipEmptyParts);
                for (auto value : arrayInitValue) {
                    initValue.push_back(qint16(string2IntByStream(value.simplified())));
                }
            }
            QStringList receiverNodeList = match.captured(5).split(",", QString::SkipEmptyParts);
            QString signalPublishedNodeName = receiverNodeList[0].simplified();
            LdfNode *publisher = m_pNetwork->getNodeByName(signalPublishedNodeName);
            QMap<QString, LdfNode*> subscribers;
            for(int i = 1;i<receiverNodeList.size();i++) {
                QString nodeName(receiverNodeList[i]);
                subscribers.insert(nodeName, m_pNetwork->getNodeByName(nodeName));
            }

            m_pNetwork->addSignal(signalName, new LdfSignal(signalName, bitLength, valueType, initValue, publisher, subscribers));
        }
        QString all = match.captured(0);
        int rightSize = subString.length() - match.captured(0).length();
        if (rightSize >0) {
            subString = subString.right(rightSize);
        } else
            subString = "";
    }
}

void File::parseFrames(QString &line){
    QRegularExpression regex;
    QRegularExpressionMatch match;
    regex.setPatternOptions(QRegularExpression::CaseInsensitiveOption);
    regex.setPattern("^Frames *{ *(.*) *}");
    match = regex.match(line);
    if(match.hasMatch()){
        QString subString= match.captured(1);
        while(subString.length() > 0){
            regex.setPattern("((\\w+?) *: *(\\w+) *, *(\\w+) *,? *(\\d*?) *{ *(.*?) *})");
            //capture 1: the total string
            //capture 2: frame name
            //capture 3: frame ID
            //capture 4: frame transmiter(NodeName)
            //capture 5: frame length(maybe is null)
            //capture 6: signals
            match = regex.match(subString);
            if(match.hasMatch()){
                QString frameName = match.captured(2).simplified();
                quint8 frameId = quint8(string2IntByStream(match.captured(3).simplified()));
                QString publisher = match.captured(4).simplified();
                LdfNode *pPublisher = m_pNetwork->getNodeByName(publisher);
                if (pPublisher == nullptr) {
                    qInfo() << "no node named" << publisher << "existed";
                    return;
                }
                quint8 frameSize = match.captured(5).simplified().toUInt();
                QMap<QString, SignalOffset> linSignals;
                QMap<QString, LdfNode*> subscribers;
                QStringList signalsInfo = match.captured(6).simplified().split(";", QString::SkipEmptyParts);
                if (!signalsInfo.isEmpty()) {
                    signalsInfo[signalsInfo.size()-1].remove(";");
                }
                for(auto elem:signalsInfo){
                    QStringList sigInfo = elem.split(",", QString::SkipEmptyParts);
                    if (sigInfo.size() > 1) {
                        QString signalName = sigInfo.at(0).simplified();
                        LdfSignal *signal = m_pNetwork->getSignalByName(signalName);
                        if (signal == nullptr) {
                            qInfo() << "no signal named" << signalName << "existed";
                            return;
                        }
                        subscribers = signal->subscribers();
                        quint8 offset = sigInfo.at(1).simplified().toUInt();
                        SignalOffset signalOffset({offset, signal});
                        linSignals.insert(signalName, signalOffset);
                    }
                }
                m_pNetwork->addFrame(frameId, new LdfFrame(frameName, frameId, pPublisher, frameSize, linSignals, subscribers));
            }
            int rightSize = subString.length() - match.captured(0).length();
            if(rightSize >0) subString = subString.right(rightSize);
            else subString = "";
        }
        // qDebug()<<m_messages->MessagesList[1]->frmName;
    }
}

void File::parseEventTriggeredFrames(QString &line)
{
    QRegularExpression regex;
    QRegularExpressionMatch match;
    regex.setPatternOptions(QRegularExpression::CaseInsensitiveOption);
    regex.setPattern("^Event_triggered_frames *{ *(.*?) *}");
    match = regex.match(line);
    if(match.hasMatch()){
        QString subString = match.captured(1);
        while(subString.length() > 0){
            regex.setPattern("((\\w+?) *: *(\\w+?) *, *(\\w+?) *, *(.+?) *;)");
            match = regex.match(subString);
            if(match.hasMatch()){
                QString name = match.captured(2);
                QString collisionTableName = match.captured(3);
                quint8 id = match.captured(4).toUInt();
                QStringList triggerFrmInfo = match.captured(5).remove(" ").split(",");
                QList<LdfFrame *> referencedFrames;
                for (auto elem : triggerFrmInfo) {
                    LdfFrame *frame = m_pNetwork->getFrameByName(elem);
                    referencedFrames.push_back(frame);
                }
                m_pNetwork->addEventTriggeredFrame(id, new EventTriggeredFrame(id, name, collisionTableName, referencedFrames));
            }
            int rightSize = subString.length() - match.captured(1).length() - 1;
            if (rightSize > 0) subString = subString.right(rightSize);
            else subString = "";
        }
        //     qDebug()<<m_eventFrames->EventTriggeredFramesList[0]->triggerFrmName[1];
    }
}
void File::parseNodeAttributes(QString &line) {}
void File::parseScheduleTables(QString &line)
{
    QRegularExpression regex;
    QRegularExpressionMatch match;
    regex.setPatternOptions(QRegularExpression::CaseInsensitiveOption);
    regex.setPattern("^Schedule_tables *{ *(.*) *}");
    match = regex.match(line);
    if(match.hasMatch()){
        QString subString = match.captured(1);
        while(subString.length() > 0){
            regex.setPattern("((\\w+) *{(.*?; *?)})");
            match = regex.match(subString);
            QString totalStr = match.captured(0);
            QString tableName = match.captured(2);
            QStringList rawCommandInfos = match.captured(3).split(';', QString::SkipEmptyParts);
            QList<CommandInfo> commandInfos;
            DelayList list;
            for (auto info : rawCommandInfos) {
                regex.setPattern(" *(\\w*) *({ *(.*) *})? *delay *([\\d\\.]*) *ms *");
                match = regex.match(info);
                if (!match.hasMatch()) {
                    continue;
                }

                QString name = match.captured(1);
                QString commandParameter = "";
                double time = match.captured(4).toDouble();
                list.insert(name, time);
                commandInfos.append({time, 0, name, match.captured(2)});
            }

            LdfScheduleTable *table = new LdfScheduleTable(tableName, list);
            table->setCommandInfos(commandInfos);
            m_pNetwork->addScheduleTable(tableName, table);

            int rightSize = subString.length() - totalStr.length();
            if(rightSize > 0) subString = subString.right(rightSize);
            else subString = "";
        }
    }
}
void File::parseSignalGroups(QString &line) {}

void File::parseSignalEncodingTypes(QString &line)
{
    QRegularExpression regex;
    QRegularExpressionMatch match;
    regex.setPatternOptions(QRegularExpression::CaseInsensitiveOption);
    regex.setPattern("^Signal_encoding_types *{ *(.*) *}");
    match = regex.match(line);
    if (match.hasMatch()) {
        QString subString = match.captured(1);

        while(subString.length() > 0){
            //1. type name
            //2. type value
            regex.setPattern("(\\w+) *{ *(.*?) *}");
            match = regex.match(subString);
            if (match.hasMatch()) {
                QString encodingName = match.captured(1);
                LdfSigEncodingRule *encodingRule = new LdfSigEncodingRule(encodingName);
                QMap<quint32, QString> logicalValues;
                QList<PhysicalValue> physicalValues;
                LdfSignalValueEncodeType encodingType = LdfSignalValueEncodeType::eDefaultEncodeType;

                QString subText = match.captured(2);
                QStringList valueList = subText.split(";", QString::SkipEmptyParts);
                for (QString elem : valueList) {
                    QStringList subTemp = elem.split(",", QString::SkipEmptyParts);
                    int size = subTemp.size();
                    //qDebug()<<subTemp;
                    if (subTemp[0].simplified().compare(kLogicalValue, Qt::CaseInsensitive) == 0) {
                        if (size > 1) {
                            quint32 rawValue = quint32(string2IntByStream(subTemp[1].simplified()));
                            QString description = (size == 3) ? subTemp[2].remove("\"") : "";
                            logicalValues.insert(rawValue, description.simplified());
                        }
                    } else if (subTemp[0].simplified().compare(kPhysicalValue, Qt::CaseInsensitive) == 0) {
                        if (size > 4){
                            quint32 minValue = subTemp[1].simplified().toUInt();
                            quint32 maxValue = subTemp[2].simplified().toUInt();
                            double scale = subTemp[3].simplified().toDouble();
                            double offset = subTemp[4].simplified().toDouble();
                            QString description = (size == 6) ? subTemp[5].simplified().remove("\"") : "";
                            physicalValues.append({minValue, maxValue, scale, offset, description});
                        }
                    } else if (subTemp[0].simplified().compare(kBcdValue, Qt::CaseInsensitive) == 0) {
                        encodingType = LdfSignalValueEncodeType::eBcdValue;
                    } else if (subTemp[0].simplified().compare(kAsciiValue, Qt::CaseInsensitive) == 0) {
                        encodingType = LdfSignalValueEncodeType::eAsciiValue;
                    } else {
                        qInfo() << "error encoding type";
                        return;
                    }
                }

                encodingRule->setEncoingType(encodingType);
                encodingRule->setLogicalValue(logicalValues);
                encodingRule->setPhysicalValue(physicalValues);
                encodingRule->initializeExtremum();

                m_pNetwork->addSigEncodingRule(encodingName, encodingRule);
            } else {
                return;
            }
            int rightSize = subString.length() - match.captured(0).length();
            if(rightSize > 0) subString = subString.right(rightSize);
            else subString = "";
        }
        //  qDebug()<<m_signalEncodingTypes->signalEncodingTypeList[3]->physicalValueList[1]->description;
    }
}

void File::parseSignalRepresentation(QString &line)
{
    QRegularExpression regex;
    QRegularExpressionMatch match;
    regex.setPatternOptions(QRegularExpression::CaseInsensitiveOption);
    regex.setPattern("^Signal_representation *{ *(.*) *}");
    match = regex.match(line);
    if (match.hasMatch()) {
        QString subString = match.captured(1);
        QStringList encodingTypeGroup = subString.split(";", QString::SkipEmptyParts);
        for (QString elem : encodingTypeGroup) {
            QStringList subelem = elem.split(":", QString::SkipEmptyParts);

            if (subelem.size() < 2) {
                return;
            }

            QString encodingRuleName = subelem[0].simplified();
            LdfSigEncodingRule *rule = m_pNetwork->getSigEncodingRuleByName(encodingRuleName);
            if (rule == nullptr) {
                return;
            }

            QStringList signalnames = subelem[1].split(",", QString::SkipEmptyParts);
            for (auto name : signalnames) {
                LdfSignal *signal = m_pNetwork->getSignalByName(name.simplified());
                if (signal == nullptr) {
                    return;
                }

                signal->setEncodingRule(rule);
            }
        }
    }
}

}
}
