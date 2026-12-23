pragma Singleton
import QtQuick

QtObject {
    readonly property color bgCanvas: "#e7e9ea"
    readonly property color frameBg: "#0F1719"
    readonly property color panel: "#172124"
    readonly property color panelRaised: "#1D2A2D"
    readonly property color stroke: "#263335"
    readonly property color textHi: "#EAF0EF"
    readonly property color textMid: "#9BAEB0"
    readonly property color textLow: "#5C6C6E"
    readonly property color accent: "#4FD1C5"
    readonly property color accentDim: "#2B4A48"
    readonly property color good: "#5FBF7F"
    readonly property color warn: "#E3A94B"
    readonly property color bad: "#E0654F"
    readonly property color wet: "#5B9FD4"

    readonly property color co2WarnBorder: "#4a3d24"
    readonly property color co2AlarmBorder: "#4a2a24"

    readonly property string fontSans: "JetBrainsMono Nerd Font Mono"
    readonly property string fontMono: "JetBrainsMono Nerd Font Mono"

    // CO2 levels: amber from co2WarnThreshold, red from co2AlarmThreshold -
    // tiles, the history header and the history chart's reference lines.
    // Defined once in C++ (models/Co2Thresholds.h), shared with the
    // "Open a window" reminder.
    readonly property int co2WarnThreshold: Co2Thresholds.warnPpm
    readonly property int co2AlarmThreshold: Co2Thresholds.alarmPpm

    function co2Color(ppm) {
        return ppm >= co2AlarmThreshold ? bad : (ppm >= co2WarnThreshold ? warn : textHi)
    }

    function co2BorderColor(ppm) {
        return ppm >= co2AlarmThreshold ? co2AlarmBorder : (ppm >= co2WarnThreshold ? co2WarnBorder : stroke)
    }

    // Relative humidity: amber below the dry or above the humid threshold
    // (mould risk) - tiles, history header, humidity reference lines.
    readonly property int humidityDryThreshold: HumidityThresholds.dryPct
    readonly property int humidityHumidThreshold: HumidityThresholds.humidPct

    function humidityColor(pct) {
        return pct < humidityDryThreshold || pct > humidityHumidThreshold ? warn : textHi
    }

    // Night hours (local time) shaded in the history charts.
    readonly property int nightStartHour: 22
    readonly property int nightEndHour: 7
    readonly property color nightShade: Qt.rgba(1, 1, 1, 0.05)

    // Dashed guideline levels in the history charts.
    readonly property var co2ReferenceLevelsPpm: [800, co2WarnThreshold, co2AlarmThreshold]
    readonly property var co2ReferenceColors: [good, warn, bad]
    readonly property real temperatureReferenceC: 20

    readonly property int tileStationNameSize: 22
    readonly property int tileLocationSize: 17
    readonly property int tileMetricValueSize: 32
    readonly property int tileMetricUnitSize: 19
    readonly property int tileMetricLabelSize: 15
    readonly property int tileStatusTextSize: 19
    readonly property int tileStatusMetaSize: 17
    readonly property int tileCo2TrendSize: 22
    readonly property int topBarOutdoorIconSize: 26
    readonly property int attributionSize: 13
    readonly property int tileVentilationIconSize: 30
    readonly property int tileVentilationTitleSize: 19
    readonly property int tileVentilationDetailSize: 15

    readonly property int historyBackIconSize: 20
    readonly property int historyTitleSize: 15
    readonly property int historySubtitleSize: 11
    readonly property int historyCurrentValueSize: 20
    readonly property int historyCurrentLabelSize: 9
    readonly property int historyRangeButtonSize: 18
    readonly property int historyMetricTabSize: 18
    readonly property int historyAxisLabelSize: 16
    readonly property int historyTooltipValueSize: 20
    readonly property int historyTooltipTimestampSize: 14
    readonly property int historyReferenceLabelSize: 14
    readonly property int historyStatLabelSize: 10
    readonly property int historyStatValueSize: 24

    readonly property int topBarBrandSize: 15
    readonly property int topBarClockSize: 13
    readonly property int statusPillLabelSize: 11
    readonly property int climateSectionTitleSize: 12
    readonly property int climateSectionOnlineCountSize: 12

    readonly property int calibrationDialogTitleSize: 22
    readonly property int calibrationDialogBodySize: 17
    readonly property int calibrationDialogTargetValueSize: 32
    readonly property int calibrationDialogStepButtonSize: 28
    readonly property int calibrationDialogButtonSize: 19
    readonly property int calibrationBannerMessageSize: 17
    readonly property int calibrationBannerButtonSize: 17
}
