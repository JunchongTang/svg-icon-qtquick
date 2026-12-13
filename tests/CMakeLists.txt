qt_add_executable(SvgIconTest main.cpp)
target_link_libraries(SvgIconTest PRIVATE Qt6::Quick SvgIcon SvgIconplugin)
qt_add_resources(SvgIconTest "fixtures" PREFIX "/" FILES test.qml solid.svg line.svg)
add_test(NAME SvgIconPixels COMMAND SvgIconTest)
set_tests_properties(SvgIconPixels PROPERTIES
    ENVIRONMENT "QT_QPA_PLATFORM=offscreen;QT_QUICK_BACKEND=software" TIMEOUT 15)

add_test(NAME SvgIconPixels2x COMMAND SvgIconTest)
set_tests_properties(SvgIconPixels2x PROPERTIES
    ENVIRONMENT "QT_QPA_PLATFORM=offscreen;QT_QUICK_BACKEND=software;QT_SCALE_FACTOR=2" TIMEOUT 15)
