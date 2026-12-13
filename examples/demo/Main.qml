import QtQuick
import QtQuick.Window
import QtQuick.Layouts
import SvgIcon

// Demonstrates svg-icon-qtquick: load any .svg and recolor it live. Pick a
// sample SVG, a stroke color, toggle a fill, and change the stroke width — all
// bound properties on a single generic SvgIcon.
Window {
    id: win
    width: 700
    height: 420
    visible: true
    color: "#ffffff"
    title: qsTr("svg-icon-qtquick — recolorable SVG")

    readonly property var samples: ["heart", "star", "settings", "sun", "bell", "flag"]
    readonly property var swatches: ["#18181b", "#e11d48", "#2563eb", "#059669", "#f59e0b"]

    property string current: "flag"
    property bool flip: false
    property bool fixedWidth: false
    property bool bitmap: false
    readonly property url asset: Qt.resolvedUrl("assets/" + current + ".svg")
    property color stroke: "#18181b"
    property bool filled: false
    property real sw: 2

    RowLayout {
        anchors.fill: parent
        anchors.margins: 28
        spacing: 32

        // Preview
        Rectangle {
            Layout.preferredWidth: 240
            Layout.fillHeight: true
            radius: 16
            color: "#fafafa"
            border.color: "#e5e5e5"

            SvgIcon {
                id: preview
                anchors.centerIn: parent
                visible: !win.bitmap
                source: win.asset
                size: 160
                color: win.stroke
                mirror: win.flip
                absoluteStrokeWidth: win.fixedWidth
                fillColor: win.current === "flag" ? color
                    : win.filled ? Qt.rgba(color.r, color.g, color.b, 0.15) : "transparent"
                strokeWidth: win.sw
            }
            Image {
                anchors.centerIn: parent
                visible: win.bitmap
                width: preview.size
                height: width
                // Qt scales an explicit sourceSize by the window DPR.
                sourceSize: Qt.size(width, height)
                source: visible ? SvgIcons.source(win.asset, width, win.stroke, {
                    mirror: win.flip, absoluteStrokeWidth: win.fixedWidth,
                    strokeWidth: win.sw, fillColor: preview.fillColor
                }) : ""
            }
        }

        // Controls
        ColumnLayout {
            Layout.fillWidth: true
            Layout.fillHeight: true
            spacing: 18

            Text { text: qsTr("Icon"); font.pixelSize: 13; color: "#71717a" }
            RowLayout {
                spacing: 10
                Repeater {
                    model: win.samples
                    delegate: Rectangle {
                        required property string modelData
                        width: 52; height: 52; radius: 12
                        color: win.current === modelData ? "#eef2ff" : "#f4f4f5"
                        border.color: win.current === modelData ? "#6366f1" : "transparent"
                        SvgIcon {
                            anchors.centerIn: parent
                            source: Qt.resolvedUrl("assets/" + parent.modelData + ".svg")
                            size: 26
                            color: "#18181b"
                        }
                        TapHandler { onTapped: win.current = parent.modelData }
                    }
                }
            }

            Text { text: qsTr("Color"); font.pixelSize: 13; color: "#71717a" }
            RowLayout {
                spacing: 10
                Repeater {
                    model: win.swatches
                    delegate: Rectangle {
                        required property string modelData
                        width: 34; height: 34; radius: 17
                        color: modelData
                        border.width: win.stroke == modelData ? 3 : 0
                        border.color: "#a1a1aa"
                        TapHandler { onTapped: win.stroke = parent.modelData }
                    }
                }
            }

            RowLayout {
                spacing: 24
                // Fill toggle
                RowLayout {
                    spacing: 8
                    Rectangle {
                        width: 44; height: 26; radius: 13
                        color: win.filled ? "#059669" : "#d4d4d8"
                        Rectangle {
                            width: 20; height: 20; radius: 10; color: "white"
                            y: 3; x: win.filled ? 21 : 3
                            Behavior on x { NumberAnimation { duration: 120 } }
                        }
                        TapHandler { onTapped: win.filled = !win.filled }
                    }
                    Text { text: qsTr("Fill"); font.pixelSize: 14 }
                }
                // Stroke width
                RowLayout {
                    spacing: 8
                    Text { text: qsTr("Width"); font.pixelSize: 14 }
                    Repeater {
                        model: [1, 1.5, 2, 3]
                        delegate: Rectangle {
                            required property real modelData
                            width: 40; height: 30; radius: 8
                            color: win.sw === modelData ? "#eef2ff" : "#f4f4f5"
                            border.color: win.sw === modelData ? "#6366f1" : "transparent"
                            Text { anchors.centerIn: parent; text: parent.modelData; font.pixelSize: 13 }
                            TapHandler { onTapped: win.sw = parent.modelData }
                        }
                    }
                }
            }

            RowLayout {
                spacing: 8
                Repeater {
                    model: [qsTr("Mirror"), qsTr("Fixed stroke"), qsTr("Image URL")]
                    delegate: Rectangle {
                        id: toggle
                        required property int index
                        required property string modelData
                        readonly property string key: ["flip", "fixedWidth", "bitmap"][index]
                        width: 110
                        height: 32
                        radius: 8
                        color: win[key] ? "#e0e7ff" : "#f4f4f5"
                        border.color: win[key] ? "#6366f1" : "transparent"
                        Text { anchors.centerIn: parent; text: toggle.modelData }
                        TapHandler { onTapped: win[toggle.key] = !win[toggle.key] }
                    }
                }
            }
            Item { Layout.fillHeight: true }

            Text {
                Layout.fillWidth: true
                wrapMode: Text.WordWrap
                font.pixelSize: 12
                color: "#a1a1aa"
                text: qsTr("Use the flag to test mirroring and a line icon to test fill and stroke. Toggle Image URL to compare the raster output.")
            }
        }
    }
}
