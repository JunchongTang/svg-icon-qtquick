# svg-icon-qtquick

English | [简体中文](README.zh-CN.md)

Lightweight, tintable SVG icons for Qt Quick 6.6+ with a vector component and
a matching Qt Quick image provider. Both use the same cached icon geometry.

## Using SvgIcon

```qml
import QtQuick
import SvgIcon

SvgIcon {
    source: "qrc:/icons/arrow.svg"
    size: 16
    color: "#2563eb"
    strokeWidth: 1.5
    absoluteStrokeWidth: true
    mirror: false
}
```

| Property | Default | Behavior |
| --- | --- | --- |
| `source` | empty | Local file or qrc URL. Use `Qt.resolvedUrl("icons/arrow.svg")` at the call site for relative files. |
| `size` | 24 | Implicit width and height. Explicit dimensions fit and center the viewBox. |
| `color` | black | Tint for active fill and stroke channels. |
| `strokeWidth` | 2 | Width in viewBox units. Zero hides the stroke. |
| `absoluteStrokeWidth` | false | Measure width in logical pixels at the component size, before external transforms. |
| `mirror` | false | Reflect horizontally around the center. Bind to a control's mirrored property for directional icons. |
| `strokeColor` / `fillColor` | automatic | Override a channel. An explicit color can enable a missing channel. Use transparent to hide it. |

## Image URLs and high DPI

Importing `SvgIcon` registers the `image://svgicon/` provider on the QML engine.
Use the URL helper for image consumers. The optional fourth argument accepts
`mirror`, `strokeWidth`, `absoluteStrokeWidth`, `strokeColor` and `fillColor`.

```qml
import QtQuick
import SvgIcon

Image {
    width: 24
    height: 24
    source: SvgIcons.source("qrc:/icons/arrow.svg", 24, "#2563eb", {
        mirror: true, strokeWidth: 1.5, absoluteStrokeWidth: true
    })
    sourceSize: Qt.size(width, height)
}
```

The size argument is the logical icon size. Bind `sourceSize` to the displayed
logical size so Qt Quick requests a bitmap at the window pixel density.
For example, a 24 × 24 icon on a 2× screen requests 48 × 48 pixels.
Omitting `sourceSize` falls back to the size encoded in the URL. The provider
accepts up to 4096 pixels per axis. For the same appearance pass
the same logical size and options to both outputs. The generated URL includes
the style and resource identity. Its encoding is internal. Consumers must
support Qt Quick image providers.

## Scope

Designed for monochrome icons. The loader reads path, circle, ellipse, rect,
line, polyline and polygon elements. Direct fill/stroke attributes inherit
from the svg root. A painted channel (including currentColor) uses the tint.
Fixed source colors are also tinted. Explicit none disables the channel.
Unstyled geometry defaults to an outline for compatibility. An explicit
solid fill now produces a filled icon by default. Set fillColor to transparent
and strokeColor to the desired color for the old outline appearance.

The loader caches up to 512 documents by URL. It groups fills and strokes
into two paths, using winding fill, round caps and round joins. The vector
view uses Qt Quick Shapes and the image provider renders those paths with
Qt SVG. Edge antialiasing can differ. Groups, transforms, gradients, CSS,
per-element opacity and original multicolor artwork are outside this subset.

## Integration and testing

Requires Qt 6.6+ with Qt Quick, QML and Qt SVG, CMake 3.16+ and C++17.

Add the library to your project and link both targets. Replace `myapp` with your application target.

```cmake
add_subdirectory(svg-icon-qtquick)
target_link_libraries(myapp PRIVATE SvgIcon SvgIconplugin)
```

Import the static plugin once in main.cpp if automatic plugin import is unavailable.

```cpp
#include <QtPlugin>
Q_IMPORT_PLUGIN(SvgIconPlugin)
```

From the library root, build the demo and run the 1× and 2× offscreen pixel tests with `qt-cmake` on your PATH.

```sh
qt-cmake -S . -B build -DSVG_ICON_BUILD_TESTS=ON
cmake --build build
ctest --test-dir build --output-on-failure
```

In the [demo](examples/demo/Main.qml), select the flag and toggle **Mirror**. Select a line icon to try **Fixed stroke**. Toggle **Image URL** to compare the bitmap with the vector preview.

## License

MIT — see [LICENSE](LICENSE).
