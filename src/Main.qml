import QtQuick
import QtQuick.Controls

ApplicationWindow {
    id: window

    width: 1024
    height: 600
    minimumWidth: 640
    minimumHeight: 360
    visible: true
    title: "Airlog Monitor"
    color: Theme.frameBg

    StackView {
        id: stackView
        anchors.fill: parent
        initialItem: dashboardPageComponent
    }

    Component {
        id: dashboardPageComponent

        DashboardPage {
            mqttOnline: mqttConnectionMonitor.online
            stationsModel: climateStationsModel
            onlineCount: climateStationsModel.onlineCount

            onStationSelected: (name, location, temperatureC, co2Ppm, humidityPct, online, lastSeenText) => {
                climateHistoryController.room = location;
                stackView.push(climateHistoryPageComponent, {
                    stationName: name,
                    location: location,
                    temperatureC: temperatureC,
                    co2Ppm: co2Ppm,
                    humidityPct: humidityPct,
                    online: online,
                    lastSeenText: lastSeenText,
                });
            }
        }
    }

    Component {
        id: climateHistoryPageComponent

        ClimateHistoryPage {
            controller: climateHistoryController

            onBackRequested: stackView.pop()
        }
    }
}
