import QtQuick 2.14
import QtQuick.Window 2.14
import QtQuick.Controls 2.1 as Control2
import QtQuick.Controls 1.4
import Wizbus.components 1.0
import QtQuick.Controls.Styles 1.2

Window {
    width: 1200
    height: 800
    visible: true
    title: qsTr("Hello World")

    property var tablerole:["request","response"]

    Wizbus{
        id: wizbus
    }

    Connections{
        target: wizbus
        onRecievedRequest:
        {
          lastRequest.text=request;
         for(var i=0;i<tablemodel.count;i++)
         {
             console.log(tablemodel.get(i)[tablerole[0]],request)
             if(tablemodel.get(i)[tablerole[0]]===request)
             {
              wizbus.sendResponse(tablemodel.get(i)[tablerole[1]],brsenable.checked);
              console.log("herreeee");
             }
         }
        }
        onLastSendResponse:
        {
         lastResponse.text=resp;
        }
    }

    Rectangle
    {
        id:mainrect
        anchors.fill: parent

        Button{
            id:getportlist
            width: 100
            height: 40
            anchors.top: parent.top
            anchors.left: parent.left
            anchors.topMargin: 5
            anchors.leftMargin: 5
            text:"获取端口"
            onClicked: {
                wizbus.getAllPort();
            }
        }
        ComboBox{
            id:portList
            width:100
            height: 40
            anchors.top: getportlist.top
            anchors.left: getportlist.right
            anchors.leftMargin: 10
            model: wizbus.ports
            onCurrentTextChanged: {

            }

        }
        Button{
            id:openport
            width: 100
            height: 40
            anchors.top: parent.top
            anchors.left: portList.right
            anchors.topMargin: 5
            anchors.leftMargin: 10
            text:wizbus.openState?"关闭端口":"打开端口"

            onClicked: {
                if(wizbus.openState)
                    wizbus.closePort()
                else
                    wizbus.openPort(portList.currentText)
            }
        }
        Label{
            text:"requestId:"
            id:ddd1
            width:60
            height:40
            anchors.top: parent.top
            anchors.left: openport.right
            anchors.topMargin: 5
            anchors.leftMargin: 10
            verticalAlignment: Qt.AlignVCenter
            font.pixelSize: 12
        }
        TextInput{
            id:requestId
            width:120
            height: 40
            anchors.top: parent.top
            anchors.left: ddd1.right
            anchors.topMargin: 5
            anchors.leftMargin: 10
            verticalAlignment: Qt.AlignVCenter
            font.pixelSize: 12
        }
        Label{
            text:"responseId"
            id:ddd2
            width:60
            height:40
            anchors.top: parent.top
            anchors.left: requestId.right
            anchors.topMargin: 5
            anchors.leftMargin: 10
            verticalAlignment: Qt.AlignVCenter
            font.pixelSize: 12
        }

        TextInput{
            id:responseId
            width:120
            height: 40
            anchors.top: parent.top
            anchors.left: ddd2.right
            anchors.topMargin: 5
            anchors.leftMargin: 10
            verticalAlignment: Qt.AlignVCenter
            font.pixelSize: 12
        }
        Button{
            id:setid
            width: 100
            height: 40
            anchors.top: parent.top
            anchors.left: responseId.right
            anchors.topMargin: 5
            anchors.leftMargin: 10
            text:"Id设定"

            onClicked: {
                wizbus.sendSetId(requestId.text,responseId.text)
            }
        }
        CheckBox{
            id:fdenable
            width: 100
            height: 40
            anchors.top: parent.top
            anchors.left: setid.right
            anchors.topMargin: 5
            anchors.leftMargin: 10
            text:"CanfdEnable"
            onCheckedStateChanged: {
                 wizbus.setCanfdEnable(portList.currentText,checkedState,
                                       dlc.currentText)
            }
        }
        ComboBox{
            id:dlc
            width: 100
            height: 40
            anchors.top: fdenable.bottom
            anchors.topMargin: 10
            anchors.left: fdenable.left

            model: [8,12,16,24,32,48,64]
        }

        CheckBox{
            id:brsenable
            width: 100
            height: 40
            anchors.top: parent.top
            anchors.left: fdenable.right
            anchors.topMargin: 5
            anchors.leftMargin: 10
            text:"BrsEnable"
        }

        Button{
            id:startSimulation
            width: 100
            height: 40
            anchors.top: parent.top
            anchors.right: parent.right
            anchors.topMargin: 5
            anchors.rightMargin: 10
            text:wizbus.simulationRunning?"停止仿真":"开始仿真"
            onClicked: {
                if(!wizbus.openState)
                    return;
                if(!wizbus.simulationRunning)
                    wizbus.startSimulation();
                else
                    wizbus.stopSimulation();
            }
        }

        Button{
            id:addLine
            width: 100
            height: 40
            anchors.top: getportlist.bottom
            anchors.left: getportlist.left
            anchors.topMargin: 5
            text:"添加行"
            onClicked: {
                var obj={};
                obj["request"]=""
                obj["response"]="";
                tablemodel.append(obj);
            }
        }
        Button{
            id:deleteLine
            width: 100
            height: 40
            anchors.top: addLine.top
            anchors.left: addLine.right
            anchors.leftMargin: 10
            text:"删除行"
            onClicked: {
                var row=messagetable.currentRow;
                if(row<0)
                    return;
                tablemodel.remove(row)
            }
        }
        Button{
            id:setPadding
            width: 100
            height: 40
            anchors.top: deleteLine.top
            anchors.left: deleteLine.right
            anchors.leftMargin: 10
            text:"设定Padding"
            onClicked: {

            }
        }

        TableView
        {
            id:messagetable
            anchors.top: deleteLine.bottom
            anchors.right: parent.right
            anchors.left: parent.left
            anchors.bottom: lastRequest.top
            anchors.topMargin: 10
            anchors.leftMargin: 5
            anchors.bottomMargin: 5
            anchors.rightMargin: 5

            model: ListModel{
                id: tablemodel
            }

            itemDelegate: Item {
                TextInput {
                    anchors.verticalCenter: parent.verticalCenter
                    anchors.fill: parent
                    color: styleData.textColor
                    text: styleData.value
                    font.pixelSize: 15
                    verticalAlignment: TextInput.AlignVCenter

                    property var currow : styleData.row
                    property var curcolunm : styleData.column


                    onEditingFinished:{
                        console.log("row",currow,"column",curcolunm)
                       tablemodel.setProperty(currow
                                          ,tablerole[curcolunm],text
                                          )
                    }
                }
            }


            TableViewColumn{
               role:tablerole[0]
               title:"Request Data"
               width:300

            }
            TableViewColumn{
                role:tablerole[1]
                title:"Response Data"
                width:880
            }
            MouseArea {
                    anchors.fill: parent
                    acceptedButtons: Qt.RightButton
                    onClicked: {
                        var index = parent.rowAt(mouse.x, mouse.y)
                        if (index>=0) {
                            console.log("show context menu for row: " + index)
                            contex.popup()
                        }
                    }
                }

            Menu
            {
                id:contex
                MenuItem{
                    text:"add"
                    onTriggered: {
                        var obj={};
                        obj["request"]=""
                        obj["response"]="";
                        tablemodel.append(obj);
                    }
                }
                MenuItem{
                    text:"remove"
                    onTriggered: {
                        var row=messagetable.currentRow;
                        if(row<0)
                            return;
                        tablemodel.remove(row)
                    }
                }

            }
        }

        Label{
            id:lb1
            text: "已发送字节数:"
            anchors.bottom: parent.bottom
            anchors.left: parent.left
            anchors.bottomMargin: 5
            anchors.leftMargin: 5
            horizontalAlignment: Qt.AlignRight
            verticalAlignment: Qt.AlignVCenter
            height: 40
            width: 100

        }
        Label{
            id:lb2
            text:wizbus.allSendBytes
            anchors.bottom:lb1.bottom
            anchors.left: lb1.right
            verticalAlignment: Qt.AlignVCenter
            height: 40
            width: 100

        }
        Button{
            id:clear
            anchors.left: lb2.right
            anchors.bottom: lb2.bottom
            height: 40
            width: 100
            text:"清除计数"
            onClicked: {
                wizbus.allSendBytes=0;
            }
        }

        Label{
            id:lb3
            text: "上一个请求:"
            anchors.bottom: lastResponse.top
            anchors.left: clear.right
            anchors.bottomMargin: 5
            anchors.leftMargin: 5
            horizontalAlignment: Qt.AlignRight
            verticalAlignment: Qt.AlignVCenter
            height: 40
            width: 80
        }
        Label{
            id:lastRequest
            anchors.bottom: lastResponse.top
            anchors.left: lb3.right
            anchors.bottomMargin: 5
            anchors.right: parent.right
            anchors.rightMargin: 5
            verticalAlignment: Qt.AlignVCenter
            height: 25


        }
        Label{
            id:lb4
            text: "回复:"
            anchors.bottom: parent.bottom
            anchors.left: clear.right
            anchors.bottomMargin: 5
            anchors.leftMargin: 10
            horizontalAlignment: Qt.AlignRight
            verticalAlignment: Qt.AlignVCenter
            height: 25
            width: 80
        }
        Label{
            id:lastResponse
            anchors.bottom: parent.bottom
            anchors.left: lb4.right
            anchors.right: parent.right
            anchors.rightMargin: 5
            anchors.bottomMargin: 5
            verticalAlignment: Qt.AlignVCenter
            height: 25
        }

        Component.onCompleted: {
            var obj={};

            obj["request"]="0000"
            obj["response"]="010203040506";
            tablemodel.append(obj);

        }

    }

}
