import QtQuick
import QtQuick.Shapes

Item {
    id: root

    property url source
    property real size: 24
    property color color: "black"
    property real strokeWidth: 2
    property bool absoluteStrokeWidth: false
    property bool mirror: false
    property color strokeColor: icon.stroke ? color : "transparent"
    property color fillColor: icon.fill ? color : "transparent"

    readonly property var icon: SvgIconLoader.load(source.toString() ? Qt.resolvedUrl(source) : source)
    readonly property real factor: Math.min(width / icon.w, height / icon.h)

    implicitWidth: size
    implicitHeight: size

    Shape {
        anchors.centerIn: parent
        anchors.alignWhenCentered: false
        width: root.icon.w
        height: root.icon.h
        preferredRendererType: Shape.CurveRenderer
        transform: [
            Translate { x: -root.icon.x; y: -root.icon.y },
            Scale {
                origin.x: root.icon.w / 2
                origin.y: root.icon.h / 2
                xScale: root.mirror ? -root.factor : root.factor
                yScale: root.factor
            }
        ]

        // Separate paths avoid missed repaints when both colors change together.
        // Explicit overrides can also fill a line icon or outline a solid one.
        ShapePath {
            fillColor: root.fillColor
            fillRule: ShapePath.WindingFill
            strokeColor: "transparent"
            strokeWidth: 0
            PathSvg { path: root.icon.fill || root.icon.d }
        }
        ShapePath {
            fillColor: "transparent"
            strokeColor: root.strokeColor
            strokeWidth: root.strokeWidth <= 0 ? -1
                : root.absoluteStrokeWidth && root.factor > 0
                    ? root.strokeWidth / root.factor : root.strokeWidth
            capStyle: ShapePath.RoundCap
            joinStyle: ShapePath.RoundJoin
            PathSvg { path: root.icon.stroke || root.icon.d }
        }
    }
}
