import QtQuick
import QtQuick.Layouts

Rectangle {
    id: root

    property string stationName: ""
    property string location: ""
    property real temperatureC: 0
    property int co2Ppm: 0
    property int humidityPct: 0
    property bool online: true
    property string lastSeenText: ""

    readonly property bool co2Warn: co2Ppm >= Theme.co2WarnThreshold

    signal clicked()

    implicitWidth: 300
    implicitHeight: content.implicitHeight + 28
    color: Theme.panel
    radius: 8
    border.width: 1
    border.color: root.co2Warn ? Theme.co2WarnBorder : Theme.stroke

    MouseArea {
        anchors.fill: parent
        onClicked: root.clicked()
    }

    ColumnLayout {
        id: content
        anchors.fill: parent
        anchors.margins: 14
        spacing: 10

        Text {
            objectName: "tileStationName"
            text: root.stationName
            color: Theme.textHi
            font.family: Theme.fontSans
            font.pixelSize: 13
            font.weight: Font.DemiBold
        }

        Text {
            objectName: "tileLocation"
            text: root.location
            color: Theme.textLow
            font.family: Theme.fontMono
            font.pixelSize: 10
        }

        RowLayout {
            objectName: "tileMetricsRow"
            Layout.fillWidth: true
            spacing: 14
            opacity: root.online ? 1.0 : 0.4

            ColumnLayout {
                spacing: 2
                RowLayout {
                    spacing: 2
                    Text {
                        objectName: "tileTempValue"
                        text: root.temperatureC.toFixed(1)
                        color: Theme.textHi
                        font.family: Theme.fontMono
                        font.pixelSize: 19
                        font.weight: Font.DemiBold
                    }
                    Text {
                        objectName: "tileTempUnit"
                        text: "°C"
                        color: Theme.textLow
                        font.pixelSize: 11
                    }
                }
                Text {
                    text: "Temp"
                    color: Theme.textLow
                    font.pixelSize: 9
                }
            }

            ColumnLayout {
                spacing: 2
                RowLayout {
                    spacing: 2
                    Text {
                        objectName: "tileCo2Value"
                        text: String(root.co2Ppm)
                        color: root.co2Warn ? Theme.warn : Theme.textHi
                        font.family: Theme.fontMono
                        font.pixelSize: 19
                        font.weight: Font.DemiBold
                    }
                    Text {
                        objectName: "tileCo2Unit"
                        text: "ppm"
                        color: Theme.textLow
                        font.pixelSize: 11
                    }
                }
                Text {
                    text: "CO₂"
                    color: Theme.textLow
                    font.pixelSize: 9
                }
            }

            ColumnLayout {
                spacing: 2
                RowLayout {
                    spacing: 2
                    Text {
                        objectName: "tileHumidityValue"
                        text: String(root.humidityPct)
                        color: Theme.textHi
                        font.family: Theme.fontMono
                        font.pixelSize: 19
                        font.weight: Font.DemiBold
                    }
                    Text {
                        objectName: "tileHumidityUnit"
                        text: "%"
                        color: Theme.textLow
                        font.pixelSize: 11
                    }
                }
                Text {
                    text: "RH"
                    color: Theme.textLow
                    font.pixelSize: 9
                }
            }
        }

        Item {
            Layout.fillHeight: true
        }

        RowLayout {
            Layout.fillWidth: true
            spacing: 6

            Rectangle {
                objectName: "tileStatusDot"
                Layout.alignment: Qt.AlignVCenter
                width: 7
                height: 7
                radius: 3.5
                color: root.online ? Theme.good : Theme.bad
            }

            Text {
                objectName: "tileStatusText"
                text: root.online ? "Online" : "Offline"
                color: root.online ? Theme.good : Theme.bad
                font.family: Theme.fontSans
                font.pixelSize: 11
                font.weight: Font.DemiBold
            }

            Text {
                text: "·"
                color: Theme.textLow
                font.pixelSize: 10
            }

            Text {
                objectName: "tileStatusMeta"
                text: root.lastSeenText
                color: Theme.textLow
                font.family: Theme.fontMono
                font.pixelSize: 10
            }

            Item {
                Layout.fillWidth: true
            }
        }
    }
}
