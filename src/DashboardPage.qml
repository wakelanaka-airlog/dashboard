import QtQuick
import QtQuick.Layouts

Rectangle {
    id: root

    property var stationsModel: null
    property int onlineCount: 0
    property bool mqttOnline: true

    signal stationSelected(string name, string location, real temperatureC, int co2Ppm, int humidityPct,
                           bool online, string lastSeenText)

    color: Theme.frameBg

    ColumnLayout {
        anchors.fill: parent
        spacing: 0

        TopBar {
            Layout.fillWidth: true
            mqttOnline: root.mqttOnline
        }

        ColumnLayout {
            Layout.fillWidth: true
            Layout.margins: 24
            Layout.topMargin: 20
            spacing: 8

            RowLayout {
                Layout.fillWidth: true

                Text {
                    objectName: "climateSectionTitle"
                    text: "Climate Stations"
                    color: Theme.textMid
                    font.family: Theme.fontSans
                    font.pixelSize: 12
                    font.weight: Font.DemiBold
                    font.capitalization: Font.AllUppercase
                    font.letterSpacing: 1
                }

                Item {
                    Layout.fillWidth: true
                }

                Text {
                    objectName: "climateSectionOnlineCount"
                    text: root.onlineCount + " online"
                    color: Theme.accent
                    font.family: Theme.fontMono
                    font.pixelSize: 12
                }
            }

            Item {
                Layout.fillWidth: true
                implicitHeight: climateStationsList.implicitHeight

                ListView {
                    id: climateStationsList
                    objectName: "climateStationsList"
                    anchors.fill: parent
                    implicitHeight: 160
                    orientation: ListView.Horizontal
                    spacing: 14
                    clip: true
                    model: root.stationsModel

                    delegate: ClimateStationTile {
                        height: climateStationsList.height
                        stationName: model.name
                        location: model.location
                        temperatureC: model.temperatureC
                        co2Ppm: model.co2Ppm
                        humidityPct: model.humidityPct
                        online: model.online
                        lastSeenText: model.lastSeenText

                        onClicked: root.stationSelected(model.name, model.location, model.temperatureC,
                            model.co2Ppm, model.humidityPct, model.online,
                            model.lastSeenText)
                    }
                }

                Rectangle {
                    anchors.top: parent.top
                    anchors.right: parent.right
                    anchors.bottom: parent.bottom
                    width: 36
                    gradient: Gradient {
                        orientation: Gradient.Horizontal
                        GradientStop {
                            position: 0.0; color: "transparent"
                        }
                        GradientStop {
                            position: 1.0; color: Theme.frameBg
                        }
                    }
                }
            }
        }

        Item {
            Layout.fillHeight: true
        }
    }
}
