import QtQuick
import SvgIcon

Rectangle {
    width: 240
    height: 144
    color: "white"
    property bool flipped: false
    Repeater {
        model: 5
        delegate: Item {
            required property int index
            x: index * 48
            width: 48
            height: 144
            readonly property url file: index < 2 ? "qrc:/solid.svg" : "qrc:/line.svg"
            readonly property color tint: flipped ? "green" : "red"
            readonly property bool mirrored: (index === 1) !== flipped
            SvgIcon {
                source: parent.file
                size: 48
                color: parent.tint
                mirror: parent.mirrored
                absoluteStrokeWidth: parent.index === 3
                Component.onCompleted: if (parent.index === 4) strokeColor = "blue"
            }
            Repeater {
                model: [1, 2]
                delegate: Image {
                    required property int modelData
                    y: 48 * modelData
                    sourceSize: Qt.size(48 * modelData, 48 * modelData)
                    width: 48
                    height: 48
                    source: parent.index === 0 && !flipped ? SvgIcons.source(parent.file, 48, parent.tint)
                        : SvgIcons.source(parent.file, 48, parent.tint, {
                            mirror: parent.mirrored, absoluteStrokeWidth: parent.index === 3,
                            strokeColor: parent.index === 4 ? "blue" : undefined
                        })
                }
            }
        }
    }
}
