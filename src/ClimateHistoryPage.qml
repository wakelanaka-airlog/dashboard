import QtQuick
import QtQuick.Layouts
import QtCharts

Rectangle {
    id: root

    property string location: ""
    property var stationsModel: null
    property var controller: null

   property int liveRevision: 0
    Connections {
        target: root.stationsModel
        function onModelReset() { root.liveRevision++ }
    }
    readonly property var liveStation: {
        root.liveRevision;
        return root.stationsModel ? root.stationsModel.stationForLocation(root.location) : {}
    }

    readonly property string stationName: liveStation.name !== undefined ? liveStation.name : ""
    readonly property real temperatureC: liveStation.temperatureC !== undefined ? liveStation.temperatureC : 0
    readonly property int co2Ppm: liveStation.co2Ppm !== undefined ? liveStation.co2Ppm : 0
    readonly property real humidityPct: liveStation.humidityPct !== undefined ? liveStation.humidityPct : 0
    readonly property bool online: liveStation.online !== undefined ? liveStation.online : false
    readonly property string lastSeenText: liveStation.lastSeenText !== undefined ? liveStation.lastSeenText : ""

    readonly property var rangeLabels: ["24H", "7D", "30D"]
    readonly property var metricTabs: [
        {label: "Temperature", color: Theme.accent},
        {label: "CO₂", color: Theme.warn},
        {label: "Humidity", color: Theme.wet},
    ]
    readonly property int selectedMetricIndex: root.controller ? root.controller.selectedMetricIndex : 0
    readonly property var statLabels: [
        ["Min Temp", "Max Temp", "Avg Temp"],
        ["Min CO₂", "Max CO₂", "Avg CO₂"],
        ["Min RH", "Max RH", "Avg RH"],
    ][root.selectedMetricIndex]

    function formatStatValue(value) {
        if (!root.controller)
            return "—"
        switch (root.selectedMetricIndex) {
            case 0:
                return value.toFixed(1) + "°C"
            case 1:
                return value.toFixed(0) + " ppm"
            default:
                return value.toFixed(0) + "%"
        }
    }

    signal backRequested()

    color: Theme.frameBg

    ColumnLayout {
        anchors.fill: parent
        spacing: 0

        RowLayout {
            Layout.fillWidth: true
            Layout.preferredHeight: 60
            Layout.minimumHeight: 60
            Layout.maximumHeight: 60
            spacing: 16

            Rectangle {
                objectName: "historyBackButton"
                Layout.leftMargin: 24
                Layout.alignment: Qt.AlignVCenter
                width: 34
                height: 34
                radius: 8
                color: Theme.panelRaised
                border.width: 1
                border.color: Theme.stroke

                Text {
                    anchors.centerIn: parent
                    text: "‹"
                    color: Theme.textHi
                    font.pixelSize: Theme.historyBackIconSize
                }

                MouseArea {
                    anchors.fill: parent
                    onClicked: root.backRequested()
                }
            }

            ColumnLayout {
                spacing: 1
                Text {
                    objectName: "historyTitle"
                    text: root.stationName + " — " + root.location
                    color: Theme.textHi
                    font.family: Theme.fontSans
                    font.pixelSize: Theme.historyTitleSize
                    font.weight: Font.Bold
                }
                Text {
                    objectName: "historySubtitle"
                    text: (root.online ? "Online" : "Offline") + " · " + root.lastSeenText
                    color: Theme.textMid
                    font.family: Theme.fontMono
                    font.pixelSize: Theme.historySubtitleSize
                }
            }

            Item {
                Layout.fillWidth: true
            }

            RowLayout {
                Layout.rightMargin: 24
                spacing: 22

                ColumnLayout {
                    spacing: 1
                    Text {
                        objectName: "historyCurrentTemp"
                        Layout.alignment: Qt.AlignRight
                        text: root.temperatureC.toFixed(1) + "°C"
                        color: Theme.textHi
                        font.family: Theme.fontMono
                        font.pixelSize: Theme.historyCurrentValueSize
                        font.weight: Font.Bold
                    }
                    Text {
                        Layout.alignment: Qt.AlignRight
                        text: "Temp"
                        color: Theme.textLow
                        font.pixelSize: Theme.historyCurrentLabelSize
                    }
                }
                ColumnLayout {
                    spacing: 1
                    Text {
                        objectName: "historyCurrentCo2"
                        Layout.alignment: Qt.AlignRight
                        text: root.co2Ppm + " ppm"
                        color: root.co2Ppm >= Theme.co2WarnThreshold ? Theme.warn : Theme.textHi
                        font.family: Theme.fontMono
                        font.pixelSize: Theme.historyCurrentValueSize
                        font.weight: Font.Bold
                    }
                    Text {
                        Layout.alignment: Qt.AlignRight
                        text: "CO₂"
                        color: Theme.textLow
                        font.pixelSize: Theme.historyCurrentLabelSize
                    }
                }
                ColumnLayout {
                    spacing: 1
                    Text {
                        objectName: "historyCurrentHumidity"
                        Layout.alignment: Qt.AlignRight
                        text: root.humidityPct.toFixed(0) + "%"
                        color: Theme.textHi
                        font.family: Theme.fontMono
                        font.pixelSize: Theme.historyCurrentValueSize
                        font.weight: Font.Bold
                    }
                    Text {
                        Layout.alignment: Qt.AlignRight
                        text: "RH"
                        color: Theme.textLow
                        font.pixelSize: Theme.historyCurrentLabelSize
                    }
                }
            }
        }
        Rectangle {
            Layout.fillWidth: true; height: 1; color: Theme.stroke
        }

        RowLayout {
            objectName: "historyRangeBar"
            Layout.fillWidth: true
            Layout.margins: 24
            Layout.topMargin: 16
            Layout.bottomMargin: 0
            spacing: 8

            Repeater {
                model: root.rangeLabels
                delegate: Rectangle {
                    id: rangeButton
                    required property string modelData
                    required property int index

                    objectName: "historyRangeButton" + index
                    implicitWidth: rangeLabelText.implicitWidth + 32
                    implicitHeight: 44
                    radius: 6
                    border.width: 1
                    readonly property bool active: root.controller && root.controller.selectedRangeIndex === index
                    color: active ? Theme.accentDim : Theme.panel
                    border.color: active ? Theme.accent : Theme.stroke

                    Text {
                        id: rangeLabelText
                        anchors.centerIn: parent
                        text: rangeButton.modelData
                        color: rangeButton.active ? Theme.accent : Theme.textMid
                        font.family: Theme.fontMono
                        font.pixelSize: Theme.historyRangeButtonSize
                    }

                    MouseArea {
                        anchors.fill: parent
                        onClicked: if (root.controller) root.controller.selectRange(rangeButton.index)
                    }
                }
            }

            Item {
                Layout.fillWidth: true
            }
        }

        Rectangle {
            objectName: "historyChartBox"
            Layout.fillWidth: true
            Layout.fillHeight: true
            Layout.margins: 24
            Layout.topMargin: 16
            color: Theme.panel
            radius: 8
            border.width: 1
            border.color: Theme.stroke

            ColumnLayout {
                anchors.fill: parent
                anchors.margins: 16
                spacing: 14

                RowLayout {
                    objectName: "historyMetricTabs"
                    Layout.fillWidth: true
                    spacing: 8

                    Repeater {
                        model: root.metricTabs
                        delegate: Rectangle {
                            id: metricTab
                            required property var modelData
                            required property int index

                            objectName: "historyMetricTab" + index
                            implicitWidth: tabRow.implicitWidth + 28
                            implicitHeight: 44
                            radius: 22
                            border.width: 1
                            readonly property bool active: root.selectedMetricIndex === index
                            color: Theme.panelRaised
                            border.color: metricTab.active ? Theme.textMid : Theme.stroke

                            RowLayout {
                                id: tabRow
                                anchors.centerIn: parent
                                spacing: 7

                                Rectangle {
                                    Layout.alignment: Qt.AlignVCenter
                                    width: 7
                                    height: 7
                                    radius: 3.5
                                    color: metricTab.modelData.color
                                    opacity: metricTab.active ? 1.0 : 0.5
                                }
                                Text {
                                    text: metricTab.modelData.label
                                    color: metricTab.active ? Theme.textHi : Theme.textMid
                                    font.family: Theme.fontSans
                                    font.pixelSize: Theme.historyMetricTabSize
                                    font.weight: Font.DemiBold
                                }
                            }

                            MouseArea {
                                anchors.fill: parent
                                onClicked: if (root.controller) root.controller.selectMetric(metricTab.index)
                            }
                        }
                    }

                    Item {
                        Layout.fillWidth: true
                    }
                }

                ChartView {
                    id: chartView
                    objectName: "historyChartView"
                    Layout.fillWidth: true
                    Layout.fillHeight: true
                    backgroundColor: "transparent"
                    legend.visible: false
                    antialiasing: true

                    readonly property var points: root.controller ? root.controller.points : []
                    readonly property int metricIndex: root.selectedMetricIndex
                    readonly property bool isMultiDayRange: root.controller && root.controller.selectedRangeIndex >= 1

                    DateTimeAxis {
                        id: axisTime
                        format: chartView.isMultiDayRange ? "dd.MM" : "hh:mm"
                        labelsColor: Theme.textLow
                        labelsFont.family: Theme.fontMono
                        labelsFont.pixelSize: Theme.historyAxisLabelSize
                        gridLineColor: Theme.stroke
                        lineVisible: false
                    }
                    ValueAxis {
                        id: axisValue
                        min: chartView.metricIndex === 0
                            ? (chartView.points.length > 0 ? Math.floor(root.controller.minValue - 2) : 10)
                            : 0
                        max: chartView.metricIndex === 0
                            ? (chartView.points.length > 0 ? Math.ceil(root.controller.maxValue + 2) : 30)
                            : (chartView.metricIndex === 1 ? 1400 : 100)
                        labelFormat: "%.0f"
                        labelsColor: Theme.textLow
                        labelsFont.family: Theme.fontMono
                        labelsFont.pixelSize: Theme.historyAxisLabelSize
                        gridLineColor: Theme.stroke
                        lineVisible: false
                    }

                    SplineSeries {
                        id: valueSeries
                        objectName: "historyValueSeries"
                        axisX: axisTime
                        axisY: axisValue
                        color: chartView.metricIndex === 0 ? Theme.accent
                            : (chartView.metricIndex === 1 ? Theme.warn : Theme.wet)
                        width: 2.5

                        onHovered: (point, state) => {
                            if (!state) {
                                hoverOverlay.hide()
                                return
                            }

                            const pos = chartView.mapToPosition(point, valueSeries)
                            hoverOverlay.show(pos.x, pos.y, root.formatStatValue(point.y),
                                Qt.formatDateTime(new Date(point.x), "dd.MM.yyyy hh:mm"))
                        }
                    }

                    ChartHoverOverlay {
                        id: hoverOverlay
                        anchors.fill: parent
                        accentColor: valueSeries.color
                        plotTop: chartView.plotArea.top
                        plotHeight: chartView.plotArea.height
                        boundsWidth: chartView.width
                    }

                    function rebuild() {
                        valueSeries.clear();

                        axisTime.min = new Date(root.controller.axisMinMs);
                        axisTime.max = new Date(root.controller.axisMaxMs);
                        axisTime.tickCount = root.controller.axisTickCount;

                        if (points.length === 0)
                            return;

                        for (let i = 0; i < points.length; i++) {
                            const p = points[i];
                            let value;
                            switch (metricIndex) {
                                case 0:
                                    value = p.temperatureC;
                                    break;
                                case 1:
                                    value = p.co2Ppm;
                                    break;
                                default:
                                    value = p.humidityPct;
                                    break;
                            }
                            valueSeries.append(p.timestampMs, value);
                        }
                    }

                    onPointsChanged: rebuild()
                    onMetricIndexChanged: rebuild()
                    onIsMultiDayRangeChanged: rebuild()
                    Component.onCompleted: rebuild()
                }
            }
        }

        RowLayout {
            objectName: "historyStatsRow"
            Layout.fillWidth: true
            Layout.margins: 24
            Layout.topMargin: 14
            Layout.bottomMargin: 20
            spacing: 12

            Repeater {
                model: [
                    {
                        label: root.statLabels[0],
                        value: root.formatStatValue(root.controller ? root.controller.minValue : 0)
                    },
                    {
                        label: root.statLabels[1],
                        value: root.formatStatValue(root.controller ? root.controller.maxValue : 0)
                    },
                    {
                        label: root.statLabels[2],
                        value: root.formatStatValue(root.controller ? root.controller.avgValue : 0)
                    },
                ]
                delegate: Rectangle {
                    id: statBox
                    required property var modelData
                    required property int index

                    objectName: "historyStatBox" + index
                    Layout.fillWidth: true
                    Layout.preferredHeight: 76
                    color: Theme.panel
                    radius: 8
                    border.width: 1
                    border.color: Theme.stroke

                    ColumnLayout {
                        anchors.fill: parent
                        anchors.margins: 12
                        spacing: 2

                        Text {
                            text: statBox.modelData.label
                            color: Theme.textLow
                            font.pixelSize: Theme.historyStatLabelSize
                            font.capitalization: Font.AllUppercase
                            font.letterSpacing: 0.5
                        }
                        Text {
                            objectName: "historyStatValue" + statBox.index
                            text: statBox.modelData.value
                            color: Theme.textHi
                            font.family: Theme.fontMono
                            font.pixelSize: Theme.historyStatValueSize
                            font.weight: Font.DemiBold
                        }
                    }
                }
            }
        }
    }
}
