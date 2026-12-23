import QtQuick
import QtTest
import Airlog.Dashboard

TestCase {
    id: testCase
    name: "CalibrationDialog"
    when: windowShown
    visible: true
    width: 1024
    height: 600

    Component {
        id: dialogComponent
        CalibrationDialog {
            anchors.fill: parent
        }
    }

    Component {
        id: signalSpy
        SignalSpy {
        }
    }

    function openDialog() {
        const dialog = createTemporaryObject(dialogComponent, testCase)
        dialog.open("bedroom", "Bedroom")
        return dialog
    }

    function test_hiddenUntilOpened() {
        const dialog = createTemporaryObject(dialogComponent, testCase)
        compare(dialog.visible, false)
    }

    function test_openShowsStationAndDefaultTarget() {
        const dialog = openDialog()
        compare(dialog.visible, true)
        verify(findChild(dialog, "calibrationDialogTitle").text.indexOf("Bedroom") !== -1)
        compare(dialog.targetCo2Ppm, 425)
        compare(findChild(dialog, "calibrationDialogTarget").text, "425")
    }

    function test_showsLastSuccessfulCalibration() {
        const dialog = createTemporaryObject(dialogComponent, testCase)
        const time = new Date(2026, 2, 12, 14, 5)
        dialog.open("bedroom", "Bedroom", true,
                    {timestampMs: time.getTime(), success: true, targetCo2Ppm: 430, correctionPpm: 35})
        compare(findChild(dialog, "calibrationDialogLastCalibration").text,
                "Last calibrated 12.03.2026 14:05 to 430 ppm (correction +35 ppm)")
    }

    function test_showsNegativeCorrectionWithItsSign() {
        const dialog = createTemporaryObject(dialogComponent, testCase)
        dialog.open("bedroom", "Bedroom", true,
                    {timestampMs: new Date(2026, 2, 12, 14, 5).getTime(), success: true, targetCo2Ppm: 425,
                     correctionPpm: -12})
        verify(findChild(dialog, "calibrationDialogLastCalibration").text.endsWith("(correction -12 ppm)"))
    }

    function test_showsLastFailedCalibration() {
        const dialog = createTemporaryObject(dialogComponent, testCase)
        dialog.open("bedroom", "Bedroom", true,
                    {timestampMs: new Date(2026, 2, 12, 14, 5).getTime(), success: false, targetCo2Ppm: 425,
                     correctionPpm: 0})
        compare(findChild(dialog, "calibrationDialogLastCalibration").text,
                "Last calibration on 12.03.2026 14:05 failed")
    }

    function test_showsWhenNoCalibrationIsKnown() {
        const dialog = openDialog()
        compare(findChild(dialog, "calibrationDialogLastCalibration").text, "No calibration recorded yet")
    }

    function test_explainsFreshAirPrecondition() {
        const dialog = openDialog()
        verify(findChild(dialog, "calibrationDialogInstructions").text.indexOf("fresh air") !== -1)
    }

    function test_plusAndMinusAdjustTargetInSteps() {
        const dialog = openDialog()
        mouseClick(findChild(dialog, "calibrationDialogPlus"))
        compare(dialog.targetCo2Ppm, 430)
        mouseClick(findChild(dialog, "calibrationDialogMinus"))
        mouseClick(findChild(dialog, "calibrationDialogMinus"))
        compare(dialog.targetCo2Ppm, 420)
    }

    function test_targetIsClampedToAllowedRange() {
        const dialog = openDialog()
        dialog.targetCo2Ppm = 400
        mouseClick(findChild(dialog, "calibrationDialogMinus"))
        compare(dialog.targetCo2Ppm, 400)
        dialog.targetCo2Ppm = 5000
        mouseClick(findChild(dialog, "calibrationDialogPlus"))
        compare(dialog.targetCo2Ppm, 5000)
    }

    function test_reopeningResetsTargetToDefault() {
        const dialog = openDialog()
        mouseClick(findChild(dialog, "calibrationDialogPlus"))
        dialog.open("bedroom", "Bedroom")
        compare(dialog.targetCo2Ppm, 425)
    }

    function test_openForOfflineNodeExplainsAndDisablesStart() {
        const dialog = createTemporaryObject(dialogComponent, testCase)
        dialog.open("bedroom", "Bedroom", false)
        const spy = signalSpy.createObject(testCase, {target: dialog, signalName: "accepted"})

        verify(findChild(dialog, "calibrationDialogInstructions").text.indexOf("offline") !== -1)
        compare(findChild(dialog, "calibrationDialogStart").enabled, false)
        mouseClick(findChild(dialog, "calibrationDialogStart"))

        compare(spy.count, 0)
        compare(dialog.visible, true)
    }

    function test_openWithoutOnlineArgumentAssumesOnline() {
        const dialog = openDialog()
        compare(dialog.online, true)
        compare(findChild(dialog, "calibrationDialogStart").enabled, true)
    }

    function test_startEmitsAcceptedAndCloses() {
        const dialog = openDialog()
        const spy = signalSpy.createObject(testCase, {target: dialog, signalName: "accepted"})
        mouseClick(findChild(dialog, "calibrationDialogStart"))
        compare(spy.count, 1)
        compare(spy.signalArguments[0][0], "bedroom")
        compare(spy.signalArguments[0][1], 425)
        compare(dialog.visible, false)
    }

    function test_cancelClosesWithoutAccepting() {
        const dialog = openDialog()
        const spy = signalSpy.createObject(testCase, {target: dialog, signalName: "accepted"})
        mouseClick(findChild(dialog, "calibrationDialogCancel"))
        compare(spy.count, 0)
        compare(dialog.visible, false)
    }
}
