import QtQuick
import QtTest
import Airlog.Dashboard

TestCase {
    id: testCase
    name: "ClimateStationTile"
    when: windowShown
    visible: true
    width: 320
    height: 200

    Component {
        id: tileComponent
        ClimateStationTile {
        }
    }

    function onlineStationProps() {
        return {
            stationName: "Greenhouse",
            location: "NODE-01",
            temperatureC: 22.4,
            co2Ppm: 612,
            humidityPct: 58,
            online: true,
            lastSeenText: "4s ago",
        }
    }

    function test_showsStationIdentity() {
        const tile = createTemporaryObject(tileComponent, testCase, onlineStationProps())
        compare(findChild(tile, "tileStationName").text, "Greenhouse")
        compare(findChild(tile, "tileLocation").text, "NODE-01")
    }

    function test_showsMetrics() {
        const tile = createTemporaryObject(tileComponent, testCase, onlineStationProps())
        compare(findChild(tile, "tileTempValue").text, "22.4")
        compare(findChild(tile, "tileTempUnit").text, "°C")
        compare(findChild(tile, "tileCo2Value").text, "612")
        compare(findChild(tile, "tileCo2Unit").text, "ppm")
        compare(findChild(tile, "tileHumidityValue").text, "58")
        compare(findChild(tile, "tileHumidityUnit").text, "%")
    }

    function test_onlineStatus() {
        const tile = createTemporaryObject(tileComponent, testCase, onlineStationProps())
        compare(findChild(tile, "tileStatusText").text, "Online")
        compare(findChild(tile, "tileStatusDot").color, Theme.good)
        compare(findChild(tile, "tileStatusMeta").text, "4s ago")
        compare(findChild(tile, "tileMetricsRow").opacity, 1.0)
    }

    function test_offlineStationDimsMetricsAndTurnsRed() {
        const props = onlineStationProps()
        props.online = false
        props.lastSeenText = "14m ago"
        const tile = createTemporaryObject(tileComponent, testCase, props)
        compare(findChild(tile, "tileStatusText").text, "Offline")
        compare(findChild(tile, "tileStatusDot").color, Theme.bad)
        compare(findChild(tile, "tileStatusMeta").text, "14m ago")
        compare(findChild(tile, "tileMetricsRow").opacity, 0.4)
    }

    function tileWithCo2(ppm) {
        const props = onlineStationProps()
        props.co2Ppm = ppm
        return createTemporaryObject(tileComponent, testCase, props)
    }

    function test_co2Below1400StaysNeutral() {
        for (const ppm of [1180, 1399]) {
            const tile = tileWithCo2(ppm)
            compare(findChild(tile, "tileCo2Value").color, Theme.textHi)
            compare(tile.border.color, Theme.stroke)
        }
    }

    function test_co2From1400FlagsWarnState() {
        for (const ppm of [1400, 1999]) {
            const tile = tileWithCo2(ppm)
            compare(findChild(tile, "tileCo2Value").color, Theme.warn)
            compare(tile.border.color, Theme.co2WarnBorder)
        }
    }

    function test_co2From2000FlagsAlarmState() {
        const tile = tileWithCo2(2000)
        compare(findChild(tile, "tileCo2Value").color, Theme.bad)
        compare(tile.border.color, Theme.co2AlarmBorder)
    }

    function test_humidityOutsideComfortRangeTurnsAmber() {
        for (const pct of [29, 61, 75]) {
            const props = onlineStationProps()
            props.humidityPct = pct
            const tile = createTemporaryObject(tileComponent, testCase, props)
            compare(findChild(tile, "tileHumidityValue").color, Theme.warn, pct + "%")
        }
    }

    function test_humidityInComfortRangeStaysNeutral() {
        for (const pct of [30, 45, 60]) {
            const props = onlineStationProps()
            props.humidityPct = pct
            const tile = createTemporaryObject(tileComponent, testCase, props)
            compare(findChild(tile, "tileHumidityValue").color, Theme.textHi, pct + "%")
        }
    }

    function test_normalCo2StaysNeutral() {
        const tile = createTemporaryObject(tileComponent, testCase, onlineStationProps())
        compare(findChild(tile, "tileCo2Value").color, Theme.textHi)
        compare(tile.border.color, Theme.stroke)
    }

    function ventilationTile(overrides) {
        return createTemporaryObject(tileComponent, testCase, Object.assign(onlineStationProps(), {
            co2Ppm: 1530,
            ventilationNeeded: true,
            ventilationMinutes: 25,
        }, overrides || {}))
    }

    function trendTile(trend, online = true) {
        return createTemporaryObject(tileComponent, testCase,
                                     Object.assign(onlineStationProps(), {co2Trend: trend, online: online}))
    }

    function test_co2TrendArrows() {
        const rising = findChild(trendTile("rising"), "tileCo2Trend")
        compare(rising.visible, true)
        compare(rising.text, "↑")
        compare(rising.color, Theme.warn)

        const falling = findChild(trendTile("falling"), "tileCo2Trend")
        compare(falling.text, "↓")
        compare(falling.color, Theme.good)

        const steady = findChild(trendTile("steady"), "tileCo2Trend")
        compare(steady.text, "→")
        compare(steady.color, Theme.textLow)
    }

    function test_noTrendArrowWhenUnknown() {
        compare(findChild(trendTile(""), "tileCo2Trend").visible, false)
    }

    function test_offlineTileShowsNoTrendArrow() {
        compare(findChild(trendTile("rising", false), "tileCo2Trend").visible, false)
    }

    function test_ventilationStripSaysWhenCo2IsFalling() {
        // After opening a window: shows that it's working.
        const tile = ventilationTile({co2Trend: "falling"})
        compare(findChild(tile, "tileVentilationDetail").text, "Falling · high for 25 min")
    }

    function humidTile(overrides) {
        return createTemporaryObject(tileComponent, testCase, Object.assign(onlineStationProps(), {
            humidityPct: 65,
            humidityAdvice: "dries",
            indoorAbsoluteHumidity: 11.94,
            outdoorAbsoluteHumidity: 5.33,
        }, overrides || {}))
    }

    function test_humidRoomWithDrierOutdoorAirAdvisesVentilating() {
        const tile = humidTile()
        compare(findChild(tile, "tileVentilationStrip").visible, true)
        compare(findChild(tile, "tileVentilationTitle").text, "Ventilate to dry")
        compare(findChild(tile, "tileVentilationTitle").color, Theme.warn)
        compare(findChild(tile, "tileVentilationDetail").text, "5.3 g/m³ out, 11.9 g/m³ in")
    }

    function test_humidOutdoorAirSaysVentilatingWontHelp() {
        const tile = humidTile({humidityAdvice: "humidOutside", outdoorAbsoluteHumidity: 19.05})
        compare(findChild(tile, "tileVentilationStrip").visible, true)
        compare(findChild(tile, "tileVentilationTitle").text, "Outside air is humid")
        compare(findChild(tile, "tileVentilationTitle").color, Theme.textMid)
        compare(findChild(tile, "tileVentilationDetail").text, "19.1 g/m³ out, 11.9 g/m³ in")
    }

    function test_co2ReminderTakesPriorityOverHumidityAdvice() {
        const tile = humidTile({co2Ppm: 1530, ventilationNeeded: true, ventilationMinutes: 25})
        compare(findChild(tile, "tileVentilationTitle").text, "Open a window")
        compare(findChild(tile, "tileVentilationDetail").text, "CO₂ high for 25 min")
    }

    function test_offlineTileShowsNoHumidityAdvice() {
        compare(findChild(humidTile({online: false}), "tileVentilationStrip").visible, false)
    }

    function test_noVentilationStripByDefault() {
        const tile = createTemporaryObject(tileComponent, testCase, onlineStationProps())
        compare(findChild(tile, "tileVentilationStrip").visible, false)
    }

    function test_ventilationStripRemindsToOpenAWindow() {
        const tile = ventilationTile()
        compare(findChild(tile, "tileVentilationStrip").visible, true)
        compare(findChild(tile, "tileVentilationTitle").text, "Open a window")
        compare(findChild(tile, "tileVentilationTitle").color, Theme.warn)
        compare(findChild(tile, "tileVentilationDetail").text, "CO₂ high for 25 min")
    }

    function test_offlineTileNeverShowsVentilationStrip() {
        // Whatever the (stale) value and whatever the data source says.
        for (const ppm of [1530, 2140]) {
            const tile = ventilationTile({online: false, co2Ppm: ppm, ventilationUrgent: ppm >= 2000})
            compare(findChild(tile, "tileVentilationStrip").visible, false)
        }
    }

    function test_urgentVentilationStripIsRed() {
        const tile = ventilationTile({co2Ppm: 2140, ventilationUrgent: true})
        compare(findChild(tile, "tileVentilationTitle").text, "Open a window now")
        compare(findChild(tile, "tileVentilationTitle").color, Theme.bad)
    }

    function test_ventilationDurationFormatting() {
        compare(findChild(ventilationTile({ventilationMinutes: 0}), "tileVentilationDetail").text,
                "CO₂ high for <1 min")
        compare(findChild(ventilationTile({ventilationMinutes: 60}), "tileVentilationDetail").text,
                "CO₂ high for 1 h")
        compare(findChild(ventilationTile({ventilationMinutes: 130}), "tileVentilationDetail").text,
                "CO₂ high for 2 h 10 min")
    }

    function test_tappingTileEmitsClicked() {
        const tile = createTemporaryObject(tileComponent, testCase, onlineStationProps())
        const spy = signalSpy.createObject(testCase, {target: tile, signalName: "clicked"})
        mouseClick(tile)
        compare(spy.count, 1)
    }

    function test_longPressEmitsLongPressedButNotClicked() {
        const tile = createTemporaryObject(tileComponent, testCase, onlineStationProps())
        const longPressSpy = signalSpy.createObject(testCase, {target: tile, signalName: "longPressed"})
        const clickSpy = signalSpy.createObject(testCase, {target: tile, signalName: "clicked"})

        mousePress(tile)
        longPressSpy.wait(3000)
        mouseRelease(tile)

        compare(longPressSpy.count, 1)
        compare(clickSpy.count, 0)
    }

    Component {
        id: signalSpy
        SignalSpy {
        }
    }
}
