qt6_add_qml_module(SvgIcon
    STATIC
    URI SvgIcon
    VERSION 1.0
    RESOURCE_PREFIX "/qt/qml"
    OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/SvgIcon"
    SOURCES
        svgiconloader.h
        svgiconloader.cpp
    QML_FILES
        SvgIcon.qml
)

target_link_libraries(SvgIcon PRIVATE Qt6::Quick)
