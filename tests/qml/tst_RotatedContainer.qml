import QtQuick
import QtTest
import Airlog.Dashboard

TestCase {
    id: testCase
    name: "RotatedContainer"
    width: 1024
    height: 600

    Component {
        id: containerComponent
        RotatedContainer {
            width: 1024
            height: 600
        }
    }

    function test_defaultIsUnrotatedAndFillsBounds() {
        const c = createTemporaryObject(containerComponent, testCase)
        const content = findChild(c, "rotatedContainerContent")
        verify(content !== null)
        compare(content.rotation, 0)
        compare(content.width, 1024)
        compare(content.height, 600)
    }

    function test_quarterTurnSwapsContentWidthAndHeight() {
        const c = createTemporaryObject(containerComponent, testCase, {angle: 90})
        const content = findChild(c, "rotatedContainerContent")
        compare(content.rotation, 90)
        compare(content.width, 600)
        compare(content.height, 1024)
    }

    function test_threeQuarterTurnSwapsContentWidthAndHeight() {
        const c = createTemporaryObject(containerComponent, testCase, {angle: 270})
        const content = findChild(c, "rotatedContainerContent")
        compare(content.width, 600)
        compare(content.height, 1024)
    }

    function test_halfTurnKeepsContentWidthAndHeight() {
        const c = createTemporaryObject(containerComponent, testCase, {angle: 180})
        const content = findChild(c, "rotatedContainerContent")
        compare(content.width, 1024)
        compare(content.height, 600)
    }

    function test_rotatedContentStaysCenteredInContainer() {
        const c = createTemporaryObject(containerComponent, testCase, {angle: 90})
        const content = findChild(c, "rotatedContainerContent")
        const center = content.mapToItem(c, content.width / 2, content.height / 2)
        compare(center.x, 512)
        compare(center.y, 300)
    }

    Component {
        id: containerWithChildComponent
        RotatedContainer {
            width: 1024
            height: 600
            angle: 90
            Item {
                objectName: "declaredChild"
                anchors.fill: parent
            }
        }
    }

    function test_declaredChildrenLiveInRotatedContent() {
        const c = createTemporaryObject(containerWithChildComponent, testCase)
        const content = findChild(c, "rotatedContainerContent")
        const child = findChild(c, "declaredChild")
        verify(child !== null)
        compare(child.parent, content)
        compare(child.width, 600)
        compare(child.height, 1024)
    }
}
