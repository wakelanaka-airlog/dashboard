import QtQuick
import QtQuick.Layouts

// Full-page overlay to start an air-node's CO2 forced recalibration. Opened
// by long-pressing a ClimateStationTile (see DashboardPage.qml).
Item {
    id: root

    property string room: ""
    property string stationName: ""
    // Liveness of the node when the dialog was opened - an offline node
    // can't receive the command, so Start is disabled.
    property bool online: true
    property int defaultTargetCo2Ppm: 425
    property int minTargetCo2Ppm: 400
    property int maxTargetCo2Ppm: 5000
    property int stepCo2Ppm: 5
    property int targetCo2Ppm: defaultTargetCo2Ppm
    // The node's last calibration result ({timestampMs, success,
    // targetCo2Ppm, correctionPpm}, see CalibrationController), {} if none.
    property var lastCalibration: ({})

    signal accepted(string room, int targetCo2Ppm)
    signal canceled()

    visible: false

    function open(room, stationName, online = true, lastCalibration = {}) {
        root.room = room
        root.stationName = stationName
        root.online = online
        root.lastCalibration = lastCalibration
        root.targetCo2Ppm = root.defaultTargetCo2Ppm
        root.visible = true
    }

    function lastCalibrationText() {
        const last = root.lastCalibration
        if (!last || last.timestampMs === undefined)
            return "No calibration recorded yet"
        const time = Qt.formatDateTime(new Date(last.timestampMs), "dd.MM.yyyy hh:mm")
        if (!last.success)
            return "Last calibration on " + time + " failed"
        const sign = last.correctionPpm > 0 ? "+" : ""
        return "Last calibrated " + time + " to " + last.targetCo2Ppm + " ppm (correction "
            + sign + last.correctionPpm + " ppm)"
    }

    function adjustTarget(delta) {
        root.targetCo2Ppm = Math.max(root.minTargetCo2Ppm,
                                     Math.min(root.maxTargetCo2Ppm, root.targetCo2Ppm + delta))
    }

    // Dims the page and swallows taps so the tiles below can't be hit.
    Rectangle {
        anchors.fill: parent
        color: "#000000"
        opacity: 0.6

        MouseArea {
            anchors.fill: parent
        }
    }

    Rectangle {
        id: panel
        anchors.centerIn: parent
        width: Math.min(parent.width - 48, 520)
        implicitHeight: content.implicitHeight + 48
        height: implicitHeight
        color: Theme.panel
        radius: 8
        border.width: 1
        border.color: Theme.stroke

        ColumnLayout {
            id: content
            anchors.fill: parent
            anchors.margins: 24
            spacing: 20

            Text {
                objectName: "calibrationDialogTitle"
                Layout.fillWidth: true
                text: "Calibrate CO₂ – " + root.stationName
                color: Theme.textHi
                font.family: Theme.fontSans
                font.pixelSize: Theme.calibrationDialogTitleSize
                font.weight: Font.DemiBold
                wrapMode: Text.WordWrap
            }

            Text {
                objectName: "calibrationDialogInstructions"
                Layout.fillWidth: true
                text: root.online
                      ? "Place the node in fresh air (open window or outside) for at least 5 minutes, "
                        + "then start. Outdoor air is about 425 ppm."
                      : root.stationName + " is offline. It must be online to receive the calibration "
                        + "command - check its power and WiFi, then try again."
                color: Theme.textMid
                font.family: Theme.fontSans
                font.pixelSize: Theme.calibrationDialogBodySize
                wrapMode: Text.WordWrap
            }

            Text {
                objectName: "calibrationDialogLastCalibration"
                Layout.fillWidth: true
                text: root.lastCalibrationText()
                color: root.lastCalibration && root.lastCalibration.success === false ? Theme.warn : Theme.textMid
                font.family: Theme.fontSans
                font.pixelSize: Theme.calibrationDialogBodySize
                wrapMode: Text.WordWrap
            }

            RowLayout {
                Layout.alignment: Qt.AlignHCenter
                spacing: 24

                Rectangle {
                    objectName: "calibrationDialogMinus"
                    width: 64
                    height: 64
                    radius: 8
                    color: Theme.panelRaised
                    border.width: 1
                    border.color: Theme.stroke

                    Text {
                        anchors.centerIn: parent
                        text: "−"
                        color: Theme.textHi
                        font.pixelSize: Theme.calibrationDialogStepButtonSize
                    }

                    MouseArea {
                        anchors.fill: parent
                        onClicked: root.adjustTarget(-root.stepCo2Ppm)
                    }
                }

                RowLayout {
                    spacing: 6
                    Text {
                        objectName: "calibrationDialogTarget"
                        text: String(root.targetCo2Ppm)
                        color: Theme.textHi
                        font.family: Theme.fontMono
                        font.pixelSize: Theme.calibrationDialogTargetValueSize
                        font.weight: Font.DemiBold
                    }
                    Text {
                        text: "ppm"
                        color: Theme.textLow
                        font.pixelSize: Theme.calibrationDialogBodySize
                    }
                }

                Rectangle {
                    objectName: "calibrationDialogPlus"
                    width: 64
                    height: 64
                    radius: 8
                    color: Theme.panelRaised
                    border.width: 1
                    border.color: Theme.stroke

                    Text {
                        anchors.centerIn: parent
                        text: "+"
                        color: Theme.textHi
                        font.pixelSize: Theme.calibrationDialogStepButtonSize
                    }

                    MouseArea {
                        anchors.fill: parent
                        onClicked: root.adjustTarget(root.stepCo2Ppm)
                    }
                }
            }

            RowLayout {
                Layout.fillWidth: true
                spacing: 16

                Rectangle {
                    objectName: "calibrationDialogCancel"
                    Layout.fillWidth: true
                    height: 56
                    radius: 8
                    color: Theme.panelRaised
                    border.width: 1
                    border.color: Theme.stroke

                    Text {
                        anchors.centerIn: parent
                        text: "Cancel"
                        color: Theme.textMid
                        font.family: Theme.fontSans
                        font.pixelSize: Theme.calibrationDialogButtonSize
                    }

                    MouseArea {
                        anchors.fill: parent
                        onClicked: {
                            root.visible = false
                            root.canceled()
                        }
                    }
                }

                Rectangle {
                    objectName: "calibrationDialogStart"
                    Layout.fillWidth: true
                    enabled: root.online
                    opacity: enabled ? 1.0 : 0.4
                    height: 56
                    radius: 8
                    color: Theme.accentDim
                    border.width: 1
                    border.color: Theme.accent

                    Text {
                        anchors.centerIn: parent
                        text: "Start calibration"
                        color: Theme.accent
                        font.family: Theme.fontSans
                        font.pixelSize: Theme.calibrationDialogButtonSize
                        font.weight: Font.DemiBold
                    }

                    MouseArea {
                        anchors.fill: parent
                        onClicked: {
                            root.visible = false
                            root.accepted(root.room, root.targetCo2Ppm)
                        }
                    }
                }
            }
        }
    }
}
