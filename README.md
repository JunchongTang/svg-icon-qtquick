# svg-icon-qtquick

A tiny Qt Quick library for rendering **recolorable** SVG icons. Point `SvgIcon`
at any `.svg` and it draws the file with Qt Quick **Shapes** at runtime, exposing
`strokeColor`, `fillColor`, `strokeWidth` and `size` as bound properties — so an
icon follows your theme with a one-line binding.

![demo](docs/demo.png)

## Why not `QtQuick.VectorImage`?

Qt 6.8's `VectorImage` also turns an SVG into Shapes at runtime, but it renders
the file **as authored** — there is no way to recolor it. `SvgIcon` is built for
the icon use case: it *overrides* stroke/fill so the same asset can be tinted to
any color, at any size, live.

## Requirements

- Qt **6.6+** (uses `Shape.CurveRenderer`)
- CMake 3.16+, a C++17 compiler

## Usage

```qml
import SvgIcon

SvgIcon {
    source: "qrc:/icons/heart.svg"   // any qrc: or file: URL
    size: 32
    strokeColor: Theme.foreground     // recolor live
    fillColor: "transparent"
    strokeWidth: 2
}
```

Add it to your build (as a subdirectory or via `FetchContent`) and link the
module + its plugin:

```cmake
add_subdirectory(svg-icon-qtquick)
target_link_libraries(myapp PRIVATE SvgIcon SvgIconplugin)
```

…and, for a statically linked app, import the plugin once in `main.cpp`:

```cpp
Q_IMPORT_PLUGIN(SvgIconPlugin)
```

## How it works

`SvgIconLoader` (C++) reads the file with `QFile` and parses it with
`QXmlStreamReader`, reducing the drawable elements
(`path`/`circle`/`ellipse`/`rect`/`line`/`polyline`/`polygon`) to a single SVG
path `d` plus the viewBox, cached per URL. `SvgIcon.qml` scales that onto its box
and strokes/fills it with two `ShapePath`s (fill + stroke kept separate to dodge
a `CurveRenderer` repaint bug when both colors change at once).

## Scope

Aimed at **icon-style** SVGs — single layer, no groups/transforms/CSS/gradients/
text. Stroke and fill are driven by *your* properties, not the file's own colors.
For faithful multi-color/complex SVGs, use `QtQuick.VectorImage` instead.

## License

MIT — see [LICENSE](LICENSE).
