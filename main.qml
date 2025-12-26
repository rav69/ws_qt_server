import QtQuick
import QtQuick.Layouts
import QtQuick.Controls
import QtQuick.Controls.Material

Window {
    id: window
    property var nameButton: ["Loop", "Once", "Stop"]
    property var command: ["ALARM", "NOTIFICATION", "STOP"]

    width: 320
    height: 480
    color: "lightblue"
    visible: true
    title: qsTr("Hello World")


    ColumnLayout{
        anchors.fill: parent
        anchors.margins: 10
        spacing: 0

        Repeater {
            model: window.nameButton.length
            Button {
                Layout.alignment: Qt.AlignCenter
                Layout.preferredWidth: window.width * .7
                Layout.preferredHeight: ((window.height - 20) / 3) * .7
                text: nameButton[index]
                font.pixelSize: window.width * .1

                onClicked: {
                    webSocketServer.sendMessage(command[index]);
                    console.log(command[index])
                }
            }
        }
    }
}
