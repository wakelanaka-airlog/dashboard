import QtQuick
import QtCharts

// History chart of one metric: min..max band per bucket, dashed average line,
// dashed reference lines, and a touch/mouse tooltip. Data and value axis come
// from `controller` (ClimateHistoryController).
ChartView {
    id: root
    objectName: "historyChartView"

    property var controller: null
    property int metricIndex: 0
    // Formats one value of the selected metric with its unit (the page's stat
    // boxes use the same function).
    property var formatValue: value => String(value)

    // Average and true min/max of the selected metric in one history bucket.
    function bucketValues(point) {
        switch (root.metricIndex) {
            case 0:
                return {avg: point.temperatureC, min: point.temperatureMinC, max: point.temperatureMaxC}
            case 1:
                return {avg: point.co2Ppm, min: point.co2MinPpm, max: point.co2MaxPpm}
            default:
                return {avg: point.humidityPct, min: point.humidityMinPct, max: point.humidityMaxPct}
        }
    }

    function formatRange(min, max) {
        switch (root.metricIndex) {
            case 0:
                return min.toFixed(1) + " – " + max.toFixed(1) + "°C"
            case 1:
                return min.toFixed(0) + " – " + max.toFixed(0) + " ppm"
            default:
                return min.toFixed(0) + " – " + max.toFixed(0) + "%"
        }
    }

    // Index of the bucket closest in time to timestampMs, -1 without data.
    function nearestBucketIndex(timestampMs) {
        const points = root.controller ? root.controller.points : []
        let nearest = -1
        for (let i = 0; i < points.length; i++) {
            if (nearest < 0 || Math.abs(points[i].timestampMs - timestampMs)
                    < Math.abs(points[nearest].timestampMs - timestampMs))
                nearest = i
        }
        return nearest
    }

    // Tooltip of the bucket nearest timestampMs: the true range of its
    // readings, plus its start time and average.
    function hoverTextAt(timestampMs) {
        const index = root.nearestBucketIndex(timestampMs)
        if (index < 0)
            return {value: "", detail: ""}
        const point = root.controller.points[index]
        const values = root.bucketValues(point)
        return {
            value: root.formatRange(values.min, values.max),
            detail: Qt.formatDateTime(new Date(point.timestampMs), "dd.MM.yyyy hh:mm")
                + " · avg " + root.formatValue(values.avg),
        }
    }

    // Dashed guideline levels for the selected metric: CO2 800/1400/2000 ppm,
    // temperature 20 C, humidity 30/60 % (where the tile turns amber).
    readonly property var referenceLines: {
        switch (root.metricIndex) {
            case 0:
                return [{value: Theme.temperatureReferenceC, label: Theme.temperatureReferenceC + "°C",
                         color: Theme.textMid}]
            case 1:
                return Theme.co2ReferenceLevelsPpm.map((level, i) => (
                    {value: level, label: level + " ppm", color: Theme.co2ReferenceColors[i]}))
            default:
                return [Theme.humidityDryThreshold, Theme.humidityHumidThreshold].map(level => (
                    {value: level, label: level + "%", color: Theme.warn}))
        }
    }

    // Night intervals (Theme.nightStartHour..nightEndHour, local time) within
    // [minMs, maxMs], clipped to it: [{startMs, endMs}].
    function nightIntervalsBetween(minMs, maxMs) {
        const intervals = []
        if (!(maxMs > minMs))
            return intervals
        const first = new Date(minMs)
        // Start a day early: the night that began yesterday evening may still
        // reach into the range.
        let day = new Date(first.getFullYear(), first.getMonth(), first.getDate() - 1)
        for (;;) {
            const start = new Date(day.getFullYear(), day.getMonth(), day.getDate(), Theme.nightStartHour).getTime()
            if (start >= maxMs)
                break
            const end = new Date(day.getFullYear(), day.getMonth(), day.getDate() + 1, Theme.nightEndHour).getTime()
            const clippedStart = Math.max(start, minMs)
            const clippedEnd = Math.min(end, maxMs)
            if (clippedEnd > clippedStart)
                intervals.push({startMs: clippedStart, endMs: clippedEnd})
            day = new Date(day.getFullYear(), day.getMonth(), day.getDate() + 1)
        }
        return intervals
    }

    // Shaded on every range: daily patterns on 7D/30D, the night on 24H.
    readonly property var nightIntervals: root.controller
        ? root.nightIntervalsBetween(root.controller.axisMinMs, root.controller.axisMaxMs) : []

    backgroundColor: "transparent"
    legend.visible: false
    antialiasing: true

    readonly property var points: root.controller ? root.controller.points : []
    readonly property bool isMultiDayRange: root.controller && root.controller.selectedRangeIndex >= 1

    DateTimeAxis {
        id: axisTime
        format: root.isMultiDayRange ? "dd.MM" : "hh:mm"
        labelsColor: Theme.textLow
        labelsFont.family: Theme.fontMono
        labelsFont.pixelSize: Theme.historyAxisLabelSize
        gridLineColor: Theme.stroke
        lineVisible: false
    }
    ValueAxis {
        id: axisValue
        // Computed from the loaded points (HistoryValueAxis) so
        // every plotted point is inside the chart.
        min: root.controller ? root.controller.valueAxisMin : 0
        max: root.controller ? root.controller.valueAxisMax : 100
        // Round tick values (HistoryValueAxis::tickIntervalFor),
        // so each whole-number label sits on its gridline.
        tickType: ValueAxis.TicksDynamic
        tickAnchor: 0
        tickInterval: root.controller ? root.controller.valueAxisTickInterval : 20
        labelFormat: "%.0f"
        labelsColor: Theme.textLow
        labelsFont.family: Theme.fontMono
        labelsFont.pixelSize: Theme.historyAxisLabelSize
        gridLineColor: Theme.stroke
        lineVisible: false
    }

    readonly property color metricColor: metricIndex === 0 ? Theme.accent
        : (metricIndex === 1 ? Theme.warn : Theme.wet)

    // True lowest..highest reading of each bucket: every raw
    // reading lies inside this band, so peaks aren't averaged away.
    AreaSeries {
        id: bandSeries
        name: "historyBand"
        axisX: axisTime
        axisY: axisValue
        color: Qt.rgba(root.metricColor.r, root.metricColor.g, root.metricColor.b, 0.35)
        borderColor: root.metricColor
        borderWidth: 1
        upperSeries: LineSeries { id: bandUpper }
        lowerSeries: LineSeries { id: bandLower }
    }

    // Bucket averages, dashed so they read as secondary to the band.
    LineSeries {
        id: averageSeries
        name: "historyAverage"
        axisX: axisTime
        axisY: axisValue
        color: root.metricColor
        width: 2
        style: Qt.DashLine
    }

    // Tooltip for the bucket nearest the chart position (x, y).
    // Driven by the handlers below, not the series' own
    // `hovered` signal: that fires for a mouse only, and the
    // touchscreen never produces hover events.
    function showTooltipAt(x, y) {
        if (x < plotArea.left || x > plotArea.right)
            return
        const timestampMs = root.mapToValue(Qt.point(x, y), averageSeries).x
        const index = root.nearestBucketIndex(timestampMs)
        if (index < 0)
            return

        const bucket = points[index]
        const text = root.hoverTextAt(bucket.timestampMs)
        const pos = root.mapToPosition(
            Qt.point(bucket.timestampMs, root.bucketValues(bucket).avg), averageSeries)
        hoverOverlay.show(pos.x, pos.y, text.value, text.detail)
    }

    // Input layer over the chart. The handlers sit on this
    // plain Item: ChartView itself doesn't pass pointer events
    // on to handlers attached to it.
    Item {
        objectName: "historyChartInput"
        anchors.fill: parent

        // True once the tooltip was opened by a press/touch:
        // it then stays after release instead of vanishing
        // with the hover. Qt also reports a touch to the
        // HoverHandler (as a hover that ends on release), so
        // acceptedDevices alone doesn't keep the two apart.
        property bool tooltipPinned: false

        // Touch (and mouse press/drag): the tooltip follows the
        // finger and stays after release, so the finger doesn't
        // hide it. It goes away when the data or metric changes.
        PointHandler {
            id: chartTouch
            onActiveChanged: {
                if (!active)
                    return
                parent.tooltipPinned = true
                root.showTooltipAt(point.position.x, point.position.y)
            }
            onTranslationChanged: if (active) root.showTooltipAt(point.position.x, point.position.y)
        }

        // Mouse hover on a dev machine.
        HoverHandler {
            acceptedDevices: PointerDevice.Mouse
            onPointChanged: if (hovered) root.showTooltipAt(point.position.x, point.position.y)
            onHoveredChanged: {
                if (hovered && !chartTouch.active)
                    parent.tooltipPinned = false
                else if (!hovered && !parent.tooltipPinned)
                    hoverOverlay.hide()
            }
        }
    }

    Repeater {
        model: root.nightIntervals
        delegate: Rectangle {
            required property var modelData
            readonly property real startMs: modelData.startMs
            readonly property real endMs: modelData.endMs
            readonly property real spanMs: root.controller.axisMaxMs - root.controller.axisMinMs
            objectName: "historyNightShade"
            x: root.plotArea.x + (startMs - root.controller.axisMinMs) / spanMs * root.plotArea.width
            width: (endMs - startMs) / spanMs * root.plotArea.width
            y: root.plotArea.y
            height: root.plotArea.height
            color: Theme.nightShade
            z: 0
        }
    }

    Repeater {
        model: root.referenceLines
        delegate: ChartReferenceLine {
            required property var modelData
            value: modelData.value
            label: modelData.label
            lineColor: modelData.color
            axisMin: axisValue.min
            axisMax: axisValue.max
            plotArea: root.plotArea
        }
    }

    ChartHoverOverlay {
        id: hoverOverlay
        anchors.fill: parent
        accentColor: root.metricColor
        plotTop: root.plotArea.top
        plotHeight: root.plotArea.height
        boundsWidth: root.width
    }

    function rebuild() {
        bandUpper.clear();
        bandLower.clear();
        averageSeries.clear();
        hoverOverlay.hide();

        if (!root.controller)
            return;

        axisTime.min = new Date(root.controller.axisMinMs);
        axisTime.max = new Date(root.controller.axisMaxMs);
        axisTime.tickCount = root.controller.axisTickCount;

        if (points.length === 0)
            return;

        for (let i = 0; i < points.length; i++) {
            const p = points[i];
            const values = root.bucketValues(p);
            bandLower.append(p.timestampMs, values.min);
            bandUpper.append(p.timestampMs, values.max);
            averageSeries.append(p.timestampMs, values.avg);
        }
    }

    onPointsChanged: rebuild()
    onMetricIndexChanged: rebuild()
    onIsMultiDayRangeChanged: rebuild()
    Component.onCompleted: rebuild()
}
