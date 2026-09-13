import QtQuick
import QtQuick.Layouts

Rectangle {
    id: root

    property string label: ""
    property bool good: true

    implicitWidth: content.implicitWidth + 20
    implicitHeight: content.implicitHeight + 10
    radius: height / 2
    color: Theme.panelRaised
    border.color: Theme.stroke
    border.width: 1

    RowLayout {
        id: content
        anchors.centerIn: parent
        spacing: 6

        Rectangle {
            objectName: "statusPillDot"
            Layout.alignment: Qt.AlignVCenter
            width: 6
            height: 6
            radius: 3
            color: root.good ? Theme.good : Theme.bad
        }

        Text {
            objectName: "statusPillLabel"
            Layout.alignment: Qt.AlignVCenter
            text: root.label
            color: Theme.textMid
            font.family: Theme.fontMono
            font.pixelSize: Theme.statusPillLabelSize
        }
    }
}
