import QtQuick
import QtTest
import Airlog.Dashboard

TestCase {
    name: "Theme"

    function test_paletteMatchesMockup() {
        compare(Theme.bgCanvas, "#e7e9ea")
        compare(Theme.frameBg, "#0f1719")
        compare(Theme.panel, "#172124")
        compare(Theme.panelRaised, "#1d2a2d")
        compare(Theme.stroke, "#263335")
        compare(Theme.textHi, "#eaf0ef")
        compare(Theme.textMid, "#9baeb0")
        compare(Theme.textLow, "#5c6c6e")
        compare(Theme.accent, "#4fd1c5")
        compare(Theme.accentDim, "#2b4a48")
        compare(Theme.good, "#5fbf7f")
        compare(Theme.warn, "#e3a94b")
        compare(Theme.bad, "#e0654f")
        compare(Theme.wet, "#5b9fd4")
        compare(Theme.co2WarnBorder, "#4a3d24")
    }

    function test_fonts() {
        compare(Theme.fontSans, "JetBrainsMono Nerd Font Mono")
        compare(Theme.fontMono, "JetBrainsMono Nerd Font Mono")
    }

    function test_co2WarnThreshold() {
        compare(Theme.co2WarnThreshold, 1000)
    }
}
