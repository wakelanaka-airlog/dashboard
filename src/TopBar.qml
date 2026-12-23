import QtQuick
import QtQuick.Layouts

Rectangle {
    id: root

    property bool mqttOnline: true
    // Last GET /rooms/latest succeeded (RestApiStatus).
    property bool restApiOnline: true
    // Hub's latest outdoor reading (OutdoorWeatherController); hidden while
    // there's none or it's too old.
    property bool outdoorAvailable: false
    property real outdoorTemperatureC: 0
    property real outdoorHumidityPct: 0
    property string outdoorWeatherIcon: ""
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

            RowLayout {
                objectName: "topBarOutdoor"
                visible: root.outdoorAvailable
                Layout.alignment: Qt.AlignVCenter
                spacing: 8

                Text {
                    objectName: "topBarOutdoorIcon"
                    visible: text !== ""
                    text: root.outdoorWeatherIcon
                    color: Theme.textHi
                    font.family: Theme.fontMono
                    font.pixelSize: Theme.topBarOutdoorIconSize
                }

                Text {
                    objectName: "topBarOutdoorValues"
                    text: root.outdoorTemperatureC.toFixed(1) + " °C · " + root.outdoorHumidityPct.toFixed(0) + " %"
                    color: Theme.textHi
                    font.family: Theme.fontMono
                    font.pixelSize: Theme.topBarClockSize
                }
            }

            StatusPill {
                objectName: "topBarApiPill"
                Layout.alignment: Qt.AlignVCenter
                label: root.restApiOnline ? "API LINKED" : "API OFFLINE"
                good: root.restApiOnline
            }

            StatusPill {
                objectName: "topBarMqttPill"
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
