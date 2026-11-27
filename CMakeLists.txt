
cmake_minimum_required(VERSION 3.21)

project(GeometryWorkbench LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_AUTOMOC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

# Математическая библиотека без Qt
add_library(geometry STATIC
    src/lib/geometry/point.h
    src/lib/geometry/predicates.h
    src/lib/geometry/predicates.cpp
)

set_target_properties(geometry PROPERTIES AUTOMOC OFF)

target_include_directories(geometry PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/src/lib
)

# Библиотека преобразования координат
add_library(geometry_qt STATIC
    src/lib/geometry_qt/point_adapter.h
    src/lib/geometry_qt/point_adapter.cpp
)

target_link_libraries(geometry_qt PUBLIC
    geometry
    Qt6::Core
)

# Графическое приложение
add_executable(GeometryWorkbench
    src/apps/GeometryWorkbench/main.cpp
    src/apps/GeometryWorkbench/mainwindow.h
    src/apps/GeometryWorkbench/mainwindow.cpp
    src/apps/GeometryWorkbench/orientationwidget.h
    src/apps/GeometryWorkbench/orientationwidget.cpp
)

target_link_libraries(GeometryWorkbench PRIVATE
    geometry
    geometry_qt
    Qt6::Widgets
)

# Автоматические тесты
enable_testing()

add_executable(test_predicates
    tests/geometry/test_predicates.cpp
)

set_target_properties(test_predicates PROPERTIES AUTOMOC OFF)

target_link_libraries(test_predicates PRIVATE geometry)

add_test(
    NAME geometry.predicates
    COMMAND test_predicates
)

# Task 2: Segment intersection

target_sources(geometry PRIVATE
    src/lib/geometry/intersection.h
    src/lib/geometry/intersection.cpp
)

target_sources(GeometryWorkbench PRIVATE
    src/apps/GeometryWorkbench/intersectionwidget.h
    src/apps/GeometryWorkbench/intersectionwidget.cpp
)

add_executable(test_intersection
    tests/geometry/test_intersection.cpp
)

set_target_properties(test_intersection
    PROPERTIES AUTOMOC OFF
)

target_link_libraries(test_intersection
    PRIVATE geometry
)

add_test(
    NAME geometry.intersection
    COMMAND test_intersection
)

# Task 5: Convex hull

target_sources(geometry PRIVATE
    src/lib/geometry/hull.h
    src/lib/geometry/hull.cpp
)

target_sources(GeometryWorkbench PRIVATE
    src/apps/GeometryWorkbench/hullwidget.h
    src/apps/GeometryWorkbench/hullwidget.cpp
)

add_executable(test_hull
    tests/geometry/test_hull.cpp
)

set_target_properties(test_hull
    PROPERTIES AUTOMOC OFF
)

target_link_libraries(test_hull
    PRIVATE geometry
)

add_test(
    NAME geometry.hull
    COMMAND test_hull
)
