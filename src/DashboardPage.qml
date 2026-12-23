import QtQuick
import QtQuick.Layouts

Rectangle {
    id: root

    property var stationsModel: null
    property int onlineCount: 0
    property bool mqttOnline: true
    property bool restApiOnline: true
    // Epoch ms of the last successful REST fetch, 0 if none (RestApiStatus).
    property real restApiLastSuccessMs: 0
    property bool outdoorAvailable: false
    property real outdoorTemperatureC: 0
    property real outdoorHumidityPct: 0
    property string outdoorWeatherIcon: ""

    property int calibrationDefaultTargetCo2Ppm: 425
    property int calibrationMinTargetCo2Ppm: 400
    property int calibrationMaxTargetCo2Ppm: 5000
    // room => that node's last calibration result, {} if none (Main.qml
    // binds CalibrationController.lastCalibration).
    property var lastCalibrationFor: room => ({})

    signal stationSelected(string location)
    signal calibrationRequested(string location, int targetCo2Ppm)

    color: Theme.frameBg

    ColumnLayout {
        anchors.fill: parent
        spacing: 0

        TopBar {
            Layout.fillWidth: true
            mqttOnline: root.mqttOnline
            restApiOnline: root.restApiOnline
            outdoorAvailable: root.outdoorAvailable
            outdoorTemperatureC: root.outdoorTemperatureC
            outdoorHumidityPct: root.outdoorHumidityPct
            outdoorWeatherIcon: root.outdoorWeatherIcon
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
                    font.pixelSize: Theme.climateSectionTitleSize
                    font.weight: Font.DemiBold
                    font.capitalization: Font.AllUppercase
                    font.letterSpacing: 1
                }

                Item {
                    Layout.fillWidth: true
                }

                // The tiles keep their last values while the REST API is
                // unreachable - say how old they are.
                Text {
                    objectName: "climateSectionStaleNote"
                    visible: !root.restApiOnline && root.restApiLastSuccessMs > 0
                    text: {
                        const last = new Date(root.restApiLastSuccessMs)
                        const sameDay = last.toDateString() === new Date().toDateString()
                        return "Values from " + Qt.formatDateTime(last, sameDay ? "hh:mm" : "dd.MM. hh:mm")
                    }
                    color: Theme.warn
                    font.family: Theme.fontMono
                    font.pixelSize: Theme.climateSectionOnlineCountSize
                    Layout.rightMargin: 16
                }

                Text {
                    objectName: "climateSectionOnlineCount"
                    text: root.onlineCount + " online"
                    color: Theme.accent
                    font.family: Theme.fontMono
                    font.pixelSize: Theme.climateSectionOnlineCountSize
                }
            }

            Item {
                Layout.fillWidth: true
                implicitHeight: climateStationsList.implicitHeight

                ListView {
                    id: climateStationsList
                    objectName: "climateStationsList"
                    anchors.fill: parent
                    // Room for the tile's "Open a window" strip.
                    implicitHeight: 355
                    orientation: ListView.Horizontal
                    spacing: 24
                    clip: true
                    model: root.stationsModel

                    // The home has three stations: they share the row equally
                    // (a fourth scrolls, with the fade below as a hint).
                    readonly property int tilesPerRow: 3

                    delegate: ClimateStationTile {
                        width: (climateStationsList.width
                                - (climateStationsList.tilesPerRow - 1) * climateStationsList.spacing)
                               / climateStationsList.tilesPerRow
                        height: climateStationsList.height
                        stationName: model.name
                        location: model.location
                        temperatureC: model.temperatureC
                        co2Ppm: model.co2Ppm
                        humidityPct: model.humidityPct
                        online: model.online
                        lastSeenText: model.lastSeenText
                        ventilationNeeded: model.ventilationNeeded
                        ventilationUrgent: model.ventilationUrgent
                        ventilationMinutes: model.ventilationMinutes
                        co2Trend: model.co2Trend
                        humidityAdvice: model.humidityAdvice
                        indoorAbsoluteHumidity: model.indoorAbsoluteHumidity
                        outdoorAbsoluteHumidity: model.outdoorAbsoluteHumidity

                        onClicked: root.stationSelected(model.location)
                        onLongPressed: calibrationDialog.open(model.location, model.name, model.online,
                                                              root.lastCalibrationFor(model.location))
                    }
                }

                Rectangle {
                    objectName: "climateStationsScrollFade"
                    // Only while there's more to scroll to.
                    visible: climateStationsList.contentWidth > climateStationsList.width + 1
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

        // Open-Meteo's data is CC BY 4.0: attribution is required where it's
        // shown (the top bar's outdoor weather).
        Text {
            objectName: "outdoorAttribution"
            visible: root.outdoorAvailable
            Layout.alignment: Qt.AlignRight
            Layout.margins: 16
            text: "Weather data: Open-Meteo.com (CC BY 4.0)"
            color: Theme.textLow
            font.family: Theme.fontMono
            font.pixelSize: Theme.attributionSize
        }
    }

    // An in-page overlay rather than a Popup: Popups live in the window's
    // overlay, outside Main.qml's RotatedContainer, and would not be rotated.
    CalibrationDialog {
        id: calibrationDialog
        objectName: "calibrationDialog"
        anchors.fill: parent
        defaultTargetCo2Ppm: root.calibrationDefaultTargetCo2Ppm
        minTargetCo2Ppm: root.calibrationMinTargetCo2Ppm
        maxTargetCo2Ppm: root.calibrationMaxTargetCo2Ppm

        onAccepted: (room, targetCo2Ppm) => root.calibrationRequested(room, targetCo2Ppm)
    }
}
