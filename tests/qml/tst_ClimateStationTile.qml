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

    function test_elevatedCo2FlagsWarnState() {
        const props = onlineStationProps()
        props.co2Ppm = 1180
        const tile = createTemporaryObject(tileComponent, testCase, props)
        compare(findChild(tile, "tileCo2Value").color, Theme.warn)
        compare(tile.border.color, Theme.co2WarnBorder)
    }

    function test_normalCo2StaysNeutral() {
        const tile = createTemporaryObject(tileComponent, testCase, onlineStationProps())
        compare(findChild(tile, "tileCo2Value").color, Theme.textHi)
        compare(tile.border.color, Theme.stroke)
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
