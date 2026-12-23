import QtQuick
import QtQuick.Shapes

// Horizontal dashed line marking a fixed value (e.g. a CO2 guideline) on a
// chart, positioned from the value axis' range and the chart's plot area.
// Hidden while the value is outside the axis range.
Item {
    id: root
    objectName: "historyReferenceLine"

    property real value: 0
    property string label: ""
    property color lineColor: Theme.textMid
    property real axisMin: 0
    property real axisMax: 1
    property rect plotArea: Qt.rect(0, 0, 0, 0)
    readonly property bool dashed: true

    visible: value > axisMin && value < axisMax && axisMax > axisMin
    x: plotArea.x
    y: plotArea.y + (axisMax - value) / (axisMax - axisMin) * plotArea.height
    width: plotArea.width
    height: 1
    z: 1

    Shape {
        anchors.fill: parent

        ShapePath {
            strokeColor: root.lineColor
            strokeWidth: 1.5
            strokeStyle: ShapePath.DashLine
            dashPattern: [6, 4]
            fillColor: "transparent"
            startX: 0
            startY: 0
            PathLine {
                x: root.width
                y: 0
            }
        }
    }

    Text {
        anchors.right: parent.right
        anchors.rightMargin: 4
        anchors.bottom: parent.top
        anchors.bottomMargin: 2
        text: root.label
        color: root.lineColor
        font.family: Theme.fontMono
        font.pixelSize: Theme.historyReferenceLabelSize
    }
}
