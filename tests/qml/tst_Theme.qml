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

    function test_co2Thresholds() {
        compare(Theme.co2WarnThreshold, 1400)
        compare(Theme.co2AlarmThreshold, 2000)
        // The history chart's reference lines use the same levels.
        compare(Theme.co2ReferenceLevelsPpm, [800, 1400, 2000])
    }

    function test_humidityThresholdsComeFromCpp() {
        // Single source of truth: models/HumidityThresholds.h, also used by
        // HumidityAdvice.
        compare(HumidityThresholds.dryPct, 30)
        compare(HumidityThresholds.humidPct, 60)
        compare(Theme.humidityDryThreshold, HumidityThresholds.dryPct)
        compare(Theme.humidityHumidThreshold, HumidityThresholds.humidPct)
    }

    function test_co2ThresholdsComeFromCpp() {
        // Single source of truth: models/Co2Thresholds.h, also used by
        // VentilationReminder and HistoryValueAxis.
        compare(Co2Thresholds.warnPpm, 1400)
        compare(Co2Thresholds.alarmPpm, 2000)
        compare(Co2Thresholds.ventilationOffPpm, 1350)
        compare(Theme.co2WarnThreshold, Co2Thresholds.warnPpm)
        compare(Theme.co2AlarmThreshold, Co2Thresholds.alarmPpm)
    }

    function test_humidityColor() {
        // Dry below 30 %, mould risk above 60 %.
        compare(Theme.humidityDryThreshold, 30)
        compare(Theme.humidityHumidThreshold, 60)
        compare(Theme.humidityColor(29), Theme.warn)
        compare(Theme.humidityColor(30), Theme.textHi)
        compare(Theme.humidityColor(60), Theme.textHi)
        compare(Theme.humidityColor(61), Theme.warn)
    }

    function test_co2Color() {
        compare(Theme.co2Color(1399), Theme.textHi)
        compare(Theme.co2Color(1400), Theme.warn)
        compare(Theme.co2Color(2000), Theme.bad)
    }
}
