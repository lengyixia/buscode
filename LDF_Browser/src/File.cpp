#include "inc/File.h"
#include <QFile>
#include <QDebug>
#include <QStack>
#include <QRegularExpression>
#include <QRegularExpressionMatch>


namespace Vector {
    namespace LDF {


//File::File(){

//}
void File::parseLinProtocolVersion(QString text){
    QRegularExpression regex;
    QRegularExpressionMatch match;
    regex.setPatternOptions(QRegularExpression::CaseInsensitiveOption);
    regex.setPattern("^LIN_protocol_version *= *\"(.*)\";");
    match = regex.match(text);
    if(match.hasMatch()){
        m_linversion->LinProtocolVersion = match.captured(1);
    }
}
void File::parseLinLanguageVersion(QString text){
    QRegularExpression regex;
    QRegularExpressionMatch match;
    regex.setPatternOptions(QRegularExpression::CaseInsensitiveOption);
    regex.setPattern("^LIN_language_version *= *\"(.*)\";");
    match = regex.match(text);
    if(match.hasMatch()){
        m_linversion->LinLanguageVersion = match.captured(1);
    }
}

void File::parseBaudrate(QString text){
    QRegularExpression regex;
    QRegularExpressionMatch match;
    regex.setPatternOptions(QRegularExpression::CaseInsensitiveOption);
    regex.setPattern("^Lin_speed *= *(.*?) *kbps *;");
    match = regex.match(text);
    if(match.hasMatch()){
        m_baudrate = match.captured(1).toDouble();
    }
}

void File::parseNodes(QString text){
    QRegularExpression regex;
    QRegularExpressionMatch match;
    regex.setPatternOptions(QRegularExpression::CaseInsensitiveOption);
    regex.setPattern("^Nodes *{ *Master *: *(\\w+?) *, *(.+?) *ms *, *(.+?) *ms *.*; *Slaves *: *(.+?) *; *}");
    match = regex.match(text);
//    qDebug()<<text;
    if(match.hasMatch()){
        m_nodes = new Nodes;
        m_nodes->masterName = match.captured(1);
        m_nodes->masterTimeBase = match.captured(2);
        m_nodes->masterJitter = match.captured(3).toFloat();
        QStringList slaver_list = match.captured(4).split(",");

        for(auto elem:slaver_list)
            m_nodes->slavesName<<elem.simplified();
    }
}

void File::parseSiganalsLDF(QString text){
    QRegularExpression regex;
    QRegularExpressionMatch match;
    regex.setPatternOptions(QRegularExpression::CaseInsensitiveOption);
    regex.setPattern("^Signals *{ *(.*?) *}");
    match = regex.match(text);
    if(match.hasMatch()){
        QString subString = match.captured(1);
        while(subString.length() > 0)
        {
            regex.setPattern("((\\w*) *: *(\\d+) *, *(\\d+) *, *(.*?) *;)");
            match = regex.match(subString);
            if(match.hasMatch()){
                signalLDF *m_signal = new signalLDF;
                m_signal->signalName = match.captured(2);
                m_signal->bitLength = match.captured(3).toUInt();
                m_signal->signalInitValue = match.captured(4).toUInt();
                QStringList receiverNodeList = match.captured(5).split(",");
                m_signal->signalPublishedNodeName = receiverNodeList[0].simplified();
                for(int i = 1;i<receiverNodeList.size();i++)
                    m_signal->signalSubscribeNodeName<<receiverNodeList[i].simplified();
                m_signals->SignalsList.append(m_signal);
            }
            int rightSize = subString.length() - match.captured(1).length() - 1;
            if(rightSize >0) subString = subString.right(rightSize);
            else subString = "";
        }
    }
}
void File::parseMessages(QString text){
    QRegularExpression regex;
    QRegularExpressionMatch match;
    regex.setPatternOptions(QRegularExpression::CaseInsensitiveOption);
    regex.setPattern("^Frames *{ *(.*) *}");
//    qDebug()<<text;
    match = regex.match(text);
    if(match.hasMatch()){
        QString subString= match.captured(1);
        while(subString.length() > 0){
            qInfo()<<__LINE__<<"哈哈"<<subString;
            regex.setPattern("((\\w+?) *: *(\\w+) *, *(\\w+) *,? *(\\d*?) *{ *(.*?) *})");
            //capture 1: the total string
            //capture 2: frame name
            //capture 3: frame ID
            //capture 4: frame transmiter(NodeName)
            //capture 5: frame length(maybe is null)
            //capture 6: signals
            match = regex.match(subString);
            if(match.hasMatch()){
                message *m_message = new message;
                m_message->frmName = match.captured(2);
                m_message->frmId = match.captured(3);
                m_message->frmTransNodeName = match.captured(4);
                m_message->frmLength = match.captured(5);
                if (!match.captured(6).isEmpty()) {
                    QStringList signalsInfo = match.captured(6).split("; ");
                    signalsInfo[signalsInfo.size()-1].remove(";");
                    for(auto elem : signalsInfo){
                        QStringList sigInfo = elem.split(",");
                        m_message->signalsMap.insert(sigInfo[1].toUInt(),sigInfo[0]);
                    }
                    m_messages->MessagesList.append(m_message);
                }
            }
            int rightSize = subString.length() - match.captured(1).length() - 1;
            if(rightSize >0) subString = subString.right(rightSize);
            else subString = "";
        }
        // qDebug()<<m_messages->MessagesList[1]->frmName;
    }
}
void File::parseEventTriggeredFrames(QString text){
    QRegularExpression regex;
    QRegularExpressionMatch match;
    regex.setPatternOptions(QRegularExpression::CaseInsensitiveOption);
    regex.setPattern("^Event_triggered_frames *{ *(.*?) *}");
    match = regex.match(text);
    if(match.hasMatch()){
        QString subString = match.captured(1);
        while(subString.length() > 0){
            regex.setPattern("((\\w+?) *: *(\\w+?) *, *(\\w+?) *, *(.+?) *;)");
            match = regex.match(subString);
            if(match.hasMatch()){
                eventTriggeredFrame *m_eventFrame = new eventTriggeredFrame;
                m_eventFrame->frmName = match.captured(2);
                m_eventFrame->scheduleTableName = match.captured(3);
                m_eventFrame->frmId = match.captured(4);
                QStringList triggerFrmInfo = match.captured(5).remove(" ").split(",");
                for(auto elem:triggerFrmInfo)
                    m_eventFrame->triggerFrmName.append(elem);
                m_eventFrames->EventTriggeredFramesList.append(m_eventFrame);
            }
            int rightSize = subString.length() - match.captured(1).length() - 1;
            if(rightSize >0) subString = subString.right(rightSize);
            else subString = "";
        }
        //     qDebug()<<m_eventFrames->EventTriggeredFramesList[0]->triggerFrmName[1];
    }
}
void File::parseNodeAttributes(QString text){
    QRegularExpression regex;
    QRegularExpressionMatch match;
    regex.setPatternOptions(QRegularExpression::CaseInsensitiveOption);
    regex.setPattern("^Node_attributes *{ *(.*) *}");
    match = regex.match(text);
    if(match.hasMatch()){
        QString subString = match.captured(1);
        //qDebug()<<subString.length();
        //按";"隔开，相当于按行进行解析，通过固定名称进行正则匹配
        while(subString.length() > 0){
            regex.setPattern("((\\w+) *{ *(.+? *}*) *})");
            match = regex.match(subString);
            if(match.hasMatch()){
                nodeAttribute *m_nodeAttribute = new nodeAttribute;
                m_nodeAttribute->NodeName = match.captured(2);
                QString subText = match.captured(3);
                subText.remove(" ");
                QRegularExpression regexTemp;
                QRegularExpressionMatch matchTemp;
                regexTemp.setPatternOptions(QRegularExpression::CaseInsensitiveOption);

                regexTemp.setPattern("LIN_protocol *= *(.+?) *;");
                matchTemp = regexTemp.match(subText);
                if(matchTemp.hasMatch())
                    m_nodeAttribute->LINProtocol = matchTemp.captured(1);

                regexTemp.setPattern("configured_NAD *= *(.+?) *;");
                matchTemp = regexTemp.match(subText);
                if(matchTemp.hasMatch())
                    m_nodeAttribute->configNAD = matchTemp.captured(1);

                regexTemp.setPattern("initial_NAD *= *(.+?) *;");
                matchTemp = regexTemp.match(subText);
                if(matchTemp.hasMatch())
                    m_nodeAttribute->InitNAD = matchTemp.captured(1);

                regexTemp.setPattern("product_id *= *(.+?) *;");
                matchTemp = regexTemp.match(subText);
                if(matchTemp.hasMatch()){
                    QStringList productID = matchTemp.captured(1).split(",");
                    m_nodeAttribute->ManufacturerID = productID[0];
                    if(productID.size() >= 2)
                        m_nodeAttribute->FunctionID = productID[1];
                }

                regexTemp.setPattern("response_error *= *(.+?) *;");
                matchTemp = regexTemp.match(subText);
                if(matchTemp.hasMatch())
                    m_nodeAttribute->ResponseError = matchTemp.captured(1);

                regexTemp.setPattern("response_error *= *(.+?) *;");
                matchTemp = regexTemp.match(subText);
                if(matchTemp.hasMatch())
                    m_nodeAttribute->ResponseError = matchTemp.captured(1);

                regexTemp.setPattern("fault_state_signals *= *(.+?) *;");
                matchTemp = regexTemp.match(subText);
                if(matchTemp.hasMatch()){
                    QString temp = matchTemp.captured(1);
                    m_nodeAttribute->FaultStateSignals = temp.split(",");
                }

                regexTemp.setPattern("P2_min *= *(\\d+?) *ms *;");
                matchTemp = regexTemp.match(subText);
                if(matchTemp.hasMatch())
                    m_nodeAttribute->P2MIN = matchTemp.captured(1).toUInt();

                regexTemp.setPattern("ST_min *= *(\\d+?) *ms *;");
                matchTemp = regexTemp.match(subText);
                if(matchTemp.hasMatch())
                    m_nodeAttribute->STMIN = matchTemp.captured(1).toUInt();

                regexTemp.setPattern("N_As_timeout *= *(\\d+?) *ms");
                matchTemp = regexTemp.match(subText);
                if(matchTemp.hasMatch())
                    m_nodeAttribute->NASTimeout = matchTemp.captured(1).toUInt();

                regexTemp.setPattern("N_Cr_timeout *= *(\\d+?) *ms");
                matchTemp = regexTemp.match(subText);
                if(matchTemp.hasMatch())
                    m_nodeAttribute->NCRTimeout = matchTemp.captured(1).toUInt();

                regexTemp.setPattern("configurable_frames *{ *(.+?) *}");
                matchTemp = regexTemp.match(subText);
                if(matchTemp.hasMatch()){

                    QString temp = matchTemp.captured(1);
                    QStringList configFrm = temp.split(";",QString::SkipEmptyParts);
                    // qDebug()<<configFrm;
                    for(QString elem:configFrm){
                        QStringList tempList = elem.split("=");
                        //qDebug()<<tempList;
                        if(tempList.size() == 2)
                            m_nodeAttribute->configFrms.insert(tempList[0],tempList[1]);
                        else  m_nodeAttribute->configFrms.insert(tempList[0],"");
                    }
                }
                m_nodeAttributes->NodeAttributesList.append(m_nodeAttribute);
                int rightSize = subString.length() - match.captured(1).length() - 1;
                if(rightSize > 0) subString = subString.right(rightSize);
                else subString ="";
            }
        }
        // qDebug()<<m_nodeAttributes->NodeAttributesList[1]->configFrms.values();
        //                qDebug()<<m_nodeAttributes->NodeAttributesList[0]->LINProtocol;
        //                qDebug()<<m_nodeAttributes->NodeAttributesList[0]->configNAD;
    }
}
void File::parseScheduleTables(QString text){
    QRegularExpression regex;
    QRegularExpressionMatch match;
    regex.setPatternOptions(QRegularExpression::CaseInsensitiveOption);
    regex.setPattern("^Schedule_tables *{ *(.*) *}");
    match = regex.match(text);
    if(match.hasMatch()){
        QString subString = match.captured(1);
        while(subString.length() > 0){
            regex.setPattern("((\\w+) *{ *(.*? *;) *})");
            match = regex.match(subString);
            if(match.captured(2) == "Configuration_Schedule"){
                m_scheduleTables->configSched = new ConfigSched;
                QString subText = match.captured(3);
                while(subText.length() > 0)
                {
                    QRegularExpression regexTemp;
                    QRegularExpressionMatch matchTemp;
                    regexTemp.setPatternOptions(QRegularExpression::CaseInsensitiveOption);
                    regexTemp.setPattern("((\\w*?) *{ *(.*?) *} *delay *(\\d*?) *ms *;)");
                    matchTemp = regexTemp.match(subText);
                    if(matchTemp.hasMatch()){
                        if(matchTemp.captured(2) == "AssignNAD"){
                            AssignNAD *m_assignNAD = new AssignNAD;
                            m_assignNAD->NodeNames = matchTemp.captured(3).remove(" ").split(",");
                            m_assignNAD->TimeSlot = matchTemp.captured(4).toUInt();
                            m_scheduleTables->configSched->assignNADList.append(m_assignNAD);
                            qDebug()<<m_scheduleTables->configSched->assignNADList[0]->NodeNames;
                        }
                        else if(matchTemp.captured(2) == "AssignFrameIdRange"){
                            AssignIDRange *m_assignIDRange = new AssignIDRange;
                            QString temp = matchTemp.captured(3);
                            temp.remove(" ");
                            QStringList tempList = temp.split(",");
                            m_assignIDRange->NodeName = tempList[0];
                            for(int i=1;i<tempList.size();i++)
                                m_assignIDRange->FrmSerialNum.append(tempList[i].toUInt());
                            m_assignIDRange->TimeSlot = matchTemp.captured(4).toUInt();
                            m_scheduleTables->configSched->assignIDRangeList.append(m_assignIDRange);
                            //qDebug()<<m_configSched->assignIDRangeList[0]->TimeSlot;
                        }
                        else if(matchTemp.captured(2) == "ConditionalChangeNAD"){
                            ConditionalChangeNAD *m_conditionalChangeNAD = new ConditionalChangeNAD;
                            QString temp = matchTemp.captured(3);
                            temp.remove(" ");
                            QStringList tempList = temp.split(",");
                            m_conditionalChangeNAD->FrmID = tempList;
                            m_conditionalChangeNAD->TimeSlot = matchTemp.captured(4).toUInt();
                            m_scheduleTables->configSched->conditionalChangeNADList.append(m_conditionalChangeNAD);
                            // qDebug()<<m_configSched->conditionalChangeNADList[0]->TimeSlot;
                        }
                        else if(matchTemp.captured(2) == "DataDump"){
                            DataDump *m_dataDump = new DataDump;
                            QString temp = matchTemp.captured(3);
                            temp.remove(" ");
                            //qDebug()<<temp;
                            QStringList tempList = temp.split(",");
                            m_dataDump->NodeName = tempList[0];
                            for(int i=1;i<tempList.size();i++){
                                m_dataDump->FrmSerialNum.append(tempList[i].toUInt());
                            }
                            m_dataDump->TimeSlot = matchTemp.captured(4).toUInt();
                            m_scheduleTables->configSched->dataDumpList.append(m_dataDump);
                            // qDebug()<<m_configSched->dataDumpList[0]->NodeName;
                        }
                        else if(matchTemp.captured(2) == "SaveConfiguration"){
                            SaveConfig *m_saveConfig = new SaveConfig;
                            m_saveConfig->NodeName = matchTemp.captured(3);
                            m_saveConfig->TimeSlot = matchTemp.captured(4).toUInt();
                            m_scheduleTables->configSched->saveConfigList.append(m_saveConfig);
                            //qDebug()<<m_configSched->saveConfigList[0]->NodeName;
                        }
                        else if(matchTemp.captured(2) == "AssignFrameId"){
                            AssignID *m_assignID = new AssignID;
                            QStringList tempList = matchTemp.captured(3).remove(" ").split(",");
                            m_assignID->NodeName = tempList[0];
                            m_assignID->FrmName = tempList[1];
                            m_assignID->TimeSlot = matchTemp.captured(4).toUInt();
                            m_scheduleTables->configSched->assignIDList.append(m_assignID);
                            //qDebug()<<m_configSched->assignIDList[0]->FrmName;
                        }
                        else if(matchTemp.captured(2) == "FreeFormat"){
                            FreeFormat *m_freeFormat = new FreeFormat;
                            QStringList tempList = matchTemp.captured(3).remove(" ").split(",");
                            for(QString elem:tempList){
                                m_freeFormat->num.append(elem.toUInt());
                            }
                            m_freeFormat->TimeSlot = matchTemp.captured(4).toUInt();
                            m_scheduleTables->configSched->freeFormat = m_freeFormat;
                            // qDebug()<<m_configSched->freeFormat->num;
                        }
                    }
                    int rightLength = subText.length() - matchTemp.captured(1).length() - 1;
                    if(rightLength > 0) subText = subText.right(rightLength);
                    else subText = "";
                }
            }
            else{
                OtherSched *m_otherSched = new OtherSched;
                m_otherSched->TableName = match.captured(2);
                QString temp = match.captured(3);
                temp.remove(" ");
                temp.remove("ms",Qt::CaseInsensitive);
                QStringList tempList = temp.split(";",QString::SkipEmptyParts);
                for(auto elem:tempList){
                    QStringList subList = elem.split("delay");
                    m_otherSched->ScheduleSequence.append(subList[0]);
                    m_otherSched->RelativeTimeSlot.append(subList[1]);
                }
                m_scheduleTables->otherScheds.append(m_otherSched);

                //                qDebug()<<m_otherSched->ScheduleSequence;
                //                qDebug()<<m_otherSched->RelativeTimeSlot;
            }

            int rightSize = subString.length() - match.captured(1).length() -1;
            if(rightSize > 0) subString = subString.right(rightSize);
            else subString = "";
        }
    }
}
void File::parseSignalGroups(QString text){
    QRegularExpression regex;
    QRegularExpressionMatch match;
    regex.setPatternOptions(QRegularExpression::CaseInsensitiveOption);
    regex.setPattern("^Signal_groups * { *(.*) *}");
    match = regex.match(text);
    if(match.hasMatch()){
        QString subString = match.captured(1);
        while(subString.length() > 0){
            regex.setPattern("((\\w+) *: *(\\d+)* *{ *(.*?) *})");
            match = regex.match(subString);
            signalGroup *m_signalGroup = new signalGroup;
            m_signalGroup->signalGroupName = match.captured(2);
            m_signalGroup->signalGroupLength = match.captured(3);
            QString text = match.captured(4);
            text.remove(" ");
            QStringList tempList = text.split(";",QString::SkipEmptyParts);
            for(QString elem:tempList){
                QStringList subtemp = elem.split(",",QString::SkipEmptyParts);
                m_signalGroup->signalsPair.insert(subtemp[0],subtemp[1].toUInt());
            }
            m_signalsGroups->signalGroupsList.append(m_signalGroup);
            int rightSize = subString.length() - match.captured(1).length() - 1;
            if(rightSize > 0) subString = subString.right(rightSize);
            else subString = "";
        }
    }
    // qDebug()<<m_signalsGroups->signalGroupsList[1]->signalsPair.keys();
}

void File::parseSignalEncodingTypes(QString text){
    QRegularExpression regex;
    QRegularExpressionMatch match;
    regex.setPatternOptions(QRegularExpression::CaseInsensitiveOption);
    regex.setPattern("^Signal_encoding_types *{ *(.*) *}");
    match = regex.match(text);
    if(match.hasMatch()){
        QString subString = match.captured(1);

        while(subString.length() > 0){
            regex.setPattern("((\\w+) *{ *(.*?) *})");
            match = regex.match(subString);
            if(match.hasMatch()){
                signalEncodingType *m_signalEncodingType  =new signalEncodingType;
                m_signalEncodingType->encodingName = match.captured(2);
                QString subText = match.captured(3);
                //subText.remove(" ");
                //qDebug()<<subText;
                QStringList tempList = subText.split(";",QString::SkipEmptyParts);
                for(QString elem:tempList){
                    QStringList subTemp = elem.split(",",QString::SkipEmptyParts);
                    //qDebug()<<subTemp;
                    if(subTemp[0].simplified().compare("logical_value",Qt::CaseInsensitive) == 0){
                        m_signalEncodingType->logicalValue.insert(subTemp[1].simplified().toUInt(),subTemp[2].simplified());
                        // qDebug()<<subTemp[1].toUInt()<<subTemp[2].simplified()<<"你好";
                    }
                    else if(subTemp[0].simplified().compare("physical_value",Qt::CaseInsensitive) == 0){
                        if(subTemp.size() == 6){
                            physicalValue *m_physicalValue = new physicalValue;
                            m_physicalValue->minValue = subTemp[1].simplified().toUInt();
                            m_physicalValue->maxValue = subTemp[2].simplified().toUInt();
                            m_physicalValue->zoomMultiples = subTemp[3].simplified().toDouble();
                            m_physicalValue->jitter = subTemp[4].simplified().toDouble();
                            m_physicalValue->description = subTemp[5].simplified();
                            m_signalEncodingType->physicalValueList.append(m_physicalValue);
                        }
                    }
                }
                m_signalEncodingTypes->signalEncodingTypeList.append(m_signalEncodingType);
            }
            int rightSize = subString.length() - match.captured(1).length() - 1;
            if(rightSize > 0) subString = subString.right(rightSize);
            else subString = "";
        }
        //  qDebug()<<m_signalEncodingTypes->signalEncodingTypeList[3]->physicalValueList[1]->description;
    }
}
void File::parseSignalRepresentation(QString text){
    QRegularExpression regex;
    QRegularExpressionMatch match;
    regex.setPatternOptions(QRegularExpression::CaseInsensitiveOption);
    regex.setPattern("^Signal_representation *{ *(.*) *}");
    match = regex.match(text);
    if(match.hasMatch()){
        QString subString = match.captured(1);
        subString.remove(" ");
        QStringList tempList = subString.split(";",QString::SkipEmptyParts);
        for(QString elem:tempList){
            QStringList subelem = elem.split(":",QString::SkipEmptyParts);
            QStringList signalnames = subelem[1].split(",",QString::SkipEmptyParts);
            m_signalRepresrntation->signalRepMap.insert(subelem[0],signalnames);
        }
    }
    // qDebug()<<m_signalRepresrntation->signalRepMap;
}

bool File::load(QString filename){
    QFile file(filename);
    if(!file.open(QIODevice::ReadOnly|QIODevice::Text)){
        qDebug()<<"file can not be opened";
        return false;
    }
    this->clearData();
    while(!file.atEnd()){
        QString text;
        text = file.readLine();
        while(text == "\n") //if a line is only "\n",throw it and read the next line until a line is not "\n".
            text = file.readLine();
        text = text.simplified();
        if(text.contains("//")){
            text = text.split("//").at(0);
            if(!text.isEmpty())
                text += "\r\n";
        }
        //qDebug()<<text;
        //       while((!IsBacketsMatch(text)||!text.contains('{'))&&!file.atEnd())
        if(text.startsWith("LIN_description",Qt::CaseInsensitive)){
            qDebug()<<"进来了";
            continue;
        }
        else if(text.startsWith("LIN_protocol_version",Qt::CaseInsensitive)){
            parseLinProtocolVersion(text);
            qDebug()<<"协议版本解析完毕";
            //调用协议版本解析函数
        }
        else if(text.startsWith("LIN_language_version",Qt::CaseInsensitive)){
            parseLinLanguageVersion(text);
            qDebug()<<"语言版本解析完毕";
            //调用语言版本解析函数

        }
        else if(text.startsWith("LIN_speed",Qt::CaseInsensitive)){
            parseBaudrate(text);
            qDebug()<<"波特率解析完毕";
            //调用波特率解析函数
        }
        else if(text.startsWith("Signal_groups",Qt::CaseInsensitive)||
                text.startsWith("Signal_encoding_types",Qt::CaseInsensitive)||
                text.startsWith("Nodes",Qt::CaseInsensitive)||
                text.startsWith("Signals",Qt::CaseInsensitive)||
                text.startsWith("Frames",Qt::CaseInsensitive)||
                text.startsWith("Schedule_tables",Qt::CaseInsensitive)||
                text.startsWith("Signal_representation",Qt::CaseInsensitive)||
                text.startsWith("Event_triggered_frames",Qt::CaseInsensitive)||
                text.startsWith("Node_attributes",Qt::CaseInsensitive)){
            while(!IsBacketsMatch(text)||!text.contains('{')){
                QString temp = file.readLine();
                if(temp.contains("//")){
                    temp = temp.split("//").at(0);
                    if(!temp.isEmpty())
                        text += "\r\n";
                }
                text.append(temp);
            }
            text = text.simplified();
            text.remove("\"");
//            if(text.startsWith("Frames"))
//                qDebug()<<__LINE__<<text;
            if(text.startsWith("Signal_groups",Qt::CaseInsensitive)){
                //                    qDebug()<<text;
                parseSignalGroups(text);
                qDebug()<<"signal groups 解析完毕";
            }
            else if(text.startsWith("Signal_encoding_types")){
                // qDebug()<<text;
                parseSignalEncodingTypes(text);
                qDebug()<<"Signal encoding types 解析完毕";
            }

            else if(text.startsWith("Nodes",Qt::CaseInsensitive)){
                parseNodes(text);
                qDebug()<<"结点解析完毕";
            }
            else if(text.startsWith("Signals",Qt::CaseInsensitive)){
                parseSiganalsLDF(text);
                qDebug()<<"信号解析完毕";
            }
            else if(text.startsWith("Frames",Qt::CaseInsensitive)){
                //qDebug()<<text;
                parseMessages(text);
                qDebug()<<"frames解析完毕";

            }
            else if(text.startsWith("Node_attributes",Qt::CaseInsensitive)){
                // qDebug()<<text;
                // parseNodeAttributes(text);
                qDebug()<<"Node_Attributes解析完毕";
            }
            else if(text.startsWith("Event_triggered_frames",Qt::CaseInsensitive)){
                parseEventTriggeredFrames(text);
                //调用事件触发帧解析函数
                qDebug()<<"事件触发帧解析完毕";
            }
            else if(text.startsWith("Schedule_tables",Qt::CaseInsensitive)){
                //qDebug()<<text;
                parseScheduleTables(text);
                qDebug()<<"调度表解析完毕";
                //调用调度表解析函数
            }
            else if(text.startsWith("Signal_representation")){
                //qDebug()<<text;
                parseSignalRepresentation(text);
                qDebug()<<"信号描述解析完毕";
                //调用信号描述解析函数
            }
        }
    }
    return true;

}
bool File::IsBacketsMatch(QString str){
    QStack<QChar>stack;
    for(int i = 0; i < str.length(); i++){
        if(str[i] == '{'){
            stack.push(str[i]);
        }
        else if(str[i] == '}'){
            if(stack.empty()||stack.pop()!='{')
                return false;
        }
    }
    if(!stack.empty())
        return false;
    return true;
}

//清除所有数据结构内的数据
void File::clearData(){
    m_signals->SignalsList.clear();
    m_messages->MessagesList.clear();
    m_eventFrames->EventTriggeredFramesList.clear();
    m_nodeAttributes->NodeAttributesList.clear();
    if(m_scheduleTables->configSched != nullptr){
    m_scheduleTables->configSched->clear();
    m_scheduleTables->configSched = nullptr;
    }
    m_scheduleTables->otherScheds.clear();
    m_signalsGroups->signalGroupsList.clear();
    m_signalEncodingTypes->signalEncodingTypeList.clear();
    m_signalRepresrntation->signalRepMap.clear();
}
void File::print(){
    qDebug()<<"LinVersion"<<m_linversion->LinProtocolVersion<<m_linversion->LinLanguageVersion;
    qDebug()<<"baudrate:"<<m_baudrate<<"kbps";
    qDebug()<<"nodes:"<<m_nodes->masterName<<m_nodes->masterTimeBase<<m_nodes->masterJitter<<m_nodes->slavesName;
    qDebug()<<"signals:";
    for(auto elem:m_signals->SignalsList)
        qDebug()<<elem->signalName<<elem->bitLength<<elem->signalInitValue;
    qDebug()<<"Frames:";
    for(auto elem:m_messages->MessagesList)
        qDebug()<<elem->frmName<<elem->frmId<<elem->frmTransNodeName<<elem->frmLength<<elem->signalsMap;
    qDebug()<<"event triggered framse:";
    for(auto elem:m_eventFrames->EventTriggeredFramesList)
        qDebug()<<elem->frmName<<elem->scheduleTableName<<elem->frmId<<elem->triggerFrmName;
    //    qDebug()<<"node attributes:";
    //    for(auto elem:m_nodeAttributes->NodeAttributesList)
    //        qDebug()<<elem->NodeName<<elem->configNAD<<elem->InitNAD<<elem->ManufacturerID<<elem->FunctionID<<elem->FunctionID
    //               <<elem->ResponseError<<elem->FaultStateSignals<<elem->FaultStateSignals<<elem->P2MIN<<elem->STMIN<<elem->NASTimeout
    //               <<elem->NCRTimeout<<elem->configFrms;
    qDebug()<<"schedule tables:"<<"configuration table:";
    for(auto elem:m_scheduleTables->configSched->assignNADList)
        qDebug()<<elem->NodeNames<<elem->TimeSlot<<"ms";
    qDebug()<<"signal Groups:";
    for(auto elem:m_signalsGroups->signalGroupsList)
        qDebug()<<elem->signalGroupName<<elem->signalGroupLength<<elem->signalsPair;
    qDebug()<<"signal encoding type:";
    for(auto elem:m_signalEncodingTypes->signalEncodingTypeList)
        qDebug()<<elem->encodingName<<elem->logicalValue;
    qDebug()<<m_signalRepresrntation->signalRepMap;
}
}
}
