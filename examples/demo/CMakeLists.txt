qt_add_executable(SvgIconDemo
    main.cpp
)

file(GLOB DEMO_SVGS RELATIVE ${CMAKE_CURRENT_SOURCE_DIR} assets/*.svg)

qt_add_qml_module(SvgIconDemo
    URI SvgIconDemo
    VERSION 1.0
    QML_FILES
        Main.qml
    RESOURCES
        ${DEMO_SVGS}
)

target_link_libraries(SvgIconDemo
    PRIVATE
        Qt6::Quick
        SvgIcon
        SvgIconplugin
)

set_target_properties(SvgIconDemo PROPERTIES
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)
