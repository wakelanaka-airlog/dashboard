import QtQuick
import QtTest
import QtCharts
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
                {timestampMs: 1754737200000, temperatureC: 21.2, temperatureMinC: 20.4, temperatureMaxC: 22.0,
                 co2Ppm: 800, co2MinPpm: 610, co2MaxPpm: 1530,
                 humidityPct: 50, humidityMinPct: 48, humidityMaxPct: 53, sampleCount: 24},
                {timestampMs: 1754740800000, temperatureC: 25.6, temperatureMinC: 25.1, temperatureMaxC: 26.3,
                 co2Ppm: 900, co2MinPpm: 880, co2MaxPpm: 940,
                 humidityPct: 55, humidityMinPct: 54, humidityMaxPct: 57, sampleCount: 24},
            ]
            property real minValue: 21.2
            property real maxValue: 25.6
            property real avgValue: 23.4
            property real valueAxisMin: 19
            property real valueAxisMax: 28
            property real valueAxisTickInterval: 2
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
        compare(findChild(page, "historyCurrentCo2").color, Theme.textHi) // below 1400 ppm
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

    function test_valueAxisFollowsControllerRange() {
        const controller = createTemporaryObject(controllerFixture, testCase)
        const page = createTemporaryObject(pageComponent, testCase, stationProps(controller))
        const chart = findChild(page, "historyChartView")
        const axis = chart.axisY(chart.series(0))

        compare(axis.min, 19)
        compare(axis.max, 28)

        // e.g. CO2 tab with a peak above the default 1400 ppm ceiling
        controller.selectedMetricIndex = 1
        controller.valueAxisMin = 0
        controller.valueAxisMax = 1800
        compare(axis.min, 0)
        compare(axis.max, 1800)
    }

    function test_valueAxisTicksAreRoundNumbersFromController() {
        // Fixed tick counts put labels on values like 20.25, shown rounded as "20".
        const controller = createTemporaryObject(controllerFixture, testCase)
        const page = createTemporaryObject(pageComponent, testCase, stationProps(controller))
        const chart = findChild(page, "historyChartView")
        const axis = chart.axisY(chart.series(0))

        compare(axis.tickType, ValueAxis.TicksDynamic)
        compare(axis.tickAnchor, 0)
        compare(axis.tickInterval, 2)
        controller.valueAxisTickInterval = 500
        compare(axis.tickInterval, 500)
    }

    function test_chartDrawsMinMaxBandPerBucket() {
        const controller = createTemporaryObject(controllerFixture, testCase)
        const page = createTemporaryObject(pageComponent, testCase, stationProps(controller))
        const band = findChild(page, "historyChartView").series("historyBand")

        verify(band !== null)
        compare(band.lowerSeries.count, 2)
        compare(band.upperSeries.count, 2)
        fuzzyCompare(band.lowerSeries.at(0).y, 20.4, 0.001)
        fuzzyCompare(band.upperSeries.at(0).y, 22.0, 0.001)

        controller.selectedMetricIndex = 1
        compare(band.lowerSeries.at(0).y, 610)
        compare(band.upperSeries.at(0).y, 1530)
        compare(band.lowerSeries.at(1).x, 1754740800000)

        controller.selectedMetricIndex = 2
        compare(band.lowerSeries.at(1).y, 54)
        compare(band.upperSeries.at(1).y, 57)
    }

    function test_chartDrawsAverageAsDashedLine() {
        const controller = createTemporaryObject(controllerFixture, testCase)
        const page = createTemporaryObject(pageComponent, testCase, stationProps(controller))
        const average = findChild(page, "historyChartView").series("historyAverage")

        verify(average !== null)
        compare(average.style, Qt.DashLine)
        compare(average.count, 2)
        fuzzyCompare(average.at(1).y, 25.6, 0.001)

        controller.selectedMetricIndex = 1
        compare(average.at(0).y, 800)
    }

    function test_hoverTextShowsBucketRangeAndAverage() {
        const controller = createTemporaryObject(controllerFixture, testCase)
        const page = createTemporaryObject(pageComponent, testCase, stationProps(controller))
        controller.selectedMetricIndex = 1

        // Nearest bucket to a time just after the first one.
        const text = findChild(page, "historyChartView").hoverTextAt(1754737200000 + 60000)
        compare(text.value, "610 – 1530 ppm")
        compare(text.detail, Qt.formatDateTime(new Date(1754737200000), "dd.MM.yyyy hh:mm") + " · avg 800 ppm")
    }

    function chartPage(controller) {
        const page = createTemporaryObject(pageComponent, testCase,
                                           Object.assign(stationProps(controller), {width: 1024, height: 600}))
        const chart = findChild(page, "historyChartView")
        tryVerify(() => chart.plotArea.width > 0)
        return {page: page, chart: chart}
    }

    // Chart position of a bucket's time, vertically centered in the plot -
    // only the x position decides which bucket the tooltip shows.
    function bucketPosition(chart, timestampMs) {
        const x = chart.mapToPosition(Qt.point(timestampMs, 0), chart.series("historyAverage")).x
        return Qt.point(x, chart.plotArea.y + chart.plotArea.height / 2)
    }

    function test_touchingChartShowsNearestBucketAndFollowsTheFinger() {
        // The touchscreen sends no hover events - a touch must show it.
        const controller = createTemporaryObject(controllerFixture, testCase)
        controller.selectedMetricIndex = 1
        const ui = chartPage(controller)
        const value = findChild(ui.page, "historyChartTooltipValue")
        const tooltip = findChild(ui.page, "historyChartTooltip")
        const first = bucketPosition(ui.chart, 1754737200000)
        const second = bucketPosition(ui.chart, 1754740800000)

        const touch = touchEvent(ui.chart)
        touch.press(0, ui.chart, first.x, first.y).commit()
        compare(tooltip.visible, true)
        compare(value.text, "610 – 1530 ppm")

        // Qt Quick delivers touch moves with the next frame, not synchronously.
        touch.move(0, ui.chart, second.x - 2, second.y).commit()
        tryCompare(value, "text", "880 – 940 ppm")

        // Stays up after lifting the finger, which would otherwise cover it.
        touch.release(0, ui.chart, second.x - 2, second.y).commit()
        compare(tooltip.visible, true)
    }

    function test_mouseHoverOverChartShowsNearestBucket() {
        const controller = createTemporaryObject(controllerFixture, testCase)
        controller.selectedMetricIndex = 1
        const ui = chartPage(controller)
        const first = bucketPosition(ui.chart, 1754737200000)

        mouseMove(ui.chart, first.x, first.y)
        tryCompare(findChild(ui.page, "historyChartTooltip"), "visible", true)
        compare(findChild(ui.page, "historyChartTooltipValue").text, "610 – 1530 ppm")
    }

    function test_mouseLeavingChartHidesHoverTooltip() {
        const controller = createTemporaryObject(controllerFixture, testCase)
        controller.selectedMetricIndex = 1
        const ui = chartPage(controller)
        const first = bucketPosition(ui.chart, 1754737200000)
        const tooltip = findChild(ui.page, "historyChartTooltip")

        mouseMove(ui.chart, first.x, first.y)
        tryCompare(tooltip, "visible", true)
        mouseMove(ui.chart, first.x, ui.chart.height + 20)
        tryCompare(tooltip, "visible", false)
    }

    function test_switchingMetricHidesStaleTooltip() {
        const controller = createTemporaryObject(controllerFixture, testCase)
        controller.selectedMetricIndex = 1
        const ui = chartPage(controller)
        const first = bucketPosition(ui.chart, 1754737200000)
        const touch = touchEvent(ui.chart)
        touch.press(0, ui.chart, first.x, first.y).commit()
        touch.release(0, ui.chart, first.x, first.y).commit()

        controller.selectedMetricIndex = 0
        compare(findChild(ui.page, "historyChartTooltip").visible, false)
    }

    function referenceLines(chart) {
        const lines = []
        for (let i = 0; i < chart.children.length; i++) {
            if (chart.children[i].objectName === "historyReferenceLine")
                lines.push(chart.children[i])
        }
        return lines
    }

    function test_co2ChartShowsDashedReferenceLinesAt800_1400_2000() {
        const controller = createTemporaryObject(controllerFixture, testCase)
        controller.selectedMetricIndex = 1
        controller.valueAxisMin = 0
        controller.valueAxisMax = 2200
        const ui = chartPage(controller)
        const lines = referenceLines(ui.chart)

        compare(lines.map(line => line.value), [800, 1400, 2000])
        for (const line of lines) {
            compare(line.visible, true)
            compare(line.dashed, true)
            // y of the value on the chart's own value axis
            fuzzyCompare(line.y, ui.chart.mapToPosition(Qt.point(1754737200000, line.value),
                                                        ui.chart.series("historyAverage")).y, 1)
        }
        compare(lines[0].label, "800 ppm")
    }

    function test_referenceLineAboveTheAxisIsHidden() {
        // Normal day: the 2000 ppm line is above the 1600 ppm ceiling.
        const controller = createTemporaryObject(controllerFixture, testCase)
        controller.selectedMetricIndex = 1
        controller.valueAxisMin = 0
        controller.valueAxisMax = 1600
        const lines = referenceLines(chartPage(controller).chart)

        compare(lines.map(line => line.visible), [true, true, false])
    }

    function test_temperatureChartShowsDashedReferenceLineAt20Degrees() {
        const controller = createTemporaryObject(controllerFixture, testCase)
        const lines = referenceLines(chartPage(controller).chart) // fixture axis 19-28 C

        compare(lines.length, 1)
        compare(lines[0].value, 20)
        compare(lines[0].visible, true)
        compare(lines[0].label, "20°C")
    }

    function test_humidityChartShowsDryAndHumidReferenceLines() {
        // Same levels at which the tile's humidity value turns amber.
        const controller = createTemporaryObject(controllerFixture, testCase)
        controller.selectedMetricIndex = 2
        controller.valueAxisMin = 0
        controller.valueAxisMax = 100
        const lines = referenceLines(chartPage(controller).chart)

        compare(lines.map(line => line.value), [30, 60])
        compare(lines.map(line => line.label), ["30%", "60%"])
        compare(lines[0].lineColor, Theme.warn)
        compare(lines[1].lineColor, Theme.warn)
    }

    function test_headerHumidityTurnsAmberOutsideComfortRange() {
        const controller = createTemporaryObject(controllerFixture, testCase)
        const page = createTemporaryObject(pageComponent, testCase, stationProps(controller, {humidityPct: 68}))
        compare(findChild(page, "historyCurrentHumidity").color, Theme.warn)
    }

    function nightShades(chart) {
        const shades = []
        for (let i = 0; i < chart.children.length; i++) {
            if (chart.children[i].objectName === "historyNightShade")
                shades.push(chart.children[i])
        }
        return shades
    }

    function sevenDayController() {
        const controller = createTemporaryObject(controllerFixture, testCase)
        const end = new Date(2026, 11, 22, 0, 0) // local midnight
        controller.axisMaxMs = end.getTime()
        controller.axisMinMs = end.getTime() - 7 * 24 * 3600 * 1000
        controller.selectedRangeIndex = 1
        return controller
    }

    function test_multiDayRangesShadeEachNight() {
        const ui = chartPage(sevenDayController())
        const shades = nightShades(ui.chart)

        // A range from midnight to midnight: the first night is cut at the
        // start (00:00-07:00), then seven 22:00-07:00 nights, the last cut at
        // the end (22:00-24:00).
        compare(shades.length, 8)
        compare(new Date(shades[0].startMs).getHours(), 0)
        compare(new Date(shades[0].endMs).getHours(), Theme.nightEndHour)
        for (let i = 1; i < shades.length; i++)
            compare(new Date(shades[i].startMs).getHours(), Theme.nightStartHour)
        compare(shades[7].endMs, ui.chart.controller.axisMaxMs)
        for (const shade of shades)
            verify(shade.visible && shade.width > 0, "shade " + shade.startMs)
    }

    function test_nightShadePositionFollowsTheTimeAxis() {
        const ui = chartPage(sevenDayController())
        const shade = nightShades(ui.chart)[1]
        const series = ui.chart.series("historyAverage")

        fuzzyCompare(shade.x, ui.chart.mapToPosition(Qt.point(shade.startMs, 0), series).x, 1)
        fuzzyCompare(shade.x + shade.width, ui.chart.mapToPosition(Qt.point(shade.endMs, 0), series).x, 1)
    }

    function test_24hRangeShadesTheNight() {
        const controller = createTemporaryObject(controllerFixture, testCase)
        const start = new Date(2026, 11, 22, 14, 0)
        controller.axisMinMs = start.getTime()
        controller.axisMaxMs = start.getTime() + 24 * 3600 * 1000
        controller.selectedRangeIndex = 0
        const shades = nightShades(chartPage(controller).chart)

        compare(shades.length, 1)
        compare(shades[0].startMs, new Date(2026, 11, 22, Theme.nightStartHour).getTime())
        compare(shades[0].endMs, new Date(2026, 11, 23, Theme.nightEndHour).getTime())
        verify(shades[0].visible && shades[0].width > 0)
    }

    function test_createsWithoutControllerWithoutError() {
        const page = createTemporaryObject(pageComponent, testCase, stationProps(null))
        verify(page !== null)
        compare(findChild(page, "historyStatValue0").text, "—")
    }
}
