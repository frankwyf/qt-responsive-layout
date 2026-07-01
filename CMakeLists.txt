cmake_minimum_required(VERSION 3.16)
project(QtResponsiveLayout
    VERSION 1.0.0
    DESCRIPTION "A responsive layout engine for Qt Widgets"
    LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

option(BUILD_TESTS "Build unit tests" ON)
option(BUILD_DEMO "Build demo application" ON)

find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Core Gui Widgets)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Core Gui Widgets)

message(STATUS "Using Qt${QT_VERSION_MAJOR}: ${Qt${QT_VERSION_MAJOR}_DIR}")

add_library(responsive_layout STATIC
    src/responsive_layout.cpp
    src/responsive_layout.h
    src/responsive_label.cpp
    src/responsive_label.h
    src/layout_breakpoint.h
)

target_include_directories(responsive_layout PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/src>
    $<INSTALL_INTERFACE:include>
)

target_link_libraries(responsive_layout PUBLIC
    Qt${QT_VERSION_MAJOR}::Core
    Qt${QT_VERSION_MAJOR}::Gui
    Qt${QT_VERSION_MAJOR}::Widgets
)

if(BUILD_DEMO)
    add_executable(responsive_demo
        demo/main.cpp
        demo/demo_window.cpp
        demo/demo_window.h
        demo/screenshot_generator.cpp
        demo/screenshot_generator.h
    )
    target_link_libraries(responsive_demo PRIVATE responsive_layout)
endif()

if(BUILD_TESTS)
    enable_testing()
    find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Test)

    add_executable(test_layout tests/test_layout.cpp)
    target_link_libraries(test_layout PRIVATE responsive_layout Qt${QT_VERSION_MAJOR}::Test)
    add_test(NAME LayoutTests COMMAND test_layout)

    add_executable(test_label tests/test_label.cpp)
    target_link_libraries(test_label PRIVATE responsive_layout Qt${QT_VERSION_MAJOR}::Test)
    add_test(NAME LabelTests COMMAND test_label)

    add_executable(test_breakpoint tests/test_breakpoint.cpp)
    target_link_libraries(test_breakpoint PRIVATE responsive_layout Qt${QT_VERSION_MAJOR}::Test)
    add_test(NAME BreakpointTests COMMAND test_breakpoint)

    set_tests_properties(LayoutTests LabelTests BreakpointTests
        PROPERTIES ENVIRONMENT "QT_QPA_PLATFORM=offscreen")
endif()

install(TARGETS responsive_layout ARCHIVE DESTINATION lib LIBRARY DESTINATION lib)
install(FILES src/responsive_layout.h src/responsive_label.h src/layout_breakpoint.h
    DESTINATION include/qt_responsive_layout)
