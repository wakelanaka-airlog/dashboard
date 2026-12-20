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
    signal longPressed()

    implicitWidth: content.implicitWidth + 48
    implicitHeight: content.implicitHeight + 48
    color: Theme.panel
    radius: 8
    border.width: 1
    border.color: root.co2Warn ? Theme.co2WarnBorder : Theme.stroke

    MouseArea {
        anchors.fill: parent
        onClicked: root.clicked()
        // A handled long press suppresses the following clicked().
        onPressAndHold: root.longPressed()
    }

    ColumnLayout {
        id: content
        anchors.fill: parent
        anchors.margins: 24
        spacing: 17

        Text {
            objectName: "tileStationName"
            text: root.stationName
            color: Theme.textHi
            font.family: Theme.fontSans
            font.pixelSize: Theme.tileStationNameSize
            font.weight: Font.DemiBold
        }

        Text {
            objectName: "tileLocation"
            text: root.location
            color: Theme.textLow
            font.family: Theme.fontMono
            font.pixelSize: Theme.tileLocationSize
        }

        RowLayout {
            objectName: "tileMetricsRow"
            Layout.fillWidth: true
            spacing: 24
            opacity: root.online ? 1.0 : 0.4

            ColumnLayout {
                spacing: 3
                RowLayout {
                    spacing: 3
                    Text {
                        objectName: "tileTempValue"
                        text: root.temperatureC.toFixed(1)
                        color: Theme.textHi
                        font.family: Theme.fontMono
                        font.pixelSize: Theme.tileMetricValueSize
                        font.weight: Font.DemiBold
                    }
                    Text {
                        objectName: "tileTempUnit"
                        text: "°C"
                        color: Theme.textLow
                        font.pixelSize: Theme.tileMetricUnitSize
                    }
                }
                Text {
                    text: "Temp"
                    color: Theme.textLow
                    font.pixelSize: Theme.tileMetricLabelSize
                }
            }

            ColumnLayout {
                spacing: 3
                RowLayout {
                    spacing: 3
                    Text {
                        objectName: "tileCo2Value"
                        text: String(root.co2Ppm)
                        color: root.co2Warn ? Theme.warn : Theme.textHi
                        font.family: Theme.fontMono
                        font.pixelSize: Theme.tileMetricValueSize
                        font.weight: Font.DemiBold
                    }
                    Text {
                        objectName: "tileCo2Unit"
                        text: "ppm"
                        color: Theme.textLow
                        font.pixelSize: Theme.tileMetricUnitSize
                    }
                }
                Text {
                    text: "CO₂"
                    color: Theme.textLow
                    font.pixelSize: Theme.tileMetricLabelSize
                }
            }

            ColumnLayout {
                spacing: 3
                RowLayout {
                    spacing: 3
                    Text {
                        objectName: "tileHumidityValue"
                        text: String(root.humidityPct)
                        color: Theme.textHi
                        font.family: Theme.fontMono
                        font.pixelSize: Theme.tileMetricValueSize
                        font.weight: Font.DemiBold
                    }
                    Text {
                        objectName: "tileHumidityUnit"
                        text: "%"
                        color: Theme.textLow
                        font.pixelSize: Theme.tileMetricUnitSize
                    }
                }
                Text {
                    text: "RH"
                    color: Theme.textLow
                    font.pixelSize: Theme.tileMetricLabelSize
                }
            }
        }

        Item {
            Layout.fillHeight: true
        }

        RowLayout {
            Layout.fillWidth: true
            spacing: 10

            Rectangle {
                objectName: "tileStatusDot"
                Layout.alignment: Qt.AlignVCenter
                width: 12
                height: 12
                radius: 6
                color: root.online ? Theme.good : Theme.bad
            }

            Text {
                objectName: "tileStatusText"
                text: root.online ? "Online" : "Offline"
                color: root.online ? Theme.good : Theme.bad
                font.family: Theme.fontSans
                font.pixelSize: Theme.tileStatusTextSize
                font.weight: Font.DemiBold
            }

            Text {
                text: "·"
                color: Theme.textLow
                font.pixelSize: Theme.tileStatusMetaSize
            }

            Text {
                objectName: "tileStatusMeta"
                text: root.lastSeenText
                color: Theme.textLow
                font.family: Theme.fontMono
                font.pixelSize: Theme.tileStatusMetaSize
            }

            Item {
                Layout.fillWidth: true
            }
        }
    }
}
