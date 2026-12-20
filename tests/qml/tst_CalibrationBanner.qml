import QtQuick
import QtTest
import Airlog.Dashboard

TestCase {
    id: testCase
    name: "CalibrationBanner"
    when: windowShown
    visible: true
    width: 1024
    height: 600

    Component {
        id: bannerComponent
        CalibrationBanner {
            width: 800
        }
    }

    Component {
        id: signalSpy
        SignalSpy {
        }
    }

    function banner(state, extra) {
        const props = {state: state, stationName: "Bedroom", targetCo2Ppm: 425, correctionPpm: -50}
        for (const key in extra) props[key] = extra[key]
        return createTemporaryObject(bannerComponent, testCase, props)
    }

    function message(b) {
        return findChild(b, "calibrationBannerMessage").text
    }

    function test_hiddenWhenIdle() {
        compare(banner("idle").visible, false)
    }

    function test_waitingTellsUserToKeepNodeInFreshAir() {
        const b = banner("waiting")
        compare(b.visible, true)
        verify(message(b).indexOf("Bedroom") !== -1)
        verify(message(b).indexOf("fresh air") !== -1)
        compare(findChild(b, "calibrationBannerOk").visible, false)
    }

    function test_successTellsUserToTakeNodeBack() {
        const b = banner("succeeded")
        compare(b.visible, true)
        verify(message(b).indexOf("Bedroom") !== -1)
        verify(message(b).indexOf("take the node back") !== -1)
        verify(message(b).indexOf("-50 ppm") !== -1)
        compare(findChild(b, "calibrationBannerOk").visible, true)
    }

    function test_failureAsksToRetry() {
        const b = banner("failed")
        verify(message(b).indexOf("failed") !== -1)
        verify(message(b).indexOf("take the node back") === -1)
    }

    function test_timeoutHintsNodeMightBeOffline() {
        const b = banner("timedOut")
        verify(message(b).indexOf("No answer") !== -1)
    }

    function test_sendFailureHintsMqttIsOffline() {
        const b = banner("sendFailed")
        verify(message(b).indexOf("MQTT") !== -1)
    }

    function test_okEmitsDismissed() {
        const b = banner("succeeded")
        const spy = signalSpy.createObject(testCase, {target: b, signalName: "dismissed"})
        mouseClick(findChild(b, "calibrationBannerOk"))
        compare(spy.count, 1)
    }
}
