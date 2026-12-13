# svg-icon-qtquick

[English](README.md) | 简体中文

适用于 Qt Quick 6.6 及以上版本的轻量级单色 SVG 图标库。可以用 `SvgIcon` 显示矢量图标，也可以用 `SvgIcons.source()` 生成供 `Image` 加载的图片 URL。两种方式共用缓存的图标几何数据。

## 使用 SvgIcon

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

| 属性 | 默认值 | 说明 |
| --- | --- | --- |
| `source` | 空 | 本地文件或 qrc 资源的 URL。使用相对路径时，在调用处通过 `Qt.resolvedUrl("icons/arrow.svg")` 解析。 |
| `size` | 24 | 设置隐式宽高。显式指定宽高时，图标按 viewBox 等比缩放并居中。 |
| `color` | black | 设置图标已有的描边和填充颜色。 |
| `strokeWidth` | 2 | 默认使用 viewBox 坐标单位。设为 0 可隐藏描边。 |
| `absoluteStrokeWidth` | false | 设为 true 时，以逻辑像素指定描边宽度。组件外部的缩放变换仍会影响线宽。 |
| `mirror` | false | 沿中心线水平镜像。方向性图标可以绑定到控件的 `mirrored` 属性。 |
| `strokeColor` / `fillColor` | 自动 | 分别覆盖描边和填充。显式指定颜色可以启用原本没有的描边或填充，设为 `"transparent"` 可将其隐藏。 |

## 图片 URL 与高 DPI

导入 `SvgIcon` 后，模块会向 QML 引擎注册 `image://svgicon/` 图片提供器。通过 `SvgIcons.source()` 生成 URL。可选的第四个参数支持 `mirror`、`strokeWidth`、`absoluteStrokeWidth`、`strokeColor` 和 `fillColor`。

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

第二个参数是图标的逻辑尺寸。建议将 `sourceSize` 绑定到实际显示的逻辑宽高，让 Qt Quick 根据窗口所在屏幕的像素密度请求位图。例如，在 2× 屏幕上显示 24 × 24 的图标时，Qt 会请求 48 × 48 像素的位图，无需手动乘以屏幕倍率。

省略 `sourceSize` 时，提供器使用 URL 中的尺寸，高 DPI 屏幕上可能出现模糊。提供器支持的位图宽高各不超过 4096 像素。对比矢量和位图效果时，请保持逻辑尺寸和样式选项一致。URL 中包含资源标识和样式信息，编码格式由库管理。加载方需要支持 Qt Quick 图片提供器。

## 支持范围

本库面向单色图标，支持 `path`、`circle`、`ellipse`、`rect`、`line`、`polyline` 和 `polygon`。元素可以继承根节点 `svg` 的 `fill` 和 `stroke` 属性。无论原图使用 `currentColor` 还是固定颜色，启用的填充和描边都会使用组件指定的颜色。`none` 表示关闭对应的填充或描边。

为兼容旧版，未指定绘制样式的图形默认显示轮廓。显式设置实心填充的图标现在默认显示为实心。如需恢复线条效果，将 `fillColor` 设为 `"transparent"`，并为 `strokeColor` 指定颜色。

加载器按 URL 缓存最多 512 份文档。填充和描边分别合并为两条路径，采用非零环绕填充规则、圆形端点和圆角连接。矢量组件通过 Qt Quick Shapes 绘制，图片提供器通过 Qt SVG 绘制，边缘抗锯齿可能略有差异。本库不处理分组、变换、渐变、CSS、逐元素透明度，也不保留多色原图的配色。

## 项目接入与测试

需要 Qt 6.6 或更高版本的 Qt Quick、QML 和 Qt SVG 模块，以及 CMake 3.16+ 和 C++17。

将库加入项目并链接以下两个目标。请将 `myapp` 改为应用的目标名称。

```cmake
add_subdirectory(svg-icon-qtquick)
target_link_libraries(myapp PRIVATE SvgIcon SvgIconplugin)
```

如果构建系统没有自动导入静态插件，在 `main.cpp` 中导入一次即可。

```cpp
#include <QtPlugin>
Q_IMPORT_PLUGIN(SvgIconPlugin)
```

确保 `qt-cmake` 在 PATH 中，然后从本仓库根目录构建示例并运行 1× 和 2× 离屏像素测试。

```sh
qt-cmake -S . -B build -DSVG_ICON_BUILD_TESTS=ON
cmake --build build
ctest --test-dir build --output-on-failure
```

在[示例程序](examples/demo/Main.qml)中选择旗帜图标，切换 **Mirror** 查看镜像效果。选择线条图标后，切换 **Fixed stroke** 查看固定线宽效果。切换 **Image URL** 可以对比位图和矢量预览。

## 许可证

采用 MIT 许可证，详见 [LICENSE](LICENSE)。
