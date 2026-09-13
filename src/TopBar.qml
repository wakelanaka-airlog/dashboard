import QtQuick
import QtQuick.Layouts

Rectangle {
    id: root

    property bool mqttOnline: true
    property date currentTime: new Date()

    implicitHeight: 60
    color: Theme.panel

    Rectangle {
        anchors.left: parent.left
        anchors.right: parent.right
        anchors.bottom: parent.bottom
        height: 1
        color: Theme.stroke
    }

    Timer {
        interval: 1000
        running: true
        repeat: true
        onTriggered: root.currentTime = new Date()
    }

    RowLayout {
        anchors.fill: parent
        anchors.leftMargin: 24
        anchors.rightMargin: 24
        spacing: 10

        RowLayout {
            spacing: 10

            RowLayout {
                spacing: 4
                Text {
                    objectName: "topBarBrandPrimary"
                    text: "Airlog"
                    color: Theme.textHi
                    font.family: Theme.fontSans
                    font.pixelSize: Theme.topBarBrandSize
                    font.weight: Font.Bold
                }
                Text {
                    objectName: "topBarBrandSecondary"
                    text: "Monitor"
                    color: Theme.textMid
                    font.family: Theme.fontSans
                    font.pixelSize: Theme.topBarBrandSize
                    font.weight: Font.Medium
                }
            }
        }

        Item {
            Layout.fillWidth: true
        }

        RowLayout {
            spacing: 18

            StatusPill {
                Layout.alignment: Qt.AlignVCenter
                label: root.mqttOnline ? "MQTT LINKED" : "MQTT OFFLINE"
                good: root.mqttOnline
            }

            Text {
                objectName: "topBarDate"
                Layout.alignment: Qt.AlignVCenter
                text: Qt.formatDate(root.currentTime, "ddd dd MMM").toUpperCase()
                color: Theme.textMid
                font.family: Theme.fontMono
                font.pixelSize: Theme.topBarClockSize
            }

            Text {
                objectName: "topBarTime"
                Layout.alignment: Qt.AlignVCenter
                text: Qt.formatTime(root.currentTime, "hh:mm")
                color: Theme.textHi
                font.family: Theme.fontMono
                font.pixelSize: Theme.topBarClockSize
                font.weight: Font.DemiBold
            }
        }
    }
}
