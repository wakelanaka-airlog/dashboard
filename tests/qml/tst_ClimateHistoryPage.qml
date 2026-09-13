import QtQuick
import QtTest
import Airlog.Dashboard

TestCase {
    id: testCase
    name: "ClimateHistoryPage"
    when: windowShown
    visible: true
    width: 1024
    height: 600

    Component {
        id: pageComponent
        ClimateHistoryPage {
        }
    }

    Component {
        id: controllerFixture
        QtObject {
            property string room: ""
            property int selectedRangeIndex: 0
            property int selectedMetricIndex: 0
            property var points: [
                {timestampMs: 1754737200000, temperatureC: 21.2, co2Ppm: 800, humidityPct: 50},
                {timestampMs: 1754740800000, temperatureC: 25.6, co2Ppm: 900, humidityPct: 55},
            ]
            property real minValue: 21.2
            property real maxValue: 25.6
            property real avgValue: 23.4
            property real axisMinMs: 1754719200000
            property real axisMaxMs: 1754740800000
            property int axisTickCount: 2

            function selectRange(index) {
                selectedRangeIndex = index
            }

            function selectMetric(index) {
                selectedMetricIndex = index
            }
        }
    }

    Component {
        id: stationsModelFixture
        QtObject {
            property var stations: ({})
            signal modelReset()

            function stationForLocation(location) {
                return stations[location] !== undefined ? stations[location] : {}
            }

            function setStation(location, station) {
                const updated = Object.assign({}, stations)
                updated[location] = station
                stations = updated
                modelReset()
            }
        }
    }

    Component {
        id: signalSpy
        SignalSpy {
        }
    }

    function stationProps(controller, overrides) {
        const stationsModel = createTemporaryObject(stationsModelFixture, testCase)
        stationsModel.setStation("NODE-02", Object.assign({
            name: "Nursery",
            location: "NODE-02",
            temperatureC: 24.1,
            co2Ppm: 1180,
            humidityPct: 62,
            online: true,
            lastSeenText: "12s ago",
        }, overrides || {}))

        return {
            location: "NODE-02",
            stationsModel: stationsModel,
            controller: controller,
        }
    }

    function test_showsHeaderInfo() {
        const page = createTemporaryObject(pageComponent, testCase, stationProps(null))
        compare(findChild(page, "historyTitle").text, "Nursery — NODE-02")
        compare(findChild(page, "historySubtitle").text, "Online · 12s ago")
        compare(findChild(page, "historyCurrentTemp").text, "24.1°C")
        compare(findChild(page, "historyCurrentCo2").text, "1180 ppm")
        compare(findChild(page, "historyCurrentHumidity").text, "62%")
    }

    function test_offlineHeaderShowsOfflineStatus() {
        const props = stationProps(null, {online: false, lastSeenText: "14m ago"})
        const page = createTemporaryObject(pageComponent, testCase, props)
        compare(findChild(page, "historySubtitle").text, "Offline · 14m ago")
    }

    function test_headerReflectsLiveModelUpdatesWithoutRecreatingThePage() {
        const props = stationProps(null)
        const page = createTemporaryObject(pageComponent, testCase, props)

        compare(findChild(page, "historySubtitle").text, "Online · 12s ago")
        compare(findChild(page, "historyCurrentTemp").text, "24.1°C")

        props.stationsModel.setStation("NODE-02", {
            name: "Nursery",
            location: "NODE-02",
            temperatureC: 25.0,
            co2Ppm: 900,
            humidityPct: 60,
            online: true,
            lastSeenText: "0s ago",
        })

        compare(findChild(page, "historySubtitle").text, "Online · 0s ago")
        compare(findChild(page, "historyCurrentTemp").text, "25.0°C")
    }

    function test_rangeBarShowsMockupLabelsAndActiveButton() {
        const controller = createTemporaryObject(controllerFixture, testCase)
        const page = createTemporaryObject(pageComponent, testCase, stationProps(controller))

        compare(findChild(page, "historyRangeButton0").active, true)
        compare(findChild(page, "historyRangeButton1").active, false)
        compare(findChild(page, "historyRangeButton2").active, false)
    }

    function test_tappingRangeButtonCallsControllerSelectRange() {
        const controller = createTemporaryObject(controllerFixture, testCase)
        const page = createTemporaryObject(pageComponent, testCase, stationProps(controller))

        const button = findChild(page, "historyRangeButton2")
        mouseClick(button)

        compare(controller.selectedRangeIndex, 2)
    }

    function test_metricTabsShowTemperatureActiveByDefault() {
        const controller = createTemporaryObject(controllerFixture, testCase)
        const page = createTemporaryObject(pageComponent, testCase, stationProps(controller))

        compare(findChild(page, "historyMetricTab0").active, true)
        compare(findChild(page, "historyMetricTab1").active, false)
        compare(findChild(page, "historyMetricTab2").active, false)
    }

    function test_tappingMetricTabCallsControllerSelectMetric() {
        const controller = createTemporaryObject(controllerFixture, testCase)
        const page = createTemporaryObject(pageComponent, testCase, stationProps(controller))

        const tab = findChild(page, "historyMetricTab1")
        mouseClick(tab)

        compare(controller.selectedMetricIndex, 1)
    }

    function test_tappingBackButtonEmitsBackRequested() {
        const page = createTemporaryObject(pageComponent, testCase, stationProps(null))
        const spy = signalSpy.createObject(testCase, {target: page, signalName: "backRequested"})

        mouseClick(findChild(page, "historyBackButton"))

        compare(spy.count, 1)
    }

    function test_statsRowShowsTemperatureAggregatesByDefault() {
        const controller = createTemporaryObject(controllerFixture, testCase)
        const page = createTemporaryObject(pageComponent, testCase, stationProps(controller))

        compare(findChild(page, "historyStatValue0").text, "21.2°C")
        compare(findChild(page, "historyStatValue1").text, "25.6°C")
        compare(findChild(page, "historyStatValue2").text, "23.4°C")
    }

    function test_statsRowSwitchesToCo2AggregatesWhenCo2TabSelected() {
        const controller = createTemporaryObject(controllerFixture, testCase)
        controller.minValue = 420
        controller.maxValue = 1180
        controller.avgValue = 834
        controller.selectedMetricIndex = 1
        const page = createTemporaryObject(pageComponent, testCase, stationProps(controller))

        compare(findChild(page, "historyStatValue0").text, "420 ppm")
        compare(findChild(page, "historyStatValue1").text, "1180 ppm")
        compare(findChild(page, "historyStatValue2").text, "834 ppm")
    }

    function test_statsRowSwitchesToHumidityAggregatesWhenHumidityTabSelected() {
        const controller = createTemporaryObject(controllerFixture, testCase)
        controller.minValue = 58
        controller.maxValue = 68
        controller.avgValue = 63
        controller.selectedMetricIndex = 2
        const page = createTemporaryObject(pageComponent, testCase, stationProps(controller))

        compare(findChild(page, "historyStatValue0").text, "58%")
        compare(findChild(page, "historyStatValue1").text, "68%")
        compare(findChild(page, "historyStatValue2").text, "63%")
    }

    function test_createsWithoutControllerWithoutError() {
        const page = createTemporaryObject(pageComponent, testCase, stationProps(null))
        verify(page !== null)
        compare(findChild(page, "historyStatValue0").text, "—")
    }
}
