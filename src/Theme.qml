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

    readonly property string fontSans: "JetBrainsMono Nerd Font Mono"
    readonly property string fontMono: "JetBrainsMono Nerd Font Mono"

    readonly property int co2WarnThreshold: 1000

    readonly property int tileStationNameSize: 22
    readonly property int tileLocationSize: 17
    readonly property int tileMetricValueSize: 32
    readonly property int tileMetricUnitSize: 19
    readonly property int tileMetricLabelSize: 15
    readonly property int tileStatusTextSize: 19
    readonly property int tileStatusMetaSize: 17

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
