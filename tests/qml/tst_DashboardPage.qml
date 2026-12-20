import QtQuick
import QtTest
import Airlog.Dashboard

TestCase {
    id: testCase
    name: "DashboardPage"
    when: windowShown
    visible: true
    width: 1024
    height: 600

    Component {
        id: pageComponent
        DashboardPage {
        }
    }

    Component {
        id: stationsFixture
        ListModel {
            ListElement {
                name: "Greenhouse"; location: "NODE-01"; temperatureC: 22.4; co2Ppm: 612; humidityPct: 58; online: true; lastSeenText: "4s ago"
            }
            ListElement {
                name: "Nursery"; location: "NODE-02"; temperatureC: 24.1; co2Ppm: 1180; humidityPct: 62; online: true; lastSeenText: "2s ago"
            }
            ListElement {
                name: "Outdoor"; location: "NODE-03"; temperatureC: 17.8; co2Ppm: 420; humidityPct: 71; online: false; lastSeenText: "14m ago"
            }
        }
    }

    function test_rendersOneTilePerStation() {
        const stations = createTemporaryObject(stationsFixture, testCase)
        const page = createTemporaryObject(pageComponent, testCase, {stationsModel: stations, onlineCount: 2})

        const listView = findChild(page, "climateStationsList")
        verify(listView !== null)
        compare(listView.count, 3)
    }

    function test_sectionHeaderShowsOnlineCount() {
        const stations = createTemporaryObject(stationsFixture, testCase)
        const page = createTemporaryObject(pageComponent, testCase, {stationsModel: stations, onlineCount: 2})

        compare(findChild(page, "climateSectionTitle").text, "Climate Stations")
        compare(findChild(page, "climateSectionOnlineCount").text, "2 online")
    }

    function test_forwardsMqttStatusToTopBar() {
        const page = createTemporaryObject(pageComponent, testCase, {mqttOnline: false})
        compare(findChild(page, "statusPillLabel").text, "MQTT OFFLINE")
    }

    function test_tappingTileForwardsStationSelected() {
        const stations = createTemporaryObject(stationsFixture, testCase)
        const page = createTemporaryObject(pageComponent, testCase, {stationsModel: stations, onlineCount: 2})
        const listView = findChild(page, "climateStationsList")
        const spy = signalSpy.createObject(testCase, {target: page, signalName: "stationSelected"})

        const tile = listView.itemAtIndex(0)
        verify(tile !== null)
        mouseClick(tile)

        compare(spy.count, 1)
        compare(spy.signalArguments[0][0], "NODE-01")
    }

    function test_longPressingTileOpensCalibrationDialogForThatStation() {
        const stations = createTemporaryObject(stationsFixture, testCase)
        const page = createTemporaryObject(pageComponent, testCase, {stationsModel: stations, onlineCount: 2})
        const listView = findChild(page, "climateStationsList")
        const dialog = findChild(page, "calibrationDialog")
        compare(dialog.visible, false)

        const tile = listView.itemAtIndex(0)
        tile.longPressed()

        compare(dialog.visible, true)
        compare(dialog.stationName, "Greenhouse")
        compare(dialog.room, "NODE-01")
    }

    function test_startingCalibrationForwardsRoomAndTarget() {
        const stations = createTemporaryObject(stationsFixture, testCase)
        // Sized like StackView sizes it in the app - the dialog fills the page.
        const page = createTemporaryObject(pageComponent, testCase,
                                           {stationsModel: stations, onlineCount: 2, width: 1024, height: 600})
        const spy = signalSpy.createObject(testCase, {target: page, signalName: "calibrationRequested"})
        const listView = findChild(page, "climateStationsList")
        listView.itemAtIndex(0).longPressed()
        const dialog = findChild(page, "calibrationDialog")

        mouseClick(findChild(dialog, "calibrationDialogPlus"))
        mouseClick(findChild(dialog, "calibrationDialogStart"))

        compare(spy.count, 1)
        compare(spy.signalArguments[0][0], "NODE-01")
        compare(spy.signalArguments[0][1], 430)
        compare(dialog.visible, false)
    }

    function test_touchLongPressOnTileOpensCalibrationDialog() {
        const stations = createTemporaryObject(stationsFixture, testCase)
        const page = createTemporaryObject(pageComponent, testCase,
                                           {stationsModel: stations, onlineCount: 2, width: 1024, height: 600})
        const tile = findChild(page, "climateStationsList").itemAtIndex(0)
        const dialog = findChild(page, "calibrationDialog")

        const touch = touchEvent(tile)
        touch.press(0, tile, tile.width / 2, tile.height / 2).commit()
        wait(1500)
        touch.release(0, tile, tile.width / 2, tile.height / 2).commit()

        compare(dialog.visible, true)
    }

    function test_touchLongPressWithFingerJitterOpensCalibrationDialog() {
        // A resting finger is never perfectly still - ~15 px of drift during
        // the hold (more than Qt's 10 px default drag threshold) must not turn
        // the long press into a list flick. See app/TouchInput.h.
        const stations = createTemporaryObject(stationsFixture, testCase)
        const page = createTemporaryObject(pageComponent, testCase,
                                           {stationsModel: stations, onlineCount: 2, width: 1024, height: 600})
        const tile = findChild(page, "climateStationsList").itemAtIndex(0)
        const dialog = findChild(page, "calibrationDialog")
        const x = tile.width / 2
        const y = tile.height / 2

        const touch = touchEvent(tile)
        touch.press(0, tile, x, y).commit()
        for (let i = 0; i < 6; ++i) {
            wait(200)
            touch.move(0, tile, x + (i % 2 ? 15 : -15), y + (i % 2 ? -15 : 15)).commit()
        }
        wait(300)
        touch.release(0, tile, x, y).commit()

        compare(dialog.visible, true)
    }

    function test_swipeAcrossTileDoesNotOpenCalibrationDialog() {
        const stations = createTemporaryObject(stationsFixture, testCase)
        const page = createTemporaryObject(pageComponent, testCase,
                                           {stationsModel: stations, onlineCount: 2, width: 1024, height: 600})
        const tile = findChild(page, "climateStationsList").itemAtIndex(0)
        const dialog = findChild(page, "calibrationDialog")
        const x = tile.width / 2
        const y = tile.height / 2

        const touch = touchEvent(tile)
        touch.press(0, tile, x, y).commit()
        for (let i = 1; i <= 5; ++i) {
            wait(20)
            touch.move(0, tile, x - i * 30, y).commit()
        }
        wait(1200)
        touch.release(0, tile, x - 150, y).commit()

        compare(dialog.visible, false)
    }

    Component {
        id: offlineFirstFixture
        ListModel {
            ListElement {
                name: "Bedroom"; location: "bedroom"; temperatureC: 21.0; co2Ppm: 700; humidityPct: 45; online: false; lastSeenText: "3m ago"
            }
        }
    }

    function test_longPressingOfflineTileOpensDialogInOfflineMode() {
        const stations = createTemporaryObject(offlineFirstFixture, testCase)
        const page = createTemporaryObject(pageComponent, testCase,
                                           {stationsModel: stations, onlineCount: 0, width: 1024, height: 600})
        const dialog = findChild(page, "calibrationDialog")

        findChild(page, "climateStationsList").itemAtIndex(0).longPressed()

        compare(dialog.visible, true)
        compare(dialog.online, false)
    }

    Component {
        id: signalSpy
        SignalSpy {
        }
    }
}
