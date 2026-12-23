import QtQuick
import QtQuick.Layouts

Rectangle {
    id: root

    property string stationName: ""
    property string location: ""
    property real temperatureC: 0
    property int co2Ppm: 0
    property int humidityPct: 0
    property bool online: true
    property string lastSeenText: ""
    // "Open a window" reminder, decided by the C++ VentilationReminder.
    property bool ventilationNeeded: false
    property bool ventilationUrgent: false
    property int ventilationMinutes: 0
    // "rising"/"falling"/"steady", "" if unknown (Co2Trend).
    property string co2Trend: ""
    // "dries"/"humidOutside"/"" and the absolute humidities in g/m3
    // (HumidityAdvice) - shown only when the CO2 reminder isn't.
    property string humidityAdvice: ""
    property real indoorAbsoluteHumidity: 0
    property real outdoorAbsoluteHumidity: 0

    // The one advice strip's content, by priority: CO2 reminder (urgent or
    // not), then the humidity advice; null shows no strip. Never for an
    // offline station: its last value is stale (VentilationReminder/
    // HumidityAdvice already ensure this; the tile enforces it too).
    // "Outside air is humid" is information, not a call to act: neutral tone.
    readonly property var advice: {
        if (!online)
            return null
        if (ventilationNeeded)
            return {
                title: ventilationUrgent ? "Open a window now" : "Open a window",
                detail: (co2Trend === "falling" ? "Falling · high for " : "CO₂ high for ")
                        + formatVentilationDuration(ventilationMinutes),
                tone: ventilationUrgent ? Theme.bad : Theme.warn,
            }
        if (humidityAdvice === "")
            return null
        return {
            title: humidityAdvice === "dries" ? "Ventilate to dry" : "Outside air is humid",
            detail: outdoorAbsoluteHumidity.toFixed(1) + " g/m³ out, " + indoorAbsoluteHumidity.toFixed(1) + " g/m³ in",
            tone: humidityAdvice === "dries" ? Theme.warn : Theme.textMid,
        }
    }

    function formatVentilationDuration(minutes) {
        if (minutes < 1)
            return "<1 min"
        if (minutes < 60)
            return minutes + " min"
        const hours = Math.floor(minutes / 60)
        return minutes % 60 === 0 ? hours + " h" : hours + " h " + (minutes % 60) + " min"
    }

    signal clicked()
    signal longPressed()

    implicitWidth: content.implicitWidth + 48
    implicitHeight: content.implicitHeight + 48
    color: Theme.panel
    radius: 8
    border.width: 1
    border.color: Theme.co2BorderColor(root.co2Ppm)

    MouseArea {
        anchors.fill: parent
        onClicked: root.clicked()
        // A handled long press suppresses the following clicked().
        onPressAndHold: root.longPressed()
    }

    ColumnLayout {
        id: content
        anchors.fill: parent
        anchors.margins: 24
        spacing: 17

        Text {
            objectName: "tileStationName"
            text: root.stationName
            color: Theme.textHi
            font.family: Theme.fontSans
            font.pixelSize: Theme.tileStationNameSize
            font.weight: Font.DemiBold
        }

        Text {
            objectName: "tileLocation"
            text: root.location
            color: Theme.textLow
            font.family: Theme.fontMono
            font.pixelSize: Theme.tileLocationSize
        }

        // The values spread across the tile (its width is a third of the row,
        // not its content's); the spacers' 12 px minimum lets the widest values
        // (4-digit CO2 with arrow, 100 %) still fit.
        RowLayout {
            objectName: "tileMetricsRow"
            Layout.fillWidth: true
            spacing: 0
            opacity: root.online ? 1.0 : 0.4

            ColumnLayout {
                spacing: 3
                RowLayout {
                    spacing: 3
                    Text {
                        objectName: "tileTempValue"
                        text: root.temperatureC.toFixed(1)
                        color: Theme.textHi
                        font.family: Theme.fontMono
                        font.pixelSize: Theme.tileMetricValueSize
                        font.weight: Font.DemiBold
                    }
                    Text {
                        objectName: "tileTempUnit"
                        text: "°C"
                        color: Theme.textLow
                        font.pixelSize: Theme.tileMetricUnitSize
                    }
                }
                Text {
                    text: "Temp"
                    color: Theme.textLow
                    font.pixelSize: Theme.tileMetricLabelSize
                }
            }

            Item {
                Layout.fillWidth: true
                Layout.minimumWidth: 12
            }

            ColumnLayout {
                spacing: 3
                RowLayout {
                    spacing: 3
                    Text {
                        objectName: "tileCo2Value"
                        text: String(root.co2Ppm)
                        color: Theme.co2Color(root.co2Ppm)
                        font.family: Theme.fontMono
                        font.pixelSize: Theme.tileMetricValueSize
                        font.weight: Font.DemiBold
                    }
                    Text {
                        objectName: "tileCo2Unit"
                        text: "ppm"
                        color: Theme.textLow
                        font.pixelSize: Theme.tileMetricUnitSize
                    }
                    // CO2 over the last 10 min - shows whether ventilating works.
                    Text {
                        objectName: "tileCo2Trend"
                        visible: root.online && root.co2Trend !== ""
                        text: root.co2Trend === "rising" ? "↑" : root.co2Trend === "falling" ? "↓" : "→"
                        color: root.co2Trend === "rising" ? Theme.warn
                             : root.co2Trend === "falling" ? Theme.good : Theme.textLow
                        font.family: Theme.fontMono
                        font.pixelSize: Theme.tileCo2TrendSize
                        font.weight: Font.Bold
                    }
                }
                Text {
                    text: "CO₂"
                    color: Theme.textLow
                    font.pixelSize: Theme.tileMetricLabelSize
                }
            }

            Item {
                Layout.fillWidth: true
                Layout.minimumWidth: 12
            }

            ColumnLayout {
                spacing: 3
                RowLayout {
                    spacing: 3
                    Text {
                        objectName: "tileHumidityValue"
                        text: String(root.humidityPct)
                        color: Theme.humidityColor(root.humidityPct)
                        font.family: Theme.fontMono
                        font.pixelSize: Theme.tileMetricValueSize
                        font.weight: Font.DemiBold
                    }
                    Text {
                        objectName: "tileHumidityUnit"
                        text: "%"
                        color: Theme.textLow
                        font.pixelSize: Theme.tileMetricUnitSize
                    }
                }
                Text {
                    text: "RH"
                    color: Theme.textLow
                    font.pixelSize: Theme.tileMetricLabelSize
                }
            }
        }

        Rectangle {
            id: ventilationStrip
            objectName: "tileVentilationStrip"
            readonly property color tone: root.advice ? root.advice.tone : Theme.textMid
            visible: root.advice !== null
            Layout.fillWidth: true
            Layout.topMargin: 4
            implicitHeight: ventilationRow.implicitHeight + 20
            radius: 6
            color: Qt.rgba(tone.r, tone.g, tone.b, 0.14)
            border.width: 1
            border.color: Qt.rgba(tone.r, tone.g, tone.b, 0.6)

            RowLayout {
                id: ventilationRow
                anchors.fill: parent
                anchors.leftMargin: 14
                anchors.rightMargin: 14
                spacing: 12

                Text {
                    text: "\u{F11DB}" // Nerd Font md-window_open_variant
                    color: ventilationStrip.tone
                    font.family: Theme.fontMono
                    font.pixelSize: Theme.tileVentilationIconSize
                }

                ColumnLayout {
                    Layout.fillWidth: true
                    spacing: 2

                    Text {
                        objectName: "tileVentilationTitle"
                        Layout.fillWidth: true
                        elide: Text.ElideRight
                        text: root.advice ? root.advice.title : ""
                        color: ventilationStrip.tone
                        font.family: Theme.fontSans
                        font.pixelSize: Theme.tileVentilationTitleSize
                        font.weight: Font.DemiBold
                    }
                    Text {
                        objectName: "tileVentilationDetail"
                        Layout.fillWidth: true
                        elide: Text.ElideRight
                        text: root.advice ? root.advice.detail : ""
                        color: Theme.textMid
                        font.family: Theme.fontMono
                        font.pixelSize: Theme.tileVentilationDetailSize
                    }
                }
            }
        }

        Item {
            Layout.fillHeight: true
        }

        RowLayout {
            Layout.fillWidth: true
            spacing: 10

            Rectangle {
                objectName: "tileStatusDot"
                Layout.alignment: Qt.AlignVCenter
                width: 12
                height: 12
                radius: 6
                color: root.online ? Theme.good : Theme.bad
            }

            Text {
                objectName: "tileStatusText"
                text: root.online ? "Online" : "Offline"
                color: root.online ? Theme.good : Theme.bad
                font.family: Theme.fontSans
                font.pixelSize: Theme.tileStatusTextSize
                font.weight: Font.DemiBold
            }

            Text {
                text: "·"
                color: Theme.textLow
                font.pixelSize: Theme.tileStatusMetaSize
            }

            Text {
                objectName: "tileStatusMeta"
                text: root.lastSeenText
                color: Theme.textLow
                font.family: Theme.fontMono
                font.pixelSize: Theme.tileStatusMetaSize
            }

            Item {
                Layout.fillWidth: true
            }
        }
    }
}
