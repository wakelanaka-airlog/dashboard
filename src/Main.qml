import QtQuick
import QtQuick.Controls
import QtQuick.Window

ApplicationWindow {
    id: window

    width: 1024
    height: 600
    minimumWidth: 640
    minimumHeight: 360
    visible: true
    visibility: Window.FullScreen
    title: "Airlog Monitor"
    color: Theme.frameBg

    // ApplicationWindow is a Window, not an Item - it has no `rotation`
    // property, so the UI is rotated inside it instead.
    RotatedContainer {
        anchors.fill: parent
        angle: 90

        StackView {
            id: stackView
            anchors.fill: parent
            initialItem: dashboardPageComponent
        }

        // Above every page, so the outcome is seen wherever the user is.
        CalibrationBanner {
            anchors.left: parent.left
            anchors.right: parent.right
            anchors.bottom: parent.bottom
            anchors.margins: 24
            height: implicitHeight
            z: 1
            state: calibrationController.stateName
            stationName: {
                const station = climateStationsModel.stationForLocation(calibrationController.room)
                return station.name !== undefined ? station.name : calibrationController.room
            }
            targetCo2Ppm: calibrationController.targetCo2Ppm
            correctionPpm: calibrationController.correctionPpm

            onDismissed: calibrationController.dismiss()
        }
    }

    Component {
        id: dashboardPageComponent

        DashboardPage {
            mqttOnline: mqttConnectionMonitor.online
            restApiOnline: restApiStatus.online
            restApiLastSuccessMs: restApiStatus.lastSuccessMs
            outdoorAvailable: outdoorWeather.available
            outdoorTemperatureC: outdoorWeather.temperatureC
            outdoorHumidityPct: outdoorWeather.humidityPct
            outdoorWeatherIcon: outdoorWeather.weatherIcon
            stationsModel: climateStationsModel
            onlineCount: climateStationsModel.onlineCount
            calibrationDefaultTargetCo2Ppm: calibrationController.defaultTargetCo2Ppm
            calibrationMinTargetCo2Ppm: calibrationController.minTargetCo2Ppm
            calibrationMaxTargetCo2Ppm: calibrationController.maxTargetCo2Ppm
            lastCalibrationFor: room => calibrationController.lastCalibration(room)

            onCalibrationRequested: (location, targetCo2Ppm) => {
                calibrationController.requestCalibration(location, targetCo2Ppm);
            }

            onStationSelected: (location) => {
                climateHistoryController.room = location;
                stackView.push(climateHistoryPageComponent, {
                    location: location,
                });
            }
        }
    }

    Component {
        id: climateHistoryPageComponent

        ClimateHistoryPage {
            controller: climateHistoryController
            stationsModel: climateStationsModel

            onBackRequested: {
                stackView.pop();
                climateHistoryController.room = "";
            }
        }
    }
}
