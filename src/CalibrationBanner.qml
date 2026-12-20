import QtQuick
import QtQuick.Layouts

// Shows the progress/outcome of a CO2 calibration (CalibrationController's
// stateName) - most importantly, when the node can be taken back to its room.
Rectangle {
    id: root

    // "idle", "waiting", "succeeded", "failed", "timedOut" or "sendFailed".
    property string state: "idle"
    property string stationName: ""
    property int targetCo2Ppm: 0
    property int correctionPpm: 0

    signal dismissed()

    readonly property color stateColor: {
        if (root.state === "succeeded")
            return Theme.good
        if (root.state === "waiting")
            return Theme.accent
        return Theme.bad
    }

    function formatCorrection(ppm) {
        return (ppm > 0 ? "+" : "") + ppm + " ppm"
    }

    function messageFor(state) {
        switch (state) {
        case "waiting":
            return "Calibrating " + root.stationName + " to " + root.targetCo2Ppm
                   + " ppm… Keep the node in fresh air, this takes a few minutes."
        case "succeeded":
            return root.stationName + " calibrated (correction " + formatCorrection(root.correctionPpm)
                   + "). You can take the node back to its room now."
        case "failed":
            return "Calibration of " + root.stationName
                   + " failed. Keep the node in fresh air for a few minutes and try again."
        case "timedOut":
            return "No answer from " + root.stationName + ". Check that the node is online, then try again."
        case "sendFailed":
            return "Couldn't send the calibration command – MQTT is offline."
        }
        return ""
    }

    visible: root.state !== "idle"
    implicitHeight: content.implicitHeight + 32
    color: Theme.panelRaised
    radius: 8
    border.width: 2
    border.color: root.stateColor

    RowLayout {
        id: content
        anchors.fill: parent
        anchors.margins: 16
        spacing: 16

        Rectangle {
            Layout.alignment: Qt.AlignVCenter
            width: 14
            height: 14
            radius: 7
            color: root.stateColor
        }

        Text {
            objectName: "calibrationBannerMessage"
            Layout.fillWidth: true
            text: root.messageFor(root.state)
            color: Theme.textHi
            font.family: Theme.fontSans
            font.pixelSize: Theme.calibrationBannerMessageSize
            wrapMode: Text.WordWrap
        }

        Rectangle {
            objectName: "calibrationBannerOk"
            Layout.alignment: Qt.AlignVCenter
            visible: root.state !== "waiting"
            width: 88
            height: 48
            radius: 8
            color: Theme.panel
            border.width: 1
            border.color: Theme.stroke

            Text {
                anchors.centerIn: parent
                text: "OK"
                color: Theme.textHi
                font.family: Theme.fontSans
                font.pixelSize: Theme.calibrationBannerButtonSize
                font.weight: Font.DemiBold
            }

            MouseArea {
                anchors.fill: parent
                onClicked: root.dismissed()
            }
        }
    }
}
