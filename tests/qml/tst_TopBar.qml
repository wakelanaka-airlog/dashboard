import QtQuick
import QtTest
import Airlog.Dashboard

TestCase {
    id: testCase
    name: "TopBar"
    // `visible` checks need a shown window (TestCase.visible defaults to false).
    when: windowShown
    visible: true
    width: 1280
    height: 100

    Component {
        id: topBarComponent
        TopBar {
        }
    }

    function test_showsBrandText() {
        const bar = createTemporaryObject(topBarComponent, testCase, {})
        compare(findChild(bar, "topBarBrandPrimary").text, "Airlog")
        compare(findChild(bar, "topBarBrandSecondary").text, "Monitor")
    }

    function pill(bar, name) {
        return findChild(bar, name)
    }

    function test_mqttOnlineShowsLinkedPill() {
        const bar = createTemporaryObject(topBarComponent, testCase, {mqttOnline: true})
        compare(findChild(pill(bar, "topBarMqttPill"), "statusPillLabel").text, "MQTT LINKED")
        compare(findChild(pill(bar, "topBarMqttPill"), "statusPillDot").color, Theme.good)
    }

    function test_mqttOfflineShowsOfflinePill() {
        const bar = createTemporaryObject(topBarComponent, testCase, {mqttOnline: false})
        compare(findChild(pill(bar, "topBarMqttPill"), "statusPillLabel").text, "MQTT OFFLINE")
        compare(findChild(pill(bar, "topBarMqttPill"), "statusPillDot").color, Theme.bad)
    }

    function test_restApiOnlineShowsLinkedPill() {
        const bar = createTemporaryObject(topBarComponent, testCase, {restApiOnline: true})
        compare(findChild(pill(bar, "topBarApiPill"), "statusPillLabel").text, "API LINKED")
        compare(findChild(pill(bar, "topBarApiPill"), "statusPillDot").color, Theme.good)
    }

    function test_restApiOfflineShowsOfflinePill() {
        const bar = createTemporaryObject(topBarComponent, testCase, {restApiOnline: false})
        compare(findChild(pill(bar, "topBarApiPill"), "statusPillLabel").text, "API OFFLINE")
        compare(findChild(pill(bar, "topBarApiPill"), "statusPillDot").color, Theme.bad)
    }

    function test_showsOutdoorWeather() {
        const bar = createTemporaryObject(topBarComponent, testCase, {
            outdoorAvailable: true, outdoorTemperatureC: 4.25, outdoorHumidityPct: 81.4,
            outdoorWeatherIcon: "\u{F0590}",
        })
        compare(findChild(bar, "topBarOutdoor").visible, true)
        compare(findChild(bar, "topBarOutdoorIcon").text, "\u{F0590}")
        compare(findChild(bar, "topBarOutdoorValues").text, "4.3 °C · 81 %")
    }

    function test_showsNegativeOutdoorTemperature() {
        const bar = createTemporaryObject(topBarComponent, testCase, {
            outdoorAvailable: true, outdoorTemperatureC: -3.5, outdoorHumidityPct: 92,
        })
        compare(findChild(bar, "topBarOutdoorValues").text, "-3.5 °C · 92 %")
    }

    function test_hidesOutdoorWeatherWhenUnavailable() {
        const bar = createTemporaryObject(topBarComponent, testCase, {outdoorAvailable: false})
        compare(findChild(bar, "topBarOutdoor").visible, false)
    }

    function test_showsFormattedDateAndTime() {
        const bar = createTemporaryObject(topBarComponent, testCase, {
            currentTime: new Date(2026, 7, 6, 14, 32)
        })
        compare(findChild(bar, "topBarDate").text, "THU 06 AUG")
        compare(findChild(bar, "topBarTime").text, "14:32")
    }
}
