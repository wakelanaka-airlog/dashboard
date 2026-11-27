import QtQuick

// Rotates its children by `angle` (a multiple of 90) while keeping them
// laid out to fill the container. `Window`/`ApplicationWindow` has no
// `rotation` property (it isn't an Item), so the rotation has to happen on
// an Item inside it. For 90/270 the content's width/height are swapped so
// a landscape window gets a portrait-laid-out UI (and vice versa). Qt Quick
// maps pointer/touch input through item transforms, so taps still land on
// the right element.
Item {
    id: root

    property int angle: 0
    readonly property bool quarterTurn: ((angle % 180) + 180) % 180 === 90

    default property alias content: rotatedContent.data

    Item {
        id: rotatedContent
        objectName: "rotatedContainerContent"

        anchors.centerIn: parent
        width: root.quarterTurn ? root.height : root.width
        height: root.quarterTurn ? root.width : root.height
        rotation: root.angle
    }
}
