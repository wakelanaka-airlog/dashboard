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
