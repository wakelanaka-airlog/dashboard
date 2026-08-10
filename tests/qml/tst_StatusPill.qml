import QtQuick
import QtTest
import Airlog.Dashboard

TestCase {
    id: testCase
    name: "StatusPill"

    Component {
        id: pillComponent
        StatusPill {
        }
    }

    function test_showsLabelText() {
        const pill = createTemporaryObject(pillComponent, testCase, {label: "MQTT LINKED"})
        verify(pill !== null)
        const label = findChild(pill, "statusPillLabel")
        verify(label !== null)
        compare(label.text, "MQTT LINKED")
    }

    function test_goodStateUsesGoodDotColor() {
        const pill = createTemporaryObject(pillComponent, testCase, {label: "Online", good: true})
        const dot = findChild(pill, "statusPillDot")
        verify(dot !== null)
        compare(dot.color, Theme.good)
    }

    function test_badStateUsesBadDotColor() {
        const pill = createTemporaryObject(pillComponent, testCase, {label: "Offline", good: false})
        const dot = findChild(pill, "statusPillDot")
        compare(dot.color, Theme.bad)
    }
}
