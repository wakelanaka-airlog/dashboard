import QtQuick
import QtTest
import Airlog.Dashboard

TestCase {
    id: testCase
    name: "ChartHoverOverlay"
    when: windowShown
    visible: true
    width: 400
    height: 300

    Component {
        id: overlayComponent
        ChartHoverOverlay {
        }
    }

    function createOverlay() {
        return createTemporaryObject(overlayComponent, testCase, {
            plotTop: 10, plotHeight: 200, boundsWidth: 400
        })
    }

    function test_startsHidden() {
        const overlay = createOverlay()
        compare(findChild(overlay, "historyChartHoverLine").visible, false)
        compare(findChild(overlay, "historyChartHoverDot").visible, false)
        compare(findChild(overlay, "historyChartTooltip").visible, false)
    }

    function test_showMakesElementsVisibleWithCorrectText() {
        const overlay = createOverlay()
        overlay.show(100, 50, "22.4°C", "12.08.2026 14:30")

        compare(findChild(overlay, "historyChartHoverLine").visible, true)
        compare(findChild(overlay, "historyChartHoverDot").visible, true)
        compare(findChild(overlay, "historyChartTooltip").visible, true)
        compare(findChild(overlay, "historyChartTooltipValue").text, "22.4°C")
        compare(findChild(overlay, "historyChartTooltipTimestamp").text, "12.08.2026 14:30")
    }

    function test_hideMakesElementsInvisibleAgain() {
        const overlay = createOverlay()
        overlay.show(100, 50, "22.4°C", "12.08.2026 14:30")
        overlay.hide()

        compare(findChild(overlay, "historyChartHoverLine").visible, false)
        compare(findChild(overlay, "historyChartHoverDot").visible, false)
        compare(findChild(overlay, "historyChartTooltip").visible, false)
    }

    function test_lineSpansThePlotAreaAtThePointsXPosition() {
        const overlay = createOverlay()
        overlay.show(123, 50, "22.4°C", "12.08.2026 14:30")

        const line = findChild(overlay, "historyChartHoverLine")
        compare(line.x, 123)
        compare(line.y, 10)
        compare(line.height, 200)
    }

    function test_dotIsCenteredOnThePoint() {
        const overlay = createOverlay()
        overlay.show(123, 50, "22.4°C", "12.08.2026 14:30")

        const dot = findChild(overlay, "historyChartHoverDot")
        compare(dot.x, 123 - dot.width / 2)
        compare(dot.y, 50 - dot.height / 2)
    }

    function test_tooltipSitsToTheRightAndAboveByDefault() {
        const overlay = createOverlay()
        overlay.show(100, 100, "22.4°C", "12.08.2026 14:30")

        const tooltip = findChild(overlay, "historyChartTooltip")
        verify(tooltip.x > 100)
        verify(tooltip.y < 100)
    }

    function test_tooltipFlipsToTheLeftNearTheRightEdge() {
        const overlay = createOverlay()
        overlay.show(395, 100, "22.4°C", "12.08.2026 14:30")

        const tooltip = findChild(overlay, "historyChartTooltip")
        verify(tooltip.x < 395)
    }

    function test_tooltipFlipsBelowNearTheTopEdge() {
        const overlay = createOverlay()
        overlay.show(100, 5, "22.4°C", "12.08.2026 14:30")

        const tooltip = findChild(overlay, "historyChartTooltip")
        verify(tooltip.y > 5)
    }
}
