cmake_minimum_required(VERSION 3.16)
project(svg-icon-qtquick VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

option(SVG_ICON_BUILD_EXAMPLES "Build the svg-icon-qtquick example" ON)

find_package(Qt6 6.6 REQUIRED COMPONENTS Quick Qml Svg)
qt_standard_project_setup(REQUIRES 6.6)

add_subdirectory(src)

if(SVG_ICON_BUILD_EXAMPLES)
    add_subdirectory(examples/demo)
endif()

option(SVG_ICON_BUILD_TESTS "Build SVG icon pixel tests" OFF)
if(SVG_ICON_BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()
