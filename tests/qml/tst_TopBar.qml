import QtQuick
import QtTest
import Airlog.Dashboard

TestCase {
    id: testCase
    name: "TopBar"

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

    function test_mqttOnlineShowsLinkedPill() {
        const bar = createTemporaryObject(topBarComponent, testCase, {mqttOnline: true})
        compare(findChild(bar, "statusPillLabel").text, "MQTT LINKED")
        compare(findChild(bar, "statusPillDot").color, Theme.good)
    }

    function test_mqttOfflineShowsOfflinePill() {
        const bar = createTemporaryObject(topBarComponent, testCase, {mqttOnline: false})
        compare(findChild(bar, "statusPillLabel").text, "MQTT OFFLINE")
        compare(findChild(bar, "statusPillDot").color, Theme.bad)
    }

    function test_showsFormattedDateAndTime() {
        const bar = createTemporaryObject(topBarComponent, testCase, {
            currentTime: new Date(2026, 7, 6, 14, 32)
        })
        compare(findChild(bar, "topBarDate").text, "THU 06 AUG")
        compare(findChild(bar, "topBarTime").text, "14:32")
    }
}
