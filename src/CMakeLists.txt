qt6_add_qml_module(SvgIcon
    STATIC
    NO_GENERATE_PLUGIN_SOURCE
    NO_PLUGIN_OPTIONAL
    CLASS_NAME SvgIconPlugin
    URI SvgIcon
    VERSION 1.0
    RESOURCE_PREFIX "/qt/qml"
    OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/SvgIcon"
    SOURCES
        svgiconloader.h
        svgiconloader.cpp
        svgicons.h
        svgicons.cpp
    QML_FILES
        SvgIcon.qml
)

target_link_libraries(SvgIcon PRIVATE Qt6::Quick)

target_sources(SvgIconplugin PRIVATE
    svgiconplugin.h
    svgiconplugin.cpp
    svgiconimageprovider.h
    svgiconimageprovider.cpp
)
target_link_libraries(SvgIconplugin PRIVATE Qt6::Quick Qt6::Svg)
