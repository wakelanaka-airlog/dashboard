import QtQuick
import QtQuick.Layouts
import QtQuick.Shapes

Item {
    id: root

    property color accentColor: Theme.accent
    property real plotTop: 0
    property real plotHeight: 0
    property real boundsWidth: 0

    function show(x, y, valueText, timestampText) {
        hoverLine.x = x
        hoverLine.y = root.plotTop
        hoverLine.height = root.plotHeight

        hoverDot.x = x - hoverDot.width / 2
        hoverDot.y = y - hoverDot.height / 2

        tooltip.valueText = valueText
        tooltip.timestampText = timestampText
        tooltip.x = (x + tooltip.width + 14 <= root.boundsWidth) ? x + 14 : x - tooltip.width - 14
        tooltip.y = (y - tooltip.height - 14 >= 0) ? y - tooltip.height - 14 : y + 14

        hoverLine.visible = true
        hoverDot.visible = true
        tooltip.visible = true
    }

    function hide() {
        hoverLine.visible = false
        hoverDot.visible = false
        tooltip.visible = false
    }

    Shape {
        id: hoverLine
        objectName: "historyChartHoverLine"
        visible: false
        width: 1
        z: 5

        ShapePath {
            strokeColor: root.accentColor
            strokeWidth: 1
            strokeStyle: ShapePath.DashLine
            dashPattern: [4, 4]
            fillColor: "transparent"
            startX: 0
            startY: 0
            PathLine {
                x: 0
                y: hoverLine.height
            }
        }
    }

    Rectangle {
        id: hoverDot
        objectName: "historyChartHoverDot"
        visible: false
        width: 9
        height: 9
        radius: 4.5
        color: Theme.panel
        border.width: 2
        border.color: root.accentColor
        z: 6
    }

    Rectangle {
        id: tooltip
        objectName: "historyChartTooltip"
        visible: false
        z: 10

        property string valueText: ""
        property string timestampText: ""

        implicitWidth: tooltipContent.implicitWidth + 20
        implicitHeight: tooltipContent.implicitHeight + 16
        radius: 6
        color: Theme.panelRaised
        border.width: 1
        border.color: Theme.stroke

        ColumnLayout {
            id: tooltipContent
            anchors.centerIn: parent
            spacing: 2

            Text {
                objectName: "historyChartTooltipValue"
                text: tooltip.valueText
                color: Theme.textHi
                font.family: Theme.fontMono
                font.pixelSize: Theme.historyTooltipValueSize
                font.weight: Font.DemiBold
            }
            Text {
                objectName: "historyChartTooltipTimestamp"
                text: tooltip.timestampText
                color: Theme.textLow
                font.family: Theme.fontMono
                font.pixelSize: Theme.historyTooltipTimestampSize
            }
        }
    }
}
