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
                name: "Greenhouse"; location: "NODE-01"; temperatureC: 22.4; co2Ppm: 612; humidityPct: 58; online: true; lastSeenText: "4s ago"; ventilationNeeded: false; ventilationUrgent: false; ventilationMinutes: 0; co2Trend: ""; humidityAdvice: ""; indoorAbsoluteHumidity: 0; outdoorAbsoluteHumidity: 0
            }
            ListElement {
                name: "Nursery"; location: "NODE-02"; temperatureC: 24.1; co2Ppm: 1530; humidityPct: 62; online: true; lastSeenText: "2s ago"; ventilationNeeded: true; ventilationUrgent: false; ventilationMinutes: 25; co2Trend: "falling"; humidityAdvice: ""; indoorAbsoluteHumidity: 0; outdoorAbsoluteHumidity: 0
            }
            ListElement {
                name: "Outdoor"; location: "NODE-03"; temperatureC: 17.8; co2Ppm: 420; humidityPct: 71; online: false; lastSeenText: "14m ago"; ventilationNeeded: false; ventilationUrgent: false; ventilationMinutes: 0; co2Trend: ""; humidityAdvice: ""; indoorAbsoluteHumidity: 0; outdoorAbsoluteHumidity: 0
            }
        }
    }

    // Tiles get their width from the list, which positions them one frame
    // after creating them: touch tests must aim at the laid-out tile.
    function laidOutTile(page, index) {
        const list = findChild(page, "climateStationsList")
        tryVerify(() => list.itemAtIndex(index) !== null && list.itemAtIndex(index).width > 0
                  && list.contentWidth >= list.width - 1)
        return list.itemAtIndex(index)
    }

    function test_rendersOneTilePerStation() {
        const stations = createTemporaryObject(stationsFixture, testCase)
        const page = createTemporaryObject(pageComponent, testCase, {stationsModel: stations, onlineCount: 2})

        const listView = findChild(page, "climateStationsList")
        verify(listView !== null)
        compare(listView.count, 3)
    }

    function test_threeTilesShareTheFullRowEqually() {
        // The home has three stations: they fill the 1280 px screen's row
        // instead of sizing to their content (ragged right edge).
        const stations = createTemporaryObject(stationsFixture, testCase)
        const page = createTemporaryObject(pageComponent, testCase,
                                           {stationsModel: stations, onlineCount: 2, width: 1280, height: 720})
        const list = findChild(page, "climateStationsList")
        tryVerify(() => list.itemAtIndex(2) !== null)

        const expected = (list.width - 2 * list.spacing) / 3
        for (let i = 0; i < 3; ++i)
            fuzzyCompare(list.itemAtIndex(i).width, expected, 0.5)
        // The list positions its tiles one frame after creating them.
        tryVerify(() => Math.abs(list.contentWidth - list.width) < 1)
        compare(findChild(page, "climateStationsScrollFade").visible, false)
    }

    function test_widestValuesFitTheTile() {
        // Tiles no longer grow with their content: the widest realistic
        // values must fit a third of the 1280 px screen.
        const stations = createTemporaryObject(stationsFixture, testCase)
        stations.setProperty(1, "temperatureC", 35.5)
        stations.setProperty(1, "co2Ppm", 4999)
        stations.setProperty(1, "humidityPct", 100)
        stations.setProperty(1, "co2Trend", "rising")
        const page = createTemporaryObject(pageComponent, testCase,
                                           {stationsModel: stations, onlineCount: 2, width: 1280, height: 720})
        const tile = laidOutTile(page, 1)
        const humidity = findChild(tile, "tileHumidityUnit")
        const rightEdge = humidity.mapToItem(tile, humidity.width, 0).x
        // + 1: the tile is a fractional 394.67 px; layouts round to whole pixels.
        verify(rightEdge <= tile.width - 24 + 1, "humidity unit ends at " + rightEdge + " of " + tile.width)
        verify(!findChild(tile, "tileStationName").truncated)
    }

    function test_aFourthStationScrollsWithAFadeHint() {
        const stations = createTemporaryObject(stationsFixture, testCase)
        stations.append({name: "Kitchen", location: "NODE-04", temperatureC: 21, co2Ppm: 700, humidityPct: 50,
                         online: true, lastSeenText: "1s ago", ventilationNeeded: false, ventilationUrgent: false,
                         ventilationMinutes: 0, co2Trend: "", humidityAdvice: "", indoorAbsoluteHumidity: 0,
                         outdoorAbsoluteHumidity: 0})
        const page = createTemporaryObject(pageComponent, testCase,
                                           {stationsModel: stations, onlineCount: 4, width: 1280, height: 720})
        const list = findChild(page, "climateStationsList")
        tryVerify(() => list.itemAtIndex(0) !== null)

        fuzzyCompare(list.itemAtIndex(0).width, (list.width - 2 * list.spacing) / 3, 0.5)
        tryVerify(() => list.contentWidth > list.width + 1)
        compare(findChild(page, "climateStationsScrollFade").visible, true)
    }

    function test_tilesShowVentilationReminderFromModel() {
        const stations = createTemporaryObject(stationsFixture, testCase)
        const page = createTemporaryObject(pageComponent, testCase,
                                           {stationsModel: stations, onlineCount: 2, width: 1024, height: 600})
        const list = findChild(page, "climateStationsList")
        tryVerify(() => list.itemAtIndex(1) !== null)

        compare(findChild(list.itemAtIndex(0), "tileVentilationStrip").visible, false)
        compare(findChild(list.itemAtIndex(1), "tileVentilationStrip").visible, true)
        compare(findChild(list.itemAtIndex(1), "tileVentilationDetail").text, "Falling · high for 25 min")
    }

    function test_tilesShowCo2TrendFromModel() {
        const stations = createTemporaryObject(stationsFixture, testCase)
        const page = createTemporaryObject(pageComponent, testCase,
                                           {stationsModel: stations, onlineCount: 2, width: 1024, height: 600})
        const list = findChild(page, "climateStationsList")
        tryVerify(() => list.itemAtIndex(1) !== null)

        compare(findChild(list.itemAtIndex(0), "tileCo2Trend").visible, false)
        compare(findChild(list.itemAtIndex(1), "tileCo2Trend").text, "↓")
    }

    function test_tilesAreTallEnoughForTheVentilationStrip() {
        // Otherwise the strip pushes the status row into the tile's margin.
        const stations = createTemporaryObject(stationsFixture, testCase)
        const page = createTemporaryObject(pageComponent, testCase,
                                           {stationsModel: stations, onlineCount: 2, width: 1024, height: 600})
        const list = findChild(page, "climateStationsList")
        tryVerify(() => list.itemAtIndex(1) !== null)
        const tileWithStrip = list.itemAtIndex(1)

        verify(tileWithStrip.implicitHeight <= list.height,
               "tile needs " + tileWithStrip.implicitHeight + " px, list is " + list.height + " px")
    }

    function test_sectionHeaderShowsOnlineCount() {
        const stations = createTemporaryObject(stationsFixture, testCase)
        const page = createTemporaryObject(pageComponent, testCase, {stationsModel: stations, onlineCount: 2})

        compare(findChild(page, "climateSectionTitle").text, "Climate Stations")
        compare(findChild(page, "climateSectionOnlineCount").text, "2 online")
    }

    function test_forwardsMqttStatusToTopBar() {
        const page = createTemporaryObject(pageComponent, testCase, {mqttOnline: false})
        compare(findChild(findChild(page, "topBarMqttPill"), "statusPillLabel").text, "MQTT OFFLINE")
    }

    function test_forwardsOutdoorWeatherToTopBar() {
        const page = createTemporaryObject(pageComponent, testCase, {
            outdoorAvailable: true, outdoorTemperatureC: 4.2, outdoorHumidityPct: 81, outdoorWeatherIcon: "x",
        })
        compare(findChild(page, "topBarOutdoor").visible, true)
        compare(findChild(page, "topBarOutdoorValues").text, "4.2 °C · 81 %")
    }

    function test_creditsOpenMeteoWhileShowingOutdoorWeather() {
        // Open-Meteo's data is CC BY 4.0: attribution is required where shown.
        const page = createTemporaryObject(pageComponent, testCase, {outdoorAvailable: true, width: 1280, height: 720})
        const credit = findChild(page, "outdoorAttribution")
        compare(credit.visible, true)
        compare(credit.text, "Weather data: Open-Meteo.com (CC BY 4.0)")
    }

    function test_noAttributionWithoutOutdoorWeather() {
        const page = createTemporaryObject(pageComponent, testCase, {outdoorAvailable: false})
        compare(findChild(page, "outdoorAttribution").visible, false)
    }

    function test_tilesShowHumidityAdviceFromModel() {
        const stations = createTemporaryObject(stationsFixture, testCase)
        stations.setProperty(0, "humidityAdvice", "dries")
        stations.setProperty(0, "indoorAbsoluteHumidity", 11.9)
        stations.setProperty(0, "outdoorAbsoluteHumidity", 5.3)
        const page = createTemporaryObject(pageComponent, testCase,
                                           {stationsModel: stations, onlineCount: 2, width: 1024, height: 600})
        const list = findChild(page, "climateStationsList")
        tryVerify(() => list.itemAtIndex(0) !== null)

        compare(findChild(list.itemAtIndex(0), "tileVentilationTitle").text, "Ventilate to dry")
    }

    function test_stripTextsFitTheTile_data() {
        return [
            {tag: "urgent CO2", ventilationNeeded: true, ventilationUrgent: true, ventilationMinutes: 610,
             co2Trend: "falling", humidityAdvice: ""},
            {tag: "dries", ventilationNeeded: false, humidityAdvice: "dries",
             indoorAbsoluteHumidity: 22.2, outdoorAbsoluteHumidity: 11.1},
            {tag: "humid outside", ventilationNeeded: false, humidityAdvice: "humidOutside",
             indoorAbsoluteHumidity: 22.2, outdoorAbsoluteHumidity: 25.5},
        ]
    }

    function test_stripTextsFitTheTile(data) {
        // Widest realistic values in the narrowest tile on the real 1280 px screen.
        const stations = createTemporaryObject(stationsFixture, testCase)
        for (const key of Object.keys(data)) {
            if (key !== "tag")
                stations.setProperty(1, key, data[key])
        }
        stations.setProperty(1, "co2Ppm", 2140)
        const page = createTemporaryObject(pageComponent, testCase,
                                           {stationsModel: stations, onlineCount: 2, width: 1280, height: 720})
        const list = findChild(page, "climateStationsList")
        tryVerify(() => list.itemAtIndex(1) !== null)
        const tile = list.itemAtIndex(1)

        compare(findChild(tile, "tileVentilationStrip").visible, true)
        for (const name of ["tileVentilationTitle", "tileVentilationDetail"])
            verify(!findChild(tile, name).truncated, name + ": " + findChild(tile, name).text)
    }

    function test_forwardsRestApiStatusToTopBar() {
        const page = createTemporaryObject(pageComponent, testCase, {restApiOnline: false})
        compare(findChild(findChild(page, "topBarApiPill"), "statusPillLabel").text, "API OFFLINE")
    }

    function test_restApiOfflineShowsAgeOfTheValues() {
        const today = new Date()
        const lastSuccess = new Date(today.getFullYear(), today.getMonth(), today.getDate(), 0, 5)
        const page = createTemporaryObject(pageComponent, testCase,
                                           {restApiOnline: false, restApiLastSuccessMs: lastSuccess.getTime()})
        const note = findChild(page, "climateSectionStaleNote")
        compare(note.visible, true)
        compare(note.text, "Values from 00:05")
        compare(note.color, Theme.warn)
    }

    function test_staleNoteShowsTheDateForOlderValues() {
        const page = createTemporaryObject(pageComponent, testCase, {
            restApiOnline: false, restApiLastSuccessMs: new Date(2026, 2, 12, 14, 5).getTime(),
        })
        compare(findChild(page, "climateSectionStaleNote").text, "Values from 12.03. 14:05")
    }

    function test_noStaleNoteWhileRestApiIsOnline() {
        const page = createTemporaryObject(pageComponent, testCase,
                                           {restApiOnline: true, restApiLastSuccessMs: Date.now()})
        compare(findChild(page, "climateSectionStaleNote").visible, false)
    }

    function test_noStaleNoteWithoutAnyValues() {
        const page = createTemporaryObject(pageComponent, testCase, {restApiOnline: false, restApiLastSuccessMs: 0})
        compare(findChild(page, "climateSectionStaleNote").visible, false)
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

    function test_calibrationDialogShowsThatStationsLastCalibration() {
        const stations = createTemporaryObject(stationsFixture, testCase)
        const last = {timestampMs: new Date(2026, 2, 12, 14, 5).getTime(), success: true, targetCo2Ppm: 425,
                      correctionPpm: 35}
        const page = createTemporaryObject(pageComponent, testCase, {
            stationsModel: stations, onlineCount: 2,
            lastCalibrationFor: room => room === "NODE-02" ? last : ({}),
        })
        const listView = findChild(page, "climateStationsList")
        tryVerify(() => listView.itemAtIndex(1) !== null)

        listView.itemAtIndex(1).longPressed()

        compare(findChild(page, "calibrationDialog").lastCalibration, last)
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
        const tile = laidOutTile(page, 0)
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
        const tile = laidOutTile(page, 0)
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
        const tile = laidOutTile(page, 0)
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
                name: "Bedroom"; location: "bedroom"; temperatureC: 21.0; co2Ppm: 700; humidityPct: 45; online: false; lastSeenText: "3m ago"; ventilationNeeded: false; ventilationUrgent: false; ventilationMinutes: 0; co2Trend: ""; humidityAdvice: ""; indoorAbsoluteHumidity: 0; outdoorAbsoluteHumidity: 0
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
