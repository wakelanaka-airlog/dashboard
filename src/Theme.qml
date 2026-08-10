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

    readonly property string fontSans: "Inter"
    readonly property string fontMono: "JetBrainsMono Nerd Font Mono"

    readonly property int co2WarnThreshold: 1000
}
