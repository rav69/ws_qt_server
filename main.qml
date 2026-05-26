import QtQuick
import QtQuick.Layouts
import QtQuick.Controls
import QtQuick.Controls.Material

Window {
    id: window
    property int cntBtn: 3
    property var nameButton: ["Loop", "Once", "Stop"]
    property var command: ["ALARM", "NOTIFICATION", "STOP"]
    // property var nameButton: ["Web", "Loop", "Once", "Stop"]
//     property var command: ['<html><head>
//     <meta charset="UTF-8">
//     <title>Тест</title>
//     <style>
//         body {
//             margin: 0;
//             height: 100vh;
//             background: linear-gradient(45deg, #ff6b6b, #4ecdc4);
//             display: flex;
//             justify-content: center;
//             align-items: center;
//             font-family: Arial, sans-serif;
//         }
//         div {
//             background: white;
//             padding: 40px 80px;
//             border-radius: 15px;
//             box-shadow: 0 10px 30px rgba(0,0,0,0.2);
//             text-align: center;
//         }
//         h1 { color: #ff6b6b; margin: 0 0 10px 0; }
//         p { color: #333; margin: 0; font-size: 18px; }
//     </style>
// </head>
// <body>
//     <div>
//         <h1>Привет!</h1>
//         <p>Это тестовая страница!</p>
//     </div>
// </body>
// </html>', "ALARM", "NOTIFICATION", "STOP"]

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
                Layout.preferredHeight: ((window.height - 20) / cntBtn) * .7
                text: nameButton[index]
                font.pixelSize: window.width * .1

                onClicked: {
                    webSocketServer.sendMessage(command[index]);
                }
            }
        }
    }
}
