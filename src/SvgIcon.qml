import QtQuick
import QtQuick.Shapes

// Generic icon: give it an .svg `source` and it draws the file with Qt Quick
// Shapes at runtime. size / strokeColor / fillColor / strokeWidth are all
// bindable, so the same icon recolors live with the theme. No code generation,
// no per-icon components — adding an icon just means adding an .svg file.
Item {
    id: root

    property url source
    property int size: 24
    property real strokeWidth: 2
    property color strokeColor: "black"
    property color fillColor: "transparent"

    // { d, x, y, w, h } parsed from the SVG (cached per URL in svgparse.js).
    readonly property var icon: SvgIconLoader.load(source)

    implicitWidth: size
    implicitHeight: size

    Shape {
        anchors.fill: parent
        preferredRendererType: Shape.CurveRenderer
        // Map the SVG viewBox onto the item's box.
        transform: [
            Translate { x: -root.icon.x; y: -root.icon.y },
            Scale { xScale: root.width / root.icon.w; yScale: root.height / root.icon.h }
        ]

        // Fill and stroke are split into two ShapePaths over the same geometry.
        // Changing strokeColor and fillColor on a single ShapePath in the same
        // pass can miss a CurveRenderer repaint; separate paths avoid that.
        ShapePath {
            fillColor: root.fillColor
            strokeColor: "transparent"
            strokeWidth: 0
            PathSvg { path: root.icon.d }
        }
        ShapePath {
            fillColor: "transparent"
            strokeColor: root.strokeColor
            strokeWidth: root.strokeWidth
            capStyle: ShapePath.RoundCap
            joinStyle: ShapePath.RoundJoin
            PathSvg { path: root.icon.d }
        }
    }
}
