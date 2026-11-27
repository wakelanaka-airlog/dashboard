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
    }

    Component {
        id: dashboardPageComponent

        DashboardPage {
            mqttOnline: mqttConnectionMonitor.online
            stationsModel: climateStationsModel
            onlineCount: climateStationsModel.onlineCount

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
